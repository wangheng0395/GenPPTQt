#include "Slide.h"

#include <QFile>
#include <QAxObject>

#include <spdlog/spdlog.h>

#include "AxTools.h"

Slide::Slide()
{
}

Slide::~Slide()
{
}

void Slide::toJson(QJsonObject& j) const
{
	QJsonArray arr;
	for (const auto& sp : _shapes)
	{
		QJsonObject j;
		sp.toJson(j);
		arr.append(j);
	}
	j["shapes"] = arr;
}

void Slide::fromJson(const QJsonObject& j)
{
	QJsonArray arr = j["shapes"].toArray();
	for (const auto& v : arr)
	{
		QJsonObject j = v.toObject();
		if (j["type"].toString() == "TextBox")
		{
			TextBox s;
			s.fromJson(j);
			_shapes.append(s);
		}
		else if (j["type"].toString() == "Picture")
		{
			Picture s;
			s.fromJson(j);
			_shapes.append(s);
		}
		else if (j["type"].toString() == "Rect")
		{
			Rect s;
			s.fromJson(j);
			_shapes.append(s);
		}
		else if (j["type"].toString() == "Arrow")
		{
			Arrow s;
			s.fromJson(j);
			_shapes.append(s);
		}
	}
}

void Slide::fromSlide(QAxObject* slide)
{
	if (!tl::isSlide(slide))
	{
		return;
	}
	QAxObject* shapes = slide->querySubObject("Shapes");
	int shapeCount = shapes->property("Count").toInt();
	for (int i = 1; i <= shapeCount; i++)
	{
		QAxObject* shape = shapes->querySubObject("Item(int)", i); // 获取第 j 个形状
		if (!shape) {
			spdlog::error("failed to access shape!");
			continue;
		}
		if (tl::isTextBox(shape))
		{
			TextBox box;
			box.fromShape(shape);
			_shapes.append(box);
		}
		else if (tl::isRectangle(shape))
		{
			Rect rect;
			rect.fromShape(shape);
			_shapes.append(rect);
		}
		else if (tl::isPicture(shape))
		{
			Picture pic;
			pic.fromShape(shape);
			_shapes.append(pic);
		}
		else if (tl::isArrow(shape))
		{
			Arrow arrow;
			arrow.fromShape(shape);
			_shapes.append(arrow);
		}
	}
}

void Slide::dump(const char* path)
{
	QJsonObject j;
	toJson(j);
	QJsonDocument jsonDocument(j);

	// 打开文件以写入
	QFile file("output.json");
	if (!file.open(QIODevice::WriteOnly)) {
		spdlog::error("无法打开文件进行写入");
		return;
	}
	file.write(jsonDocument.toJson(QJsonDocument::JsonFormat::Indented));
	file.close();
}
