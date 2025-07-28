#pragma once

#include <QString>

class QAxObject;

namespace tl
{
	bool isSlide(QAxObject* obj);
	void clearSlide(QAxObject* obj);
	double cm(double in);
	double toCm(double in);
	void toCm2(double& in);
	double inch(double in);
	double toInch(double in);
	void toInch2(double& in);

	bool hasProperty(QAxObject* obj, const char* name);
	bool isShapeNameContains(QAxObject* obj, const char* name);
	bool isArrow(QAxObject* obj);
	bool isRectangle(QAxObject* obj);
	bool isTextBox(QAxObject* obj);
	bool isPicture(QAxObject* obj);
	bool getFontPro(QAxObject* font, QString& name, double& size, bool& bold, int& color);

	void printPropertyBag(QAxObject* obj, const QString& prefix);
	void printAutoShapeType(QAxObject* obj);
	void printShapeInfo(QAxObject* obj);

}




