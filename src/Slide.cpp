#include "Slide.h"

Slide::Slide()
{
}

Slide::~Slide()
{
}

void Slide::toJson(QJsonObject& j) const
{
    QJsonArray arr;
    for (const auto& sp: shapes)
    {
        QJsonObject j;
        sp.toJson(j);
        arr.append(j);
    }
    j["shapes"] = arr;
}

void Slide::fromJson(const QJsonObject& j)
{
    QJsonArray arr = j["shapes"].toArray();
    for (const auto& v: arr)
    {
        QJsonObject j = v.toObject();
        if (j["type"].toString() == "TextBox")
        {
            TextBox s;
            s.fromJson(j);
            shapes.append(s);
        }
        else if (j["type"].toString() == "Picture")
        {
            Picture s;
            s.fromJson(j);
            shapes.append(s);
        }
        else if (j["type"].toString() == "Rect")
        {
            Rect s;
            s.fromJson(j);
            shapes.append(s);
        }
    }
}
