#pragma once

#include <QString>
#include <QStringList>
#include <QDebug>
#include <QRegularExpression>

#include "BibleRecord.h"

class Plan {
public:
	Plan(const QString& path);

	bool parseZhufu(const QString& line);

	void parseRenxin(const QString& line);

	void parseChangshi(const QString& line);

	void parse();

public:
	QString _path;
	QString date;
	QString GongDaoRen;
	QString JiangYuan;
	QString ZhuTi;
	bool has_shengcan = false;
	BibleRecord XuanZhao;
	BibleRecord XuanShe;
	BibleRecord DuJing;
	BibleRecord XuanJiang;
	BibleRecord FengXian;
	BibleRecord GongDao;
	BibleRecord ZhuFu;
	QString zhufu_str; //! 最终都用 str 表示
	BibleRecord ShengCanDuJing1;
	BibleRecord ShengCanDuJing2;
	QString RenXin;
	int haidebao_start = -1;
	int haidebao_end = -1;
	QStringList ChangShi;

	QStringList getTextFromDocx(const QString& path);

    bool isParseSuccess{ false };
};



