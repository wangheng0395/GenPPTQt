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

	int left;
	int top;
	int width;
	int height;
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


	QString text;
	QString font;
	int size;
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


	int color;
};
