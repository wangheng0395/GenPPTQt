#pragma once

#include <QString>

struct BibleRecord {
    QString book{""};
    int chapter{-1};
    int start{-1};
    int end{-1};

    BibleRecord() {};
    BibleRecord(const QString& line);
    QString getTitle() const;
    void parse(const QString& line);
};