#pragma once

#include <QString>
#include <QMap>


#include "BibleRecord.h"

class QAxObject;


class ReShape
{
public:
    ReShape(const QString& key, const QString& val = "") :_key(key), _val(val) {};
    QString _key;
    QString _val;
    virtual void replace(QAxObject* textRange);
};

class ReZhufu : public ReShape
{
public:
    ReZhufu(const QString& key, const QString& val, const QString& tail) :ReShape(key, val), _tail(tail) {}
    void replace(QAxObject* textRange)override;
    QString _tail;
};

class ReBible :public ReShape
{
public:
    ReBible(const QString& key, const BibleRecord& rec, const QString& tail) :ReShape(key), _rec(rec), _tail(tail) {};
    void replace(QAxObject* textRange)override;
    BibleRecord _rec;
    QString _tail;
};

class ReBibleTitle : public ReBible
{
public:
    ReBibleTitle(const QString& key, const BibleRecord& rec) :ReBible(key, rec, "") {};
    void replace(QAxObject* textRange)override;
};

class ReDujing :public ReBible
{
public:
    ReDujing(const QString& key, const BibleRecord& rec) :ReBible(key, rec, "") {};
    void replace(QAxObject* textRange)override;
};

class ReXuanjiang :public ReBible
{
public:
    ReXuanjiang(const QString& key, const BibleRecord& rec) :ReBible(key, rec, "") {};
    void replace(QAxObject* textRange)override;
};




