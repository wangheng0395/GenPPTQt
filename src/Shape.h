#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>


class QAxObject;

class ShapeT
{
public:
	ShapeT() {}
	ShapeT(double left_, double top_, double width_, double height_);
	virtual ~ShapeT();
	virtual void toJson(QJsonObject& j)const;
	virtual void fromJson(const QJsonObject& j);
	// Create the shape in the slide
	virtual void createShape(QAxObject* slide) const {};
	virtual void fromShape(QAxObject* shape) {};

public:
	double left;  //! 单位为cm
	double top;
	double width;
	double height;
	QString type{ "base" };
};

class TextBox :public ShapeT
{
public:
	TextBox() { type = "TextBox"; }
	TextBox(double left_, double top_, double width_, double height_, const QString& text_, double size_, int bold_, int color_);
	~TextBox();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;
	QAxObject* getTextRange() { return _textRange; }
private:
	void setQiYingColor(QAxObject* textRange)const;
public:
	mutable QString text{ "" };
	QString fontName{ "宋体" };
	double size{ 32 };
	int align{ 0 }; //! 1 left, 2 center, 3 right
	int bold{ 1 };
	int color{ 0 }; //! RGB color value
	bool replace_n{ true }; //! 用换行符取代字符串中的 "_"
	bool isQiYing{ false };
	mutable QAxObject* _textRange{ nullptr };
};

class Picture :public ShapeT
{
public:
	Picture() { type = "Picture"; };
	Picture(double left_, double top_, double width_, double height_, const QString& path_);
	~Picture();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;

public:
	mutable QString path;
};

class Rect :public ShapeT
{
public:
	Rect() { type = "Rect"; }
	Rect(double left_, double top_, double width_, double height_, int color_);
	~Rect();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;

public:
	int color{ 0 };
};


class Arrow : public ShapeT
{
public:
	Arrow() { type = "Arrow"; }
	Arrow(double left_, double top_, double width_, double height_, int color_);
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;
public:
	int color{ 0 };
};