#pragma once

#include <QString>

class QAxObject;

namespace tl
{
	bool isSlide(QAxObject* obj);
	void clearSlide(QAxObject* obj);
	double cm(double in);
	double toCm(double in);
	double inch(double in);
	double toInch(double in);
	void printPropertyBag(QAxObject* obj, const QString& prefix);
	void printAutoShapeType(QAxObject* obj);
}




