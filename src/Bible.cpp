#include "Bible.h"

#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QCoreApplication>

#include <spdlog/spdlog.h>

Bible::Bible(const QString& path)
{
	if (QFile::exists(path)) {
		QFile file(path);
		if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			QTextStream in(&file);
			in.setCodec("UTF-8");
			while (!in.atEnd()) {
				lines.append(in.readLine());
			}
			file.close();
			parseBooks();
		}
		else {
			spdlog::error("Failed to open file:{}", path.toStdString());
		}
	}
	else {
		spdlog::error("Bible path does not exist:{}", path.toStdString());

	}

}



const Bible& Bible::GBible()
{
	static QString biblePath = QCoreApplication::applicationDirPath() + "/data/bible.txt";
	static Bible bible(biblePath);
	return bible;
}

QStringList Bible::getVerses(const QString& bookName, int chapter, int start, int end)const
{
	if (bookName.isEmpty())
	{
		spdlog::error("经卷名为空！");
		return QStringList();
	}
	if (!books.contains(bookName))
	{
		spdlog::error("经卷未找到:{}", bookName.toStdString());
		return QStringList();
	}

	QStringList chapterLines;
	bool findChap = false;
	for (const QString& line : books[bookName])
	{
		QString pline = line.trimmed();
		if (pline == QString("%1 %2").arg(bookName).arg(chapter))
		{
			findChap = true;
		}
		else if (pline == QString("%1 %2").arg(bookName).arg(chapter + 1))
		{
			break;
		}
		else if (findChap)
		{
			chapterLines.append(pline);
		}
	}

	if (chapterLines.isEmpty())
	{
		spdlog::error("警告:{} 第{}章未找到", bookName.toStdString(), chapter);
		return QStringList();
	}

	QStringList verses;
	for (int i = start; i <= end; ++i)
	{
		if (i > 0 && i <= chapterLines.size() && !chapterLines[i - 1].isEmpty())
		{
			verses.append(chapterLines[i - 1]);
		}
		else
		{
			spdlog::error("警告:{} 第{}章第{}节未找到，可能是几节合成一节了", bookName.toStdString(), chapter, i);
			break;
		}
	}

	return verses;
}

QStringList Bible::getVersesByRecord(const BibleRecord& record)const
{
	return getVerses(record.book, record.chapter, record.start, record.end);
}

QString Bible::getVerseWithoutNumber(const QString& verse)const
{
	int spacePos = verse.indexOf(" ");
	if (spacePos != -1)
	{
		return verse.mid(spacePos + 1);
	}
	return verse;
}

QStringList Bible::getVersesNoNumByRecord(const BibleRecord& record)const
{
	QStringList verses = getVersesByRecord(record);
	QStringList result;
	for (const QString& verse : verses) {
		result.append(getVerseWithoutNumber(verse));
	}
	return result;
}

QString Bible::getVersesWithoutNumber(const BibleRecord& record)const
{
	QStringList verses = getVersesByRecord(record);
	QString text;
	for (const QString& verse : verses) {
		text.append(getVerseWithoutNumber(verse));
	}

	if (record.book.contains("诗")) {
		return removeBracketsAtHead(text);
	}
	return text;
}

void Bible::parseBooks()
{
	QString currentBook;
	for (const QString& line : lines) {
		QString pline = line.trimmed();
		if (bibleNames().contains(pline)) {
			currentBook = pline;
			books[currentBook] = QStringList();
		}
		else if (!currentBook.isEmpty()) {
			books[currentBook].append(line);
		}
	}
}

QString Bible::removeBracketsAtHead(const QString& s)const
{
	QRegularExpression regex(R"([)\）])");
	QRegularExpressionMatch match = regex.match(s);

	if (match.hasMatch()) {
		int pos = match.capturedStart();
		return s.mid(pos + 1);
	}

	return s;
}



void test_bible()
{
	//Bible bible("E:\\RD_PY\\forPPT2\\forPPT\\src\\data\\圣经-和合本.txt");
	const Bible& bible = Bible::GBible();
	//for (auto book : Bible::bibleNames())
	//{
	//    auto verses = bible.getVerses(book, 1, 1, 3);
	//    QString allText = verses.join("__");
	//    spdlog::info("{}:{}", book.toStdString(), allText.toStdString());
	//}

	auto verses = bible.getVerses("诗篇", 119, 1, 30);
	QString allText = verses.join("__");
	spdlog::info(allText.toStdString());
}