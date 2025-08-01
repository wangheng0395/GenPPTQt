#include "Replace.h"

#include <algorithm>
#include <vector>
#include <set>

#include <QAxObject>
#include <QDebug>

#include <spdlog/spdlog.h>

#include "PptDefine.h"
#include "Bible.h"
#include "AxTools.h"
#include "Utils.h"

void ReShape::replace(QAxObject* textRange)
{
	if (_val.isEmpty()) return;
	tl::replaceTextRangeContent(textRange, _key, _val);
}

void ReZhufu::replace(QAxObject* textRange)
{
	int endStart = _val.size() + 1;
	_val.append("\n\n").append(_tail);
	int endEnd = _val.size();
	tl::replaceTextRangeContent(textRange, _key, _val);
	tl::setRangeColor(textRange, endStart, endEnd, 192);
}

void ReBible::replace(QAxObject* textRange)
{
	QString bibleStr = Bible::GBible().getVersesWithoutNumber(_rec);
	if (bibleStr.isEmpty())
	{
		spdlog::error("经文解析错误：{}", _key.toStdString());
		return;
	}
	bibleStr.prepend("主席：");
	int endStart = bibleStr.size() + 1;
	bibleStr.append("\n\n").append(_tail);
	int endEnd = bibleStr.size();
	tl::replaceTextRangeContent(textRange, _key, bibleStr);
	tl::setRangeColor(textRange, endStart, endEnd, 192);
}

void ReBibleTitle::replace(QAxObject* textRange)
{
	tl::replaceTextRangeContent(textRange, _key, _rec.getTitle());
}

void ReDujing::replace(QAxObject* textRange)
{
	CHECK_R(!textRange, "ReDujing::replace: text range is null");

	QStringList verses = Bible::GBible().getVersesNoNumByRecord(_rec);
	int lineNum = verses.size();
	QStringList lines;
	for (size_t i = 0; i < lineNum; i++)
	{
		QString prefix = i == lineNum - 1 ? "齐颂：" : i % 2 == 0 ? "主席：" : "会众：";
		QString newLine = prefix + verses[i];
		lines.append(newLine);
	}
	QString para = lines.join("\n");

	tl::replaceTextRangeContent(textRange, _key, para);

	//QStringList lines2 = para.split("\n");
	//int lineNum = lines.size();
	int start = 1;
	int end = 0;
	for (size_t i = 0; i < lineNum; i++)
	{
		start = end + 1;
		int lineSize = lines[i].size();
		end = start + lineSize;
		int curColor = i == lineNum - 1 ? 3243501 : i % 2 == 0 ? 0 : 192;
		QAxObject* subRange = textRange->querySubObject("Characters(int,int)", start, end);
		CHECK_R(!subRange, "sub range is null");
		QAxObject* font = subRange->querySubObject("Font");
		if (font)
		{
			QAxObject* colorPro = font->querySubObject("Color");
			if (colorPro)
				colorPro->setProperty("RGB", curColor);
		}
	}

}

void ReXuanjiang::replace(QAxObject* textRange)
{
	QStringList verses = Bible::GBible().getVersesByRecord(_rec);
	QString para = verses.join("\n");
	tl::replaceTextRangeContent(textRange, _key, para);
}

void test_replace(QAxObject* slides)
{
	//![1] 移除多余的
	int nSlide = slides->dynamicCall("Count").toInt();
	std::set<int> idset;
	//! 圣餐
	bool hasShengcan = false;
	if (!hasShengcan)
	{
		int shengcanStart{ 0 }, shengcanEnd{ 0 };
		for (int i = 1; i <= nSlide; ++i) {
			QAxObject* slide = slides->querySubObject("Item(int)", i);
			CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
			if (tl::isSlideContainsKey(slide, "#圣餐日期#"))
				shengcanStart = i;
			if (tl::isSlideContainsKey(slide, "#圣餐结束#"))
				shengcanEnd = i;
		}
		if (shengcanStart != 0 && shengcanEnd != 0)
		{
			for (int i = shengcanStart; i <= shengcanEnd; i++)
				idset.insert(i);
		}
	}
	//! 认信
	for (int i = 1; i <= nSlide; ++i)
	{
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
		if (tl::isSlideContainsKey(slide, "#renxin") && !tl::isSlideContainsKey(slide, "#renxin_shijie"))
		{
			idset.insert(i);
		}
	}
	//!排序
	std::vector<int>idxsToDelete;
	idxsToDelete.insert(idxsToDelete.end(), idset.begin(), idset.end());
	std::sort(idxsToDelete.begin(), idxsToDelete.end(), [](int a, int b) {return a > b; });
	//! 删除
	for (int i : idxsToDelete)
	{
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
		slide->dynamicCall("Delete()");
	}
	//! 删除后重新获取nSlide！！
	nSlide = slides->dynamicCall("Count").toInt();

	//! [2] 执行替换
	BibleRecord rec("彼前1:16-19");
	QMap<QString, ReShape*> key_fun_map = {
		{"#宣召章节#", new ReBibleTitle("#宣召章节#",rec)},
		{"#宣召经文#", new ReBible("#宣召经文#",rec,"会众：阿们！")},
		{"#宣赦章节#", new ReBibleTitle("#宣赦章节#",rec)},
		{"#宣赦经文#", new ReBible("#宣赦经文#",rec,"会众：阿们！")},
		{"#读经章节#", new ReBibleTitle("#读经章节#",rec)},
		{"#读经经文#", new ReDujing("#读经经文#",rec)},
		{"#宣讲章节#", new ReBibleTitle("#宣讲章节#",rec)},
		{"#宣讲经文#", new ReXuanjiang("#宣讲经文#",rec)},
		{"#主题#", new ReShape("#主题#","主题主题主题")},
		{"#证道章节#", new ReShape("#证道章节#",rec.getTitle())},
		{"#讲员#", new ReShape("#讲员#","牧师")},
		{"#圣餐经文章节#", new ReBibleTitle("#圣餐经文章节#",rec)},
		{"#圣餐经文#", new ReBible("#圣餐经文#",rec,"")},
		{"#圣餐经文章节2#", new ReBibleTitle("#圣餐经文章节2#",rec)},
		{"#圣餐经文2#", new ReBible("#圣餐经文2#",rec,"")},
		{"#奉献章节#", new ReBibleTitle("#奉献章节#",rec)},
		{"#奉献经文#", new ReBible("#奉献经文#",rec,"会众：感谢上帝！")},
		{"#公祷章节#", new ReBibleTitle("#公祷章节#",rec)},
		{"#公祷经文#", new ReBible("#公祷经文#",rec,"会众：哈利路亚！阿们！")},
		{"#公祷人员#", new ReShape("#公祷人员#","公祷人")},
		{"#祝福#", new ReShape("#祝福#","祝福内容")},
		{"#唱诗1#", new ReShape("#唱诗1#","《诗歌》")},
		{"#唱诗2#", new ReShape("#唱诗2#","《诗歌》")},
		{"#唱诗3#", new ReShape("#唱诗3#","《诗歌》")},
		{"#唱诗4#", new ReShape("#唱诗4#","《诗歌》")},
		{"#唱诗5#", new ReShape("#唱诗5#","《诗歌》")},
		{"#圣餐唱诗#", new ReShape("#圣餐唱诗#","《诗歌》")},
		{"#日期#", new ReShape("#日期#","2025年8月3号")},
		{"#圣餐日期#", new ReShape("#圣餐日期#","2025年8月3号")},
	};

	for (int i = 1; i <= nSlide; ++i) {
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));

		QAxObject* shapes = slide->querySubObject("Shapes");
		CHECK_R(!shapes, QString("Failed to access Shapes collection on slide %1").arg(i));

		int shapeCount = shapes->dynamicCall("Count").toInt();
		for (int j = 1; j <= shapeCount; ++j) {
			QAxObject* shape = shapes->querySubObject("Item(int)", j);
			CHECK_R(!shape, QString("Failed to access shape %1 on slide %2").arg(j).arg(i));

			if (!tl::isTextBox(shape))
				continue;

			QStringList keys = tl::getKeyTexts(shape);
			if (keys.isEmpty()) continue;
			for (const QString& key : keys)
			{
				if (key_fun_map.contains(key))
				{
					key_fun_map[key]->replace(tl::getTextRange(shape));
				}
			}

		}
	}


}


