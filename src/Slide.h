#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QVector>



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
	QVector<ShapeT> _shapes;
};









