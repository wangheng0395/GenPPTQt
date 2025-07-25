#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QVector>

#include "Shape.h"


class Slide
{
public:
    Slide();
    ~Slide();

    virtual void toJson(QJsonObject& j)const;
    virtual void fromJson(const QJsonObject& j);

private:
    QVector<ShapeT> shapes;
};









