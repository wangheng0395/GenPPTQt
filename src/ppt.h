#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_ppt.h"

QT_BEGIN_NAMESPACE
namespace Ui { class pptClass; };
QT_END_NAMESPACE

class QAxObject;
class ppt : public QMainWindow
{
	Q_OBJECT

public:
	ppt(QWidget* parent = nullptr);
	~ppt();

public:
	void testPPT();
	void openPPTAndSavePictures(const QString& filePath, const QString& outputDir);
	void insertPictureToSlide(QAxObject* slide, const QString& imagePath, double left, double top, double width, double height);
	void openPPTAndChangeAllTextBoxSize();
	void onException(int code, const QString& source, const QString& desc, const QString& help);
	void testFindAllShapes();
private:
	Ui::pptClass* ui;
};

