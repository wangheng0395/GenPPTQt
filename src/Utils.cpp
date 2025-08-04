#include "Utils.h"

#include <QRegularExpression>
#include <QFile>
#include <QDir>
#include <QTextStream>

#include <spdlog/spdlog.h>

namespace ut
{
	bool isFileExists(const QString& path)
	{
		return QFile::exists(path);
	}

	QStringList getFilesInDir(const QString& path)
	{
		QDir dir(path);
		if (!dir.exists()) {
			spdlog::error("Directory does not exist: {}", path.toStdString());
			return QStringList();
		}

		// 设置过滤器只获取文件（不包含目录）
		dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);

		// 获取所有文件列表（带完整路径）
		return dir.entryList().replaceInStrings(QRegExp("^"), dir.path() + "/");
	}

	int getLastDigitPos(const QString& s)
	{
		QRegularExpression regex("\\d");
		int lastPos = -1;
		QRegularExpressionMatchIterator it = regex.globalMatch(s);
		while (it.hasNext()) {
			QRegularExpressionMatch match = it.next();
			lastPos = match.capturedStart();
		}
		return lastPos;
	}

	bool removeFolder(const QString& path)
	{
		QDir dir(path);
		if (!dir.exists())
		{
			return false;
		}
		return dir.removeRecursively();
	}

	int getNumberAtEnd(const QString& s)
	{
		QRegularExpression regex("\\d+$");
		QRegularExpressionMatch match = regex.match(s);

		if (match.hasMatch()) {
			bool ok;
			int number = match.captured(0).toInt(&ok);
			if (ok) {
				return number;
			}
		}
		spdlog::error("getNumberAtEnd: No number found at the end of string");
		return -1;
	}


	QString getStrForFile(const QString& filePath) {
		QFile file(filePath);
		if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
			spdlog::error("Failed to open file:{}", filePath.toStdString());
			return QString();
		}

		QTextStream in(&file);
		in.setCodec("UTF-8"); // 设置编码为 UTF-8
		QString content = in.readAll();
		file.close();

		return content;
	}

	QStringList getLinesForFile(const QString& filePath)
	{
		QString content = getStrForFile(filePath);
		QStringList lines = content.split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);
		return lines;
	}

	bool writeStrToFile(const QString& filePath, const QString& content) {
		QFile file(filePath);
		if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
			spdlog::error("Failed to open file for writing:{}", filePath.toStdString());
			return false;
		}

		QTextStream out(&file);
		out.setCodec("UTF-8"); // 设置编码为 UTF-8
		out << content;
		file.close();

		return true;
	}


	QString getStrAfterQuote(const QString& s) {
		int start = s.indexOf('"');
		int end = s.lastIndexOf('"');

		if (start == -1 || end == -1 || start == end) {
			return QString(); // 如果没有找到引号或只有一个引号，返回空字符串
		}

		return s.mid(start + 1, end - start - 1);
	}



	QString removeBracketsAtHead(const QString& s) {
		QRegularExpression regex(R"([)\）])");
		QRegularExpressionMatch match = regex.match(s);

		if (match.hasMatch()) {
			int pos = match.capturedStart();
			return s.mid(pos + 1);
		}

		return s;
	}
	QString getStrAfterColon(const QString& s) {
		QStringList args = s.split(QRegularExpression(":|："));

		// 过滤空字符串
		args.erase(std::remove_if(args.begin(), args.end(), [](const QString& str) {
			return str.isEmpty();
			}), args.end());

		if (args.size() < 2) {
			spdlog::error("gets_str_after_colon: No colon found in string");

			return QString();
		}

		return args[1];
	}
	QString removeNumbersFromString(QString s) {
		QRegularExpression regex(R"(\d+)");
		return s.replace(regex, "");
	}

	QString removeSpaceAndPunctuationInString(const QString& s)
	{
		QString result;
		for (const QChar& ch : s) {
			if (!ch.isPunct() && !ch.isSpace()) {
				result.append(ch);
			}
		}
		return result;
	}

	QVector<int>  getNumbersFromString(const QString& s) {
		QRegularExpression regex(R"(\d+)");
		QRegularExpressionMatchIterator matches = regex.globalMatch(s);

		QStringList numbers;
		while (matches.hasNext()) {
			QRegularExpressionMatch match = matches.next();
			numbers.append(match.captured(0));
		}
		QVector<int> result;
		for (const auto& aStr : numbers)
		{
			bool isOK;
			int res = aStr.toInt(&isOK);
			if (isOK)
			{
				result.append(res);
			}
		}
		return result;
	}

	int getNumberFromString(const QString& s)
	{
		QVector<int> nums = getNumbersFromString(s);
		if (nums.empty())
		{
			return -1;
		}
		return nums[0];
	}


	QStringList getContentsBetweenBracketsCN(const QString& s) {
		QStringList results;
		QStringList parts = s.split("（");

		for (int i = 1; i < parts.size(); ++i) {
			int end = parts[i].indexOf("）");
			if (end != -1) {
				results.append(parts[i].left(end));
			}
		}

		return results;
	}

	QStringList getContentsBetweenBracketsEN(const QString& s) {
		QStringList results;
		QStringList parts = s.split("(");

		for (int i = 1; i < parts.size(); ++i) {
			int end = parts[i].indexOf(")");
			if (end != -1) {
				results.append(parts[i].left(end));
			}
		}

		return results;
	}

	QStringList getContentsBetweenAngleBracketsCN(const QString& s) {
		QStringList results;
		QStringList parts = s.split("《");

		for (int i = 1; i < parts.size(); ++i) {
			int end = parts[i].indexOf("》");
			if (end != -1) {
				results.append(parts[i].left(end));
			}
		}

		return results;
	}

	QStringList getContentsBetweenAngleBracketsEN(const QString& s) {
		QStringList results;
		QStringList parts = s.split(">");

		for (int i = 1; i < parts.size(); ++i) {
			int end = parts[i].indexOf("<");
			if (end != -1) {
				QString res = parts[i].left(end).trimmed();
				if (!res.isEmpty()) {
					results.append(res);
				}
			}
		}

		return results;
	}
	QString getContentBetweenAngleBracketsCN(const QString& s) {
		QStringList parts = s.split("《");
		if (parts.size() < 2) {
			spdlog::error("get_content_between_angle_brackets: No angle brackets found in string");
			return QString();
		}

		int end = parts[1].indexOf("》");
		if (end == -1) {
			spdlog::error("get_content_between_angle_brackets: No closing angle bracket found in string");
			return QString();
		}
		return parts[1].left(end);
	}

	QString getStrBetweenPounds(const QString& s)
	{
		//QRegularExpression regex("#.*?#");  // 非贪婪匹配两个#之间的内容
		//QRegularExpressionMatch match = regex.match(s);
		//if (match.hasMatch())
		//    return match.captured(1);
		//return QString();

		QString res;
		int fpos = s.indexOf('#');
		int lpos = s.lastIndexOf('#');
		if (fpos != -1 && lpos != -1 && fpos < lpos)
		{
			res = s.mid(fpos, lpos - fpos + 1);
		}
		return res;

	}



}




