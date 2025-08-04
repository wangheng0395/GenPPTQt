#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QVector>
#include <QString>

#include "BibleRecord.h"
#include "Shape.h"

class QAxObject;

class Slide
{
public:
	Slide();
	virtual ~Slide();

	virtual void toJson(QJsonObject& j)const;
	virtual void fromJson(const QJsonObject& j);
	virtual void fromSlide(QAxObject* slide);
	virtual void dump(const char* path);
private:
	QVector<ShapeT*> _shapes;
};

class SlideT
{
public:
	SlideT() {}
	explicit SlideT(const QString& title, bool hasBottomPic = true);
public:
	virtual ~SlideT();
	virtual void createSlide(QAxObject* slide);

protected:
	QString _title{ "" };
	bool _hasBottomPic{ true };
};

class ShiliSlide :public SlideT
{
public:
	ShiliSlide() {}
	virtual void createSlide(QAxObject* slide);
};

class ZhengDaoSlide :public SlideT
{
public:
	ZhengDaoSlide() :SlideT("公祷") {}
	virtual void createSlide(QAxObject* slide);
};

class ZhengDaoSlide2 :public SlideT
{
public:
	ZhengDaoSlide2(const QString& zhuti, const QString& jy, const QString& jw)
		:SlideT("证道"), _zhuti(zhuti), _jiangYuan(jy), _jingWen(jw) {
	}
	virtual void createSlide(QAxObject* slide);
	QString _zhuti;
	QString _jiangYuan;
	QString _jingWen;
};

class FengxianSlide :public SlideT
{
public:
	FengxianSlide() :SlideT("祷告") {}
	virtual void createSlide(QAxObject* slide);
};

class RenzuiSlide :public SlideT
{
public:
	RenzuiSlide() :SlideT("认罪") {}
	virtual void createSlide(QAxObject* slide);
};

class GongdaoSlide :public SlideT
{
public:
	GongdaoSlide(const QString& gongdaoren) :SlideT("公祷"), _gongdaoren(gongdaoren) {}
	virtual void createSlide(QAxObject* slide);
	QString _gongdaoren;
};

class ZhudaowenSlide : public SlideT
{
public:
	ZhudaowenSlide() :SlideT("齐颂") {};
	virtual void createSlide(QAxObject* slide);
};

class ZhufuSlide : public SlideT
{
public:
	ZhufuSlide(const QString& zhufu) :SlideT("祝福"), _zhufu(zhufu) {};
	virtual void createSlide(QAxObject* slide);
	QString _zhufu{ "" };
};

class BibleSlide : public SlideT
{
public:
	BibleSlide() {};
	BibleSlide(const QString& title, const BibleRecord& rec, const QString& tail_ = "")
		:SlideT(title, true), _bibleRec(rec), tail(tail_) {
	};
public:
	virtual void createSlide(QAxObject* slide)override;
	void createBibleTitle(QAxObject* slide);
	BibleRecord _bibleRec;
	QString tail{ "" };
};

class DujingSlide : public BibleSlide
{
public:
	DujingSlide() {};
	DujingSlide(const BibleRecord& rec) :BibleSlide("读经", rec) {};
	virtual void createSlide(QAxObject* slide)override;
};

class XujiangSlide : public BibleSlide
{
public:
	XujiangSlide() {};
	XujiangSlide(const BibleRecord& rec) :BibleSlide("宣讲", rec) {};
	virtual void createSlide(QAxObject* slide)override;
};


class ShigeSlide
{
public:
	ShigeSlide() {};
	ShigeSlide(double arrLeft, double arrTop, const QString& picPath, double left, double top, double width, double height)
		:_arrLeft(arrLeft), _arrTop(arrTop), _picPath(picPath), _left(left), _top(top), _width(width), _height(height) {
	};
    void fromSlide(QAxObject* slide);
	virtual void createSlide(QAxObject* slide)const;

	QString _picPath{ "" };
	QString _shigeTitle{ "" };
	double _arrLeft{ 0 };
	double _arrTop{ 0 };
	double _left{ 0 };
	double _top{ 0 };
	double _width{ 0 };
	double _height{ 0 };
    bool _hasArrow{ false };
};
