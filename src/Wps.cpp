#include "Wps.h"

#include <QAxObject>
#include <QDebug>
#include <QCoreApplication>

#include <spdlog/spdlog.h>

#include "AxTools.h"
#include "PptDefine.h"
#include "Slide.h"

void test_wps_word()
{
	// 创建 QAxObject 实例，连接到 WPS 的 Application 对象
	QAxObject* wpsApp = new QAxObject("kwps.Application"); //! word

	if (wpsApp->isNull()) {
		spdlog::error("无法连接到 WPS Application 对象，请确保 WPS 已安装。");
		return;
	}

	// 设置 WPS 可见
	wpsApp->setProperty("Visible", true);

	tl::printPropertyBag(wpsApp, "wpsApp");
	// 打开一个文档
	QAxObject* documents = wpsApp->querySubObject("Documents");
	QAxObject* document = documents->querySubObject("Open(const QString&)", "D:\\temp\\ppttemp\\test.docx");
	tl::printPropertyBag(document, "document");
	if (!document) {
		qDebug() << "无法打开文档，请检查路径是否正确。";
		return;
	}

	spdlog::info("文档已成功打开。");
	// 关闭文档
	document->dynamicCall("Save()");
	document->dynamicCall("SaveAs(const QString&)", "D:\\temp\\ppttemp\\test2.docx");
	document->dynamicCall("Close()");

	// 退出 WPS
	wpsApp->dynamicCall("Quit()");

	// 释放资源
	delete document;
	delete documents;
	delete wpsApp;

}


void test_get_shape_info(QAxObject* slides)
{
	int slideCount = slides->dynamicCall("Count").toInt();
	for (int i = 1; i <= slideCount; ++i)
	{
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
		qDebug() << "Processing slide" << i << "==========";
		Slide aSlide;
		aSlide.fromSlide(slide);
		aSlide.dump("D:\\temp\\ppttemp\\slide.json");
		//tl::printPropertyBag(slide, "slide");
		QAxObject* shapes = slide->querySubObject("Shapes");
		int shapeCount = shapes->property("Count").toInt();
		for (int j = 1; j <= shapeCount; j++)
		{
			QAxObject* shape = shapes->querySubObject("Item(int)", j); // 获取第 j 个形状
			if (!shape) {
				qDebug() << "Failed to access shape" << j << "on slide" << i;
				continue;
			}
			tl::printShapeInfo(shape);
			if (tl::isArrow(shape))
			{
				Arrow ar;
				ar.fromShape(shape);
			}
			else if (tl::isRectangle(shape))
			{
				Rect rect;
				rect.fromShape(shape);
				spdlog::info("color of rectangle:", rect.color);
			}
			else if (tl::isTextBox(shape))
			{
				TextBox box;
				box.fromShape(shape);
			}
		}
	}
}

void test_save_pic(QAxObject* slide)
{
    QAxObject* shapes = slide->querySubObject("Shapes");

    int shapeCount = shapes->dynamicCall("Count").toInt();
    for (int j = 1; j <= shapeCount; ++j) {
        QAxObject* shape = shapes->querySubObject("Item(int)", j);
        QVariant shapeType = shape->dynamicCall("Type");

        if (shapeType.toInt() == 13) 
        {
            QString pictureName = QString("Slide%1_Shape%2.png").arg(1).arg(j);
            QString picturePath = QCoreApplication::applicationDirPath() + "/" + pictureName;

            QAxObject* pictureRange = shape->querySubObject("Export(const QString&, int, int, int)", picturePath, 2, 0, 0);
            if (!pictureRange) {
                spdlog::info("save picture:{}", picturePath.toStdString());
            }
        }
    }
}

void test_create_slide(QAxObject* slides); //! Slide.cpp
void test_replace(QAxObject* slides); //! Replace.cpp
void test_wps_ppt()
{
	// 创建 QAxObject 实例，连接到 WPS 的 Application 对象
	QAxObject* wpsApp = new QAxObject("kwpp.Application"); //! ppt

	if (wpsApp->isNull()) {
		wpsApp = new QAxObject("PowerPoint.Application"); //! pptx
		if (wpsApp->isNull()) {
			spdlog::error("无法连接到 PowerPoint Application 对象，请确保 PowerPoint/WPS 已安装。");
			return;
		}
	}

	// 设置 WPS 可见
	wpsApp->setProperty("Visible", true);

	QString templatePath = QCoreApplication::applicationDirPath() + "\\data\\template.pptx";

	QAxObject* presentations = wpsApp->querySubObject("Presentations"); //! pptx
	QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\temp\\ppttemp\\test.pptx");
	//QAxObject* presentation = presentations->querySubObject("Open(const QString&)", templatePath);
	//tl::printPropertyBag(presentation, "document");
	if (!presentation) {
		qDebug() << "无法打开文档，请检查路径是否正确。";
		return;
	}

	//tl::replaceTextInPresentation(presentation, "##", "**");

	QAxObject* slides = presentation->querySubObject("Slides");
	CHECK_R(!slides, "Failed to access Slides collection.");
	QAxObject* slide = slides->querySubObject("Item(int)", 1);
	//tl::moveArrow(slide, 10, 5);
	//tl::deleteTextBoxHasBracket(slide);
	//tl::creatArrow(slide, 2, 3);
	//tl::copySlide(slides, 1);

    test_save_pic(slide);


	//QAxObject* newSlide = slides->querySubObject("Add(int,int)", 1, 1);
	//tl::clearSlide(newSlide);
	//test_create_slide(slides);
	//test_replace(slides);
	//test_get_shape_info(slides);



	presentation->dynamicCall("SaveAs(const QString&)", "D:\\temp\\ppttemp\\test2.pptx");
	//presentation->dynamicCall("Close()");
	//// 退出 WPS
	//wpsApp->dynamicCall("Quit()");
}

