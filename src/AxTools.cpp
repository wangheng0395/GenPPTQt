#include "AxTools.h"

#include <QAxObject>
#include <QVariant>
#include <QDebug>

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

double tl::inch(double in)
{
	return in * 72.0; // 1 inch = 72 points in PowerPoint
}

double tl::toInch(double in)
{
	return in / 72.0; // Convert points to inches
}

void tl::printPropertyBag(QAxObject* obj, const QString& prefix)
{
	qDebug() << prefix << "Property Bag:";
	auto properties = obj->propertyBag();
	for (auto it = properties.constBegin(); it != properties.constEnd(); ++it) {
		qDebug() << prefix << it.key() << ":" << it.value();
	}
}

void tl::printAutoShapeType(QAxObject* obj)
{
	if (!obj)
	{
		qDebug() << "Invalid QAxObject provided for printAutoShapeType.";
		return;
	}
	auto sptype = obj->dynamicCall("AutoShapeType");
	if (sptype.isValid())
	{
		qDebug() << "auto shape type:" << sptype; // 输出箭头形状类型
	}
}
