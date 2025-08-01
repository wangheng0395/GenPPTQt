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

    int getShapeType(QAxObject* obj);
	bool hasProperty(QAxObject* obj, const char* name);
	bool isShapeNameContains(QAxObject* obj, const char* name);
	bool isArrow(QAxObject* obj);
	bool isRectangle(QAxObject* obj);
	bool isTextBox(QAxObject* obj);
	bool isPicture(QAxObject* obj);
	bool getFontPro(QAxObject* font, QString& name, double& size, int& bold, int& color);
    void setRangeSize(QAxObject* textRange, int start, int end, int size);
    void setRangeColor(QAxObject* textRange, int start, int end, int color);
    void setRangeLineSpace(QAxObject* textRange, double space);


	void printPropertyBag(QAxObject* obj, const QString& prefix);
	void printAutoShapeType(QAxObject* obj);
	void printShapeInfo(QAxObject* obj);

	QString getDocxContent(const QString& path);

	void replaceTextInPresentation(QAxObject* prs, const QString& old, const QString& newStr);

    QString getTextBoxContent(QAxObject* shape);
    QString getTextBoxContentByKey(QAxObject* shape, const QString& key);
    QString getKeyText(QAxObject* shape);
    QStringList getKeyTexts(QAxObject* shape);
    bool isTextBoxContains(QAxObject* shape, const QString& key);
    QAxObject* getTextRange(QAxObject* shape); //! 获取text box中的textrange
    QAxObject* getTextRangeByKey(QAxObject* slide, const QString& key);
    bool isSlideContainsKey(QAxObject* slide, const QString& key);
    void replaceTextRangeContent(QAxObject* textRange, const QString& key, const QString& val);
}




