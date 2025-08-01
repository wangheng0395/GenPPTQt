#include "Shape.h"

#include <QAxObject>
#include <QDebug>

#include <spdlog/spdlog.h>

#include "AxTools.h"
#include "PptDefine.h"

ShapeT::ShapeT(double left_, double top_, double width_, double height_)
	:left(left_), top(top_), width(width_), height(height_)
{
}

ShapeT::~ShapeT()
{
}

void ShapeT::toJson(QJsonObject& j) const
{
	j["top"] = top;
	j["left"] = left;
	j["width"] = width;
	j["height"] = height;
	j["type"] = type;
}

void ShapeT::fromJson(const QJsonObject& j)
{
	top = j["top"].toInt();
	left = j["left"].toInt();
	width = j["width"].toInt();
	height = j["height"].toInt();
	type = j["type"].toString();
}

TextBox::TextBox(double left_, double top_, double width_, double height_, const QString& text_, double size_, int bold_, int color_)
	:ShapeT(left_, top_, width_, height_), size(size_), bold(bold_), color(color_), text(text_)
{
	type = "TextBox";
}

TextBox::~TextBox()
{
}

void TextBox::toJson(QJsonObject& j) const
{
	ShapeT::toJson(j);
	j["text"] = text;
	j["font"] = fontName;
	j["size"] = size;
	j["bold"] = bold;
	j["align"] = align;
	j["color"] = color;
	j["type"] = type;
}

void TextBox::fromJson(const QJsonObject& j)
{
	ShapeT::fromJson(j);
	text = j["text"].toString();
	fontName = j["font"].toString();
	size = j["size"].toInt();
	bold = j["bold"].toInt();
	align = j["align"].toInt();
	color = j["color"].toInt();
	type = j["type"].toString();
}

void TextBox::createShape(QAxObject* slide) const
{
	CHECK_R(!tl::isSlide(slide), "TextBox::createShape: not a slide object.");
	QAxObject* shapes = slide->querySubObject("Shapes");
	CHECK_R(!shapes, "Failed to access Shapes collection.");
	QAxObject* textBox = shapes->querySubObject("AddTextbox(int, double, double, double, double)",
		1, tl::cm(left), tl::cm(top), tl::cm(width), tl::cm(height));
	CHECK_R(!textBox, "create text box failed");

	QAxObject* textFrame = textBox->querySubObject("TextFrame");
	CHECK_R(!textFrame, "Failed to access TextFrame.");
	QAxObject* textRange = textFrame->querySubObject("TextRange");
	CHECK_R(!textRange, "Failed to access TextRange.");
	_textRange = textRange;
	if (replace_n)
	{
		text = text.replace("_", "\n");
	}
	textRange->setProperty("Text", text);


	// 设置字体属性
	QAxObject* fontPro = textRange->querySubObject("Font");
	CHECK_R(!fontPro, "Failed to access Font property.");
	fontPro->setProperty("Name", fontName);
	fontPro->setProperty("Size", size);
	fontPro->setProperty("Bold", bold);
	fontPro->dynamicCall("SetBold(bool)", bool(bold)); //! ppt 需要这样设置粗体
	QAxObject* colorPro = fontPro->querySubObject("Color");
	CHECK_R(!colorPro, "Failed to access Font Color property.");
	colorPro->setProperty("RGB", color);

	if (isQiYing)
	{
		setQiYingColor(textRange);
		return;
	}

	QAxObject* paraFormat = textRange->querySubObject("ParagraphFormat");
	CHECK_R(!paraFormat, "Failed to access ParagraphFormat.");
	//tl::printPropertyBag(paraFormat, "paraformat");
	paraFormat->setProperty("Alignment", align);

}

void TextBox::fromShape(QAxObject* obj)
{
	if (!tl::isTextBox(obj))
	{
		spdlog::error("is not text box");
		return;
	}

	left = obj->property("Left").toDouble();
	top = obj->property("Top").toDouble();
	width = obj->property("Width").toDouble();
	height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* textFrame = obj->querySubObject("TextFrame");
	CHECK_R(!textFrame, "Failed to access TextFrame.");
	QAxObject* textRange = textFrame->querySubObject("TextRange");
	QAxObject* font = textRange->querySubObject("Font");
	CHECK_R(!font, "font is null");
	tl::getFontPro(font, fontName, size, bold, color);
	text = textRange->property("Text").toString();
	QStringList lines = text.split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);

}


void TextBox::setQiYingColor(QAxObject* textRange)const
{
	CHECK_R(!textRange, "text range is null");
	QStringList lines = text.split("\n");
	int lineNum = lines.size();
	int start = 1;
	int end = 0;
	for (size_t i = 0; i < lineNum; i++)
	{
		start = end + 1;
		int lineSize = lines[i].size();
		end = start + lineSize;
		int curColor = i == lineNum - 1 ? 3243501 : i % 2 == 0 ? 0 : 192;
		QAxObject* subRange = textRange->querySubObject("Characters(int,int)", start, end);
		CHECK_R(!subRange, "sub range is null");
		QAxObject* font = subRange->querySubObject("Font");
		if (font)
		{
			QAxObject* colorPro = font->querySubObject("Color");
			if (colorPro)
				colorPro->setProperty("RGB", curColor);
		}
	}
}

Picture::Picture(double left_, double top_, double width_, double height_, const QString& path_)
	:ShapeT(left_, top_, width_, height_), path(path_)
{
	type = "Picture";
}

Picture::~Picture()
{
}

void Picture::toJson(QJsonObject& j) const
{
	ShapeT::toJson(j);
	j["path"] = path;
	j["type"] = type;
}

void Picture::fromJson(const QJsonObject& j)
{
	ShapeT::fromJson(j);
	path = j["path"].toString();
	type = j["type"].toString();
}

void Picture::createShape(QAxObject* slide) const
{
	CHECK_R(!tl::isSlide(slide), "Picture::createShape: not a slide object.");
	path.replace("/", "\\");
	QAxObject* shapes = slide->querySubObject("Shapes");
	QAxObject* picture = shapes->querySubObject("AddPicture(const QString&, bool, bool, double, double, double, double)",
		path, true, true, tl::cm(left), tl::cm(top), tl::cm(width), tl::cm(height));
	if (!picture)
	{
		spdlog::warn("插入图片失败：{}", path.toStdString());
	}
}

void Picture::fromShape(QAxObject* obj)
{
	if (!tl::isPicture(obj))
	{
		spdlog::error("is not picture");
		return;
	}
	left = obj->property("Left").toDouble();
	top = obj->property("Top").toDouble();
	width = obj->property("Width").toDouble();
	height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
}

Rect::Rect(double left_, double top_, double width_, double height_, int color_)
	:ShapeT(left_, top_, width_, height_), color(color_)
{
	type = "Rect";
}

Rect::~Rect()
{

}

void Rect::toJson(QJsonObject& j) const
{
	ShapeT::toJson(j);
	j["color"] = color;
	j["type"] = type;
}

void Rect::fromJson(const QJsonObject& j)
{
	ShapeT::fromJson(j);
	color = j["color"].toInt();
	type = j["type"].toString();
}

void Rect::createShape(QAxObject* slide) const
{
	CHECK_R(!tl::isSlide(slide), "Rect::createShape: not a slide object.");
	QAxObject* shapes = slide->querySubObject("Shapes");
	QAxObject* rectangle = shapes->querySubObject("AddShape(int, double, double, double, double)",
		1, tl::cm(left), tl::cm(top), tl::cm(width), tl::cm(height));
	CHECK_R(!rectangle, "Failed to add rectangle.");
	QAxObject* fill = rectangle->querySubObject("Fill");
	CHECK_R(!fill, "Failed to access Fill object of rectangle.");
	QAxObject* foreColor = fill->querySubObject("ForeColor");
	CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
	foreColor->setProperty("RGB", color); // Set fill color
	QAxObject* rectangleLine = rectangle->querySubObject("Line");
	CHECK_R(!rectangleLine, "Failed to access Line object of rectangle.");
	rectangleLine->setProperty("Transparency", 1.0); // Hide the line

}

void Rect::fromShape(QAxObject* obj)
{
	if (!tl::isRectangle(obj))
	{
		spdlog::error("is not rectangle");
		return;
	}
	left = obj->property("Left").toDouble();
	top = obj->property("Top").toDouble();
	width = obj->property("Width").toDouble();
	height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* fill = obj->querySubObject("Fill");
	CHECK_R(!fill, "Failed to access Fill.");
	QAxObject* foreColor = fill->querySubObject("ForeColor");
	CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
	color = foreColor->property("RGB").toInt();
}

Arrow::Arrow(double left_, double top_, double width_, double height_, int color_)
	:ShapeT(left_, top_, width_, height_), color(color_)
{
	type = "Arrow";
}

void Arrow::toJson(QJsonObject& j) const
{
	ShapeT::toJson(j);
	j["color"] = color;
	j["type"] = type;
}

void Arrow::fromJson(const QJsonObject& j)
{
	ShapeT::fromJson(j);
	color = j["color"].toInt();
	type = j["type"].toString();
}

void Arrow::createShape(QAxObject* slide) const
{
	CHECK_R(!tl::isSlide(slide), "Rect::createShape: not a slide object.");
	QAxObject* shapes = slide->querySubObject("Shapes");
	QAxObject* arrow = shapes->querySubObject("AddShape(int, float, float, float, float)", 33, tl::cm(left), tl::cm(top), tl::cm(width), tl::cm(height)); // 插入箭头
	QAxObject* arrowfill = arrow->querySubObject("Fill");
	CHECK_R(!arrowfill, "Failed to access Fill object of rectangle.");
	QAxObject* foreColor = arrowfill->querySubObject("ForeColor");
	CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
	foreColor->setProperty("RGB", color); // Set fill color
	QAxObject* arrowLine = arrow->querySubObject("Line");
	CHECK_R(!arrowLine, "Failed to access Line object of rectangle.");
	arrowLine->setProperty("Transparency", 1.0); // Hide the line
}

void Arrow::fromShape(QAxObject* obj)
{
	if (!tl::isArrow(obj))
	{
		spdlog::error("is not arrow");
		return;
	}

	left = obj->property("Left").toDouble();
	top = obj->property("Top").toDouble();
	width = obj->property("Width").toDouble();
	height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* lineFormat = obj->querySubObject("Line");
	CHECK_R(!lineFormat, "get line format failed!");
	QAxObject* foreColor = lineFormat->querySubObject("ForeColor");
	CHECK_R(!foreColor, "get fore Color failed!");
	color = foreColor->property("RGB").toInt();
}
