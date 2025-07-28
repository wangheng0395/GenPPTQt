#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>


class QAxObject;

class ShapeT
{
public:
	ShapeT();
	virtual ~ShapeT();
	virtual void toJson(QJsonObject& j)const;
	virtual void fromJson(const QJsonObject& j);
	// Create the shape in the slide
	virtual void createShape(QAxObject* slide) const {};
	virtual void fromShape(QAxObject* shape) {};

public:
	double left;
	double top;
	double width;
	double height;
	QString type{ "base" };
};

class TextBox :public ShapeT
{
public:
	TextBox();
	~TextBox();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;

public:
	QString text;
	QString fontName;
	double size;
	int align; //! 0 left, 1 center, 2 right
	bool bold;
	int color; //! RGB color value
};

class Picture :public ShapeT
{
public:
	Picture();
	~Picture();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;

public:
	QString path;
};

class Rect :public ShapeT
{
public:
	Rect();
	~Rect();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;

public:
	int color;
};


class Arrow : public ShapeT
{
public:
	Arrow();
	void toJson(QJsonObject& j)const override;
	void fromJson(const QJsonObject& j)override;
	virtual void createShape(QAxObject* slide) const override;
	virtual void fromShape(QAxObject* shape)override;
public:
	int color;
};