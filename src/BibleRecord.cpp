#include "BibleRecord.h"

#include <QRegularExpression>
#include <QStringList>

#include <spdlog/spdlog.h>

#include "Utils.h"
#include "Bible.h"

BibleRecord::BibleRecord(const QString& line)
{
    parse(line);
}

QString BibleRecord::getTitle() const
{
    const auto& bibleNameAbbr = Bible::mapNameAbbr();
    if (!bibleNameAbbr.contains(book)) {
        return QString();
    }
    if (start == end) {
        return QString("%1%2:%3").arg(bibleNameAbbr[book]).arg(chapter).arg(start);
    }
    return QString("%1%2:%3-%4").arg(bibleNameAbbr[book]).arg(chapter).arg(start).arg(end);
}

void BibleRecord::parse(const QString& s)
{
    QString text = s;
    text.replace("：", ":");

    QStringList args = text.split(":");
    QString bookStr;
    QString versesStr;

    if (args.size() == 3) {
        bookStr = args[1];
        versesStr = args[2];
    }
    else if (args.size() == 2) {
        bookStr = args[0];
        versesStr = args[1];
    }
    else {
        spdlog::warn("经文解析失败:{}", s.toStdString());
        return;
    }
    const auto& bibleAbbrs = Bible::bibleAbbrs();
    const auto& bibleAbbrName = Bible::mapAbbrName();
    const auto& bibleNames = Bible::bibleNames();
    QString bstr = ut::removeNumbersFromString(bookStr);
    if (bibleAbbrs.contains(bstr)) {
        book = bibleAbbrName[bstr];
    }
    else if (bibleNames.contains(bstr)) {
        book = bstr;
    }
    else {
        spdlog::warn("经文解析失败:{}", s.toStdString());
        return;
    }

    chapter = ut::getNumberFromString(bookStr);
    QStringList versesArgs = versesStr.split("-");

    if (versesArgs.size() == 2) {
        start = ut::getNumberFromString(versesArgs[0]);
        end = ut::getNumberFromString(versesArgs[1]);
    }
    else {
        start = ut::getNumberFromString(versesArgs[0]);
        end = start;
    }
}
