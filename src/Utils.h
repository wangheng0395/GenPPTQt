#pragma once

#include <QString>
#include <QVector>

namespace ut
{
	bool isFileExists(const QString& path);
	QStringList getFilesInDir(const QString& path);
	int getLastDigitPos(const QString& s);
	bool removeFolder(const QString& path);

	int getNumberAtEnd(const QString& s);
	QString getStrForFile(const QString& filePath);
	QStringList getLinesForFile(const QString& filePath);
	bool writeStrToFile(const QString& filePath, const QString& content);
	QString getStrAfterQuote(const QString& s);
	QString removeBracketsAtHead(const QString& s);
	QString getStrAfterColon(const QString& s);
	QString removeNumbersFromString(QString s);
	QString removeSpaceAndPunctuationInString(const QString& s);
	QVector<int> getNumbersFromString(const QString& s);
	int getNumberFromString(const QString& s);
	QStringList getContentsBetweenBracketsCN(const QString& s);
	QStringList getContentsBetweenBracketsEN(const QString& s);
	QStringList getContentsBetweenAngleBracketsCN(const QString& s);
	QStringList getContentsBetweenAngleBracketsEN(const QString& s);
	QString getContentBetweenAngleBracketsCN(const QString& s); //! 获取第一个书名号中的内容

	QString getStrBetweenPounds(const QString& s);

}


