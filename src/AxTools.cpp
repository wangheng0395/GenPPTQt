#include "AxTools.h"

#include <QAxObject>
#include <QVariant>
#include <QDebug>

#include <spdlog/spdlog.h>

#include "PptDefine.h"

bool tl::isSlide(QAxObject* obj)
{
	if (!obj) return false;
	QVariant slideId = obj->property("SlideID");
	int type = obj->property("Type").toInt();
	return slideId.isValid() && slideId.toInt() > 0;
}

//void AxTools::clearSlide(QAxObject* obj)
//{
//	if (!isSlide(obj))
//	{
//		return;
//	}
//	// remove all shapes from the slide
//	if (!obj) return;
//	QAxObject* shapes = obj->querySubObject("Shapes");
//	if (shapes) {
//		QAxObject* items = shapes->querySubObject("Item(int)", 1);
//		while (items) {
//			shapes->querySubObject("Item(int)", 1)->dynamicCall("Delete()");
//			items = shapes->querySubObject("Item(int)", 1);
//		}
//	}
//}


void tl::clearSlide(QAxObject* slide)
{
	if (!isSlide(slide)) return;
	QAxObject* shapes = slide->querySubObject("Shapes");
	if (!shapes) {
		qDebug() << "Failed to access Shapes collection.";
		return;
	}
	int shapeCount = shapes->property("Count").toInt();
	for (int i = shapeCount; i >= 1; --i) { // Iterate in reverse to avoid index shifting
		QAxObject* shape = shapes->querySubObject("Item(int)", i);
		if (!shape) {
			qDebug() << "Failed to access shape at index" << i;
			continue;
		}
		shape->dynamicCall("Delete()");
	}

}
double tl::cm(double in)
{
	return in * 28.3465;// 1 cm = 28.3465 points in PowerPoint
}

double tl::toCm(double in)
{
	return in / 28.3465; // Convert points to cm
}

void tl::toCm2(double& in)
{
	in /= 28.3465;
}

double tl::inch(double in)
{
	return in * 72.0; // 1 inch = 72 points in PowerPoint
}

double tl::toInch(double in)
{
	return in / 72.0; // Convert points to inches
}

void tl::toInch2(double& in)
{
	in /= 72.0;
}

bool tl::hasProperty(QAxObject* obj, const char* name)
{
	if (!obj)
		return false;
	auto namePro = obj->property(name);
	if (!namePro.isValid())
		return false;
	return true;
}

bool tl::isShapeNameContains(QAxObject* obj, const char* name)
{
	if (!hasProperty(obj, "Name"))
		return false;
	QString shapeName = obj->property("Name").toString(); // 获取形状的名称
	if (shapeName.contains(name))
		return true;
	return false;
}

bool tl::isArrow(QAxObject* obj)
{
	return isShapeNameContains(obj, "Straight Arrow Connector");
}

bool tl::isRectangle(QAxObject* obj)
{
	return isShapeNameContains(obj, "Rectangle");
}

bool tl::isTextBox(QAxObject* obj)
{
	return isShapeNameContains(obj, "TextBox");
}

bool tl::isPicture(QAxObject* obj)
{
	return isShapeNameContains(obj, "Picture");
}

void tl::printPropertyBag(QAxObject* obj, const QString& prefix)
{
	qDebug() << prefix << "Property Bag:";
	auto properties = obj->propertyBag();
	for (auto it = properties.constBegin(); it != properties.constEnd(); ++it)
	{
		qDebug() << prefix << it.key() << ":" << it.value();
	}
}

void tl::printAutoShapeType(QAxObject* obj)
{
	if (!obj)
	{
		spdlog::error("Invalid QAxObject provided for printAutoShapeType.");
		return;
	}
	auto sptype = obj->dynamicCall("AutoShapeType");
	if (sptype.isValid())
	{
		qDebug() << "auto shape type:" << sptype; // 输出箭头形状类型
	}
}

bool getFontPro(QAxObject* font, QString& name, double& size, bool& bold, int& color)
{
	if (!font)
		return false;
	name = font->property("Name").toString();
	size = font->property("Size").toDouble();
	bold = font->property("Bold").toBool();
	QAxObject* colorPro = font->querySubObject("Color");
	color = colorPro->property("RGB").toInt();
	//colorPro->setProperty("RGB", 5212367);
	return true;
}


static void printTextBox(QAxObject* obj)
{
	if (!tl::isTextBox(obj))
	{
		spdlog::error("is not text box");
		return;
	}
	double left = obj->property("Left").toDouble();
	double top = obj->property("Top").toDouble();
	double width = obj->property("Width").toDouble();
	double height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* textFrame = obj->querySubObject("TextFrame");
	CHECK_R(!textFrame, "Failed to access TextFrame.");
	QAxObject* textRange = textFrame->querySubObject("TextRange");
	QAxObject* font = textRange->querySubObject("Font");
	CHECK_R(!font, "font is null");
	QString name;
	double size;
	bool bold;
	int color;
	tl::getFontPro(font, name, size, bold, color);
	QString text = textRange->property("Text").toString();
	QStringList lines = text.split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);
	spdlog::info("textbox: left:{}, top:{}, wid:{}, height:{}", left, top, width, height);
	spdlog::info("font: name:{}; size:{}; bold:{}; color:{}", name.toStdString().c_str(), size, bold, color);
	for (const auto& line : lines)
	{
		spdlog::info("text line: {}", line.toStdString().c_str());
	}
}

static void printRectangle(QAxObject* obj)
{
	if (!tl::isRectangle(obj))
	{
		spdlog::error("is not rectangle");
		return;
	}
	double left = obj->property("Left").toDouble();
	double top = obj->property("Top").toDouble();
	double width = obj->property("Width").toDouble();
	double height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* fill = obj->querySubObject("Fill");
	CHECK_R(!fill, "Failed to access Fill.");
	QAxObject* foreColor = fill->querySubObject("ForeColor");
	CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
	int colorIdx = foreColor->property("RGB").toInt();
	spdlog::info("rectangle: left:{}, top:{}, wid:{}, height:{}, color:{}", left, top, width, height, colorIdx);
}

static void printPicture(QAxObject* obj)
{
	if (!tl::isPicture(obj))
	{
		spdlog::error("is not picture");
		return;
	}
	double left = obj->property("Left").toDouble();
	double top = obj->property("Top").toDouble();
	double width = obj->property("Width").toDouble();
	double height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	spdlog::info("picture: left:{}, top:{}, wid:{}, height:{}", left, top, width, height);
}

static void printArrow(QAxObject* obj)
{
	if (!tl::isArrow(obj))
	{
		spdlog::error("is not arrow");
		return;
	}

	double left = obj->property("Left").toDouble();
	double top = obj->property("Top").toDouble();
	double width = obj->property("Width").toDouble();
	double height = obj->property("Height").toDouble();
	tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
	QAxObject* lineFormat = obj->querySubObject("Line");
	CHECK_R(!lineFormat, "get line format failed!");
	QAxObject* foreColor = lineFormat->querySubObject("ForeColor");
	CHECK_R(!foreColor, "get fore Color failed!");
	int colorIdx = foreColor->property("RGB").toInt();

	spdlog::info("arrow: left:{}, top:{}, wid:{}, height:{}, color:{}", left, top, width, height, colorIdx);
}


void tl::printShapeInfo(QAxObject* obj)
{
	QString shapeName = obj->property("Name").toString(); // 获取形状的名称
	int shapeType = -1;
	QVariant typeVariant = obj->dynamicCall("Type"); // 使用 dynamicCall 获取 Type 属性
	if (typeVariant.isValid())
	{
		shapeType = typeVariant.toInt(); // 将结果转换为整数
	}
	spdlog::info("形状名称：{}; 类型：{}", shapeName.toStdString().c_str(), shapeType);

	if (isTextBox(obj))
	{
		printTextBox(obj);
	}
	else if (isRectangle(obj))
	{
		printRectangle(obj);
	}
	else if (isPicture(obj))
	{
		printPicture(obj);
	}
	else if (isArrow(obj))
	{
		printArrow(obj);
	}

}
