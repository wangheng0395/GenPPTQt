#pragma once

#include <QString>
#include <QObject>

class QAxObject;



namespace tl
{
	////! *28.3465
	//double operator"" _cm(long double x) {
	//	return static_cast<double>(x * 28.3465);
	//}

	////! *72.0
	//double operator"" _inch(long double x) {
	//	return static_cast<double>(x * 72.0);
	//}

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
    void getArrowLoc(QAxObject* obj, double& left, double& top);
	bool isRectangle(QAxObject* obj);
	bool isTextBox(QAxObject* obj);
	bool isPicture(QAxObject* obj);
    void getPictureLoc(QAxObject* obj, double& left, double& top, double& width, double& height);
	bool getFontPro(QAxObject* font, QString& name, double& size, int& bold, int& color);
	void setRangeSize(QAxObject* textRange, int start, int end, int size);
	void setRangeColor(QAxObject* textRange, int start, int end, int color);
	void setRangeLineSpace(QAxObject* textRange, double space);

	void creatLine(QAxObject* slide, double left, double top, double right, double top2, double weight, int color);
	void creatArrow(QAxObject* slide, double left, double top, double right, double top2);
	void creatArrow(QAxObject* slide, double left, double top);
	QAxObject* getArrow(QAxObject* slide);
	//! 单位为cm
	bool moveArrow(QAxObject* slide, double left, double top);
	void copySlide(QAxObject* slides, int page);
	void copySlide(QAxObject* slides, int page, int objPage);
	void deleteTextBoxHasBracket(QAxObject* slide); //! 只删除找到的第一个

	void printPropertyBag(QAxObject* obj, const QString& prefix);
	void printAutoShapeType(QAxObject* obj);
	void printShapeInfo(QAxObject* obj);

	QString getDocxContent(const QString& path);

	void replaceTextInPresentation(QAxObject* prs, const QString& old, const QString& newStr);

	void deleteShape(QAxObject* shape);
	QString getTextBoxContent(QAxObject* shape);
	QString getTextBoxContentByKey(QAxObject* shape, const QString& key);
	QString getKeyText(QAxObject* shape);
	QStringList getKeyTexts(QAxObject* shape);
    QString getShigeTitle(QAxObject* slide);
	bool isTextBoxContains(QAxObject* shape, const QString& key);
	QAxObject* getTextRange(QAxObject* shape); //! 获取text box 中的 text range
	QAxObject* getTextRangeByKey(QAxObject* slide, const QString& key);
	bool isSlideContainsKey(QAxObject* slide, const QString& key);
	void replaceTextRangeContent(QAxObject* textRange, const QString& key, const QString& val);


    class MsgObject :public QObject
    {
        Q_OBJECT
    public slots:
        void handleException(int code, const QString& source, const QString& desc, const QString& help);
    public:
        bool hasError{ false };
    };


}




