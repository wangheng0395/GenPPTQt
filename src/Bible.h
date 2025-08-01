#pragma once

#include <QMap>
#include <QString>
#include <QSet>

#include "BibleRecord.h"



class Bible
{
public:
    Bible(const QString& biblePath);

public:
    static const QMap<QString, QString>& mapAbbrName();
    static const QMap<QString, QString>& mapNameAbbr();
    static const QStringList& bibleNames();
    static const QStringList& bibleAbbrs();
public:
    static const Bible& GBible();
    QStringList getVerses(const QString& bookName, int chapter, int start, int end) const;

    //! 返回列表，带编号
    QStringList getVersesByRecord(const BibleRecord& record)const;

    QString getVerseWithoutNumber(const QString& verse)const;

    //! 返回列表，不带编号
    QStringList getVersesNoNumByRecord(const BibleRecord& record)const;
    //! 返回完整段落，不带编号
    QString getVersesWithoutNumber(const BibleRecord& record)const;

    void parseBooks();

    QString removeBracketsAtHead(const QString& s)const;

private:
    QString _biblePath;
    QStringList lines;
    QMap<QString, QStringList> books;
};


