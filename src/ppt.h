#pragma once

#include <QString>

class QAxObject;
class ppt
{

public:
	ppt();
	~ppt();

public:
	void testPPT();
	void openPPTAndSavePictures(const QString& filePath, const QString& outputDir);
	void insertPictureToSlide(QAxObject* slide, const QString& imagePath, double left, double top, double width, double height);
	void openPPTAndChangeAllTextBoxSize();
	void onException(int code, const QString& source, const QString& desc, const QString& help);
	void testFindAllShapes();
	void testReplaceText();

};

