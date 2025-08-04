#include "Plan.h"

#include <QCoreApplication>

#include <spdlog/spdlog.h>

#include "Utils.h"
#include "AxTools.h"
#include "Bible.h"

Plan::Plan(const QString& path) : _path(path)
{
	spdlog::info("正在解析流程......");
	spdlog::info("流程名称：{}", path.toStdString());
	parse();
	spdlog::info("解析完成");
}

bool Plan::parseZhufu(const QString& line)
{
	if (line.startsWith("经文") || line.length() < 15) {
		ZhuFu.parse(line);
		if (ZhuFu.book.isEmpty())
		{
			return false;
		}
		zhufu_str = Bible::GBible().getVersesWithoutNumber(ZhuFu);
		zhufu_str.prepend("牧师：");
	}
	else {
		zhufu_str = line.trimmed();
		if (!zhufu_str.startsWith("牧师"))
		{
			zhufu_str.prepend("牧师：");
		}
	}
	return true;
}

void Plan::parseRenxin(const QString& line)
{
	if (line.contains("海德堡")) {
		RenXin = "海德堡要理问答";
		QStringList args = line.split("-");
		if (args.size() == 2) {
			haidebao_start = ut::getNumberFromString(args[0]);
			haidebao_end = ut::getNumberFromString(args[1]);
		}
		else {
			haidebao_start = ut::getNumberFromString(line);
			haidebao_end = ut::getNumberFromString(line);
		}
	}
	else if (line.contains("使徒信经")) {
		RenXin = "使徒信经";
	}
	else if (line.contains("尼西亚信经")) {
		RenXin = "尼西亚信经";
	}
	else if (line.contains("十诫")) {
		RenXin = "十诫";
	}

	if (haidebao_start > haidebao_end) {
		spdlog::warn("海德堡要理问答解析错误！");
	}
}

void Plan::parseChangshi(const QString& line)
{
	QString shige = ut::getContentBetweenAngleBracketsCN(line);
	if (shige == "爱使我们相聚一起" || shige == "阿门颂" || shige == "爱使我们相聚在一起" || shige == "阿们颂")
		return;
	ChangShi.append(shige);
}

void Plan::parse()
{
	QStringList lines = getTextFromDocx(_path);
	if (lines.isEmpty()) {
		spdlog::error("docx is empty!");
		return;
	}

	if (lines[0].length() > 10) {
		date = lines[0].left(ut::getLastDigitPos(lines[0]) + 1);
		if (!date.endsWith("日")) {
			date += "日";
		}
	}
	else {
		spdlog::error("日期解析失败!");
	}

	int dujingNum = 0;
	for (int i = 0; i < lines.size(); ++i) {
		QString line = lines[i].trimmed();
		if (line == "祝福") {
			if (!parseZhufu(lines[i + 1].trimmed()))
			{
				parseZhufu(lines[i + 2].trimmed());
			}
		}
		else if (line == "宣召") {
			XuanZhao.parse(lines[i + 1].trimmed());
		}
		else if (line == "宣赦") {
			XuanShe.parse(lines[i + 1].trimmed());
		}
		else if (line.contains("圣餐礼拜流程")) {
			has_shengcan = true;
		}
		else if (line == "读经" && dujingNum == 0) {
			DuJing.parse(lines[i + 1].trimmed());
			dujingNum++;
		}
		else if (line == "读经" && has_shengcan && dujingNum == 1) {
			ShengCanDuJing1.parse(lines[i + 1].trimmed());
			dujingNum++;
		}
		else if (line == "读经" && has_shengcan && dujingNum == 2) {
			ShengCanDuJing2.parse(lines[i + 1].trimmed());
			dujingNum++;
		}
		else if (line == "宣讲") {
			XuanJiang.parse(lines[i + 1].trimmed());
		}
		else if (line == "奉献") {
			FengXian.parse(lines[i + 1].trimmed());
		}
		else if (line == "公祷" && ut::getNumbersFromString(lines[i + 1].trimmed()).size() > 0) {
			GongDao.parse(lines[i + 1].trimmed());
		}
		else if (line == "本周公祷") {
			GongDaoRen = lines[i + 1].trimmed();
		}
		else if (line.startsWith("讲员")) {
			JiangYuan = ut::getStrAfterColon(line.trimmed());
		}
		else if (line.startsWith("主题")) {
			ZhuTi = ut::getStrAfterColon(line.trimmed());
			auto args = ut::getContentsBetweenAngleBracketsCN(ZhuTi);
			if (args.size() > 0)
				ZhuTi = args[0];
		}
		else if (line.startsWith("认信")) {
			parseRenxin(lines[i + 1].trimmed());
		}
		else if ((line.startsWith("唱诗") || line.startsWith("诗歌")) && line.contains("《")) {
			parseChangshi(line.trimmed());
		}
	}

	isParseSuccess = true;
}

QStringList Plan::getTextFromDocx(const QString& path)
{
	//return ut::getLinesForFile(path);
	return tl::getDocxContent(path).split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);
}


void test_plan()
{
	//QString planPath = QCoreApplication::applicationDirPath() + "/temp/0727.docx";
	QString planPath = QCoreApplication::applicationDirPath() + "/temp/1222.docx";

	Plan plan(planPath);
	spdlog::info("date:{}", plan.date.toStdString());
	spdlog::info("GongDaoRen:{}", plan.GongDaoRen.toStdString());
	spdlog::info("JiangYuan:{}", plan.JiangYuan.toStdString());
	spdlog::info("ZhuTi:{}", plan.ZhuTi.toStdString());
	spdlog::info("RenXin:{}", plan.RenXin.toStdString());
	spdlog::info("ChangShi:{}", plan.ChangShi.join("__").toStdString());
	spdlog::info("XuanZhao:{}", plan.XuanZhao.getTitle().toStdString());
	spdlog::info("XuanShe:{}", plan.XuanShe.getTitle().toStdString());
	spdlog::info("DuJing:{}", plan.DuJing.getTitle().toStdString());
	spdlog::info("XuanJiang:{}", plan.XuanJiang.getTitle().toStdString());
	spdlog::info("FengXian:{}", plan.FengXian.getTitle().toStdString());
	spdlog::info("GongDao:{}", plan.GongDao.getTitle().toStdString());
	spdlog::info("ZhuFu:{}", plan.ZhuFu.getTitle().toStdString());
	spdlog::info("zhufu_str:{}", plan.zhufu_str.toStdString());

}

