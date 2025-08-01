#include "ppt.h"


#include <QDebug>
#include <QAxObject>

#include <spdlog/spdlog.h>

#include "AxTools.h"
#include "Shape.h"
#include "Slide.h"
#include "PptDefine.h"

ppt::ppt()
{

}

ppt::~ppt()
{
}

void ppt::testPPT()
{
	qDebug() << "PPT test action triggered.";

	//! Create a new presentation
	QAxObject pptApp("PowerPoint.Application");
	CHECK_R(pptApp.isNull(), "Failed to create PowerPoint application object.");

	pptApp.setProperty("Visible", true);
	QAxObject* presentations = pptApp.querySubObject("Presentations");
	CHECK_R(!presentations, "Failed to access Presentations collection.");

	QAxObject* presentation = presentations->querySubObject("Add()");
	CHECK_R(!presentation, "Failed to create presentation.");

	// Set slide size to 16:9
	QAxObject* pageSetup = presentation->querySubObject("PageSetup");
	CHECK_R(!pageSetup, "Failed to access PageSetup.");

	pageSetup->setProperty("SlideWidth", 960); // 13.33 inches wide
	pageSetup->setProperty("SlideHeight", 540); // 7.5 inches high

	// Access the slides collection
	QAxObject* slides = presentation->querySubObject("Slides");
	CHECK_R(!slides, "Failed to access Slides collection.");

	// Add a new slide with blank layout
	QAxObject* slide = slides->querySubObject("Add(int, int)", 1, 2); // 1: Slide index, 2: ppLayoutBlank

	auto clsName = slide->className();

	tl::clearSlide(slide);
	slide = slides->querySubObject("Add(int, int)", 2, 2); // 1: Slide index, 2: ppLayoutBlank
	CHECK_R(!slide, "Failed to add a new slide.");

	CHECK_R(!tl::isSlide(slide), "Failed to verify slide object.");

	// Access the shapes collection of the slide
	QAxObject* shapes = slide->querySubObject("Shapes");
	CHECK_R(!shapes, "Failed to access Shapes collection.");

	tl::clearSlide(slide);

	//Rect rect;
	//rect.color = 192;
	//rect.left = 10;
	//rect.top = 5;
	//rect.width = 10;
	//rect.height = 2;
	//rect.createShape(slide);

	//! 输入起点和终点坐标
	QAxObject* arrow = shapes->querySubObject("AddLine(float, float, float, float)", tl::cm(2), tl::cm(2), tl::cm(4), tl::cm(2)); // 插入一条线
	CHECK_R(!arrow, "Failed to insert arrow.");
	// 设置箭头样式
	QAxObject* lineFormat = arrow->querySubObject("Line");
	lineFormat->setProperty("BeginArrowheadStyle", 1);
	lineFormat->setProperty("EndArrowheadStyle", 1);
	lineFormat->setProperty("Weight", 5); // 设置箭头长度
	QAxObject* arrColor = lineFormat->querySubObject("ForeColor");
	arrColor->setProperty("RGB", 180); // 设置箭头颜色为黄色
	//tl::printPropertyBag(arrow, "arrow");
	auto sptype = arrow->dynamicCall("AutoShapeType");
	if (sptype.isValid())
	{
		qDebug() << "Arrow shape type:" << sptype; // 输出箭头形状类型
	}


	QAxObject* arrow2 = shapes->querySubObject("AddShape(int, float, float, float, float)", 33, tl::cm(2), tl::cm(3), tl::cm(1), tl::cm(0.2)); // 插入箭头
	//tl::printPropertyBag(arrow2, "arrow2");
	QAxObject* arrowfill = arrow2->querySubObject("Fill");
	CHECK_R(!arrowfill, "Failed to access Fill object of rectangle.");
	QAxObject* foreColor = arrowfill->querySubObject("ForeColor");
	CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
	foreColor->setProperty("RGB", 192); // Set fill color
	QAxObject* arrowLine = arrow2->querySubObject("Line");
	CHECK_R(!arrowLine, "Failed to access Line object of rectangle.");
	arrowLine->setProperty("Transparency", 1.0); // Hide the line
	// 33-36 分别是右 左 上 下 箭头
	//for (int i = 33; i <= 36; i++)
	//{
	//	shapes->querySubObject("AddShape(int, float, float, float, float)", i, tl::cm(2), tl::cm(3.9), tl::cm(4), tl::cm(3)); // 插入箭头
	//}
	//for (int i = 150; i <= 200; i++)
	//{
	//	shapes->querySubObject("AddShape(int, float, float, float, float)", i, tl::cm(2), tl::cm(3.9), tl::cm(4), tl::cm(3)); // 插入箭头
	//}

	// Add a textbox
	QAxObject* textBox = shapes->querySubObject("AddTextbox(int, double, double, double, double)",
		1, tl::cm(5), tl::cm(5), tl::cm(25), tl::cm(2));
	CHECK_R(!textBox, "Failed to add textbox.");
	tl::printAutoShapeType(textBox);
	//! 添加测试文字
	QAxObject* textFrame = textBox->querySubObject("TextFrame");
	CHECK_R(!textFrame, "Failed to access TextFrame.");
	QAxObject* textRange = textFrame->querySubObject("TextRange");
	CHECK_R(!textRange, "Failed to access TextRange.");
	textRange->setProperty("Text", "This is a test text in the textbox.");


	textRange->setProperty("Text", "红色文字\r\n绿色文字");

	// 设置字体属性
	QAxObject* font = textRange->querySubObject("Font");
	tl::printPropertyBag(font, "font");
	if (font) {
		//font->setProperty("Name", "黑体");
		font->setProperty("Name", "Microsoft YaHei");
		font->setProperty("Size", 30);
		//font->setProperty("Bold", 0);
		font->dynamicCall("SetBold(bool)", true);
		font->dynamicCall("SetName(const QString&)", "黑体");
		auto aN = font->property("Name").toString(); // 获取字体名称
		spdlog::info("Font Name: {}", aN.toStdString());
	}

	//// 设置第一行为红色
	//QAxObject* line1 = textRange->querySubObject("Characters(int,int)", 1, 4); // "红色文字" 4个字符
	//QAxObject* font1 = line1->querySubObject("Font");

	//// 设置第二行为绿色
	//QAxObject* line2 = textRange->querySubObject("Characters(int,int)", 6, 4); // "绿色文字" 4个字符，6是第二行第一个字符的位置
	//QAxObject* font2 = line2->querySubObject("Font");
	//if (font2) {
	//	font2->setProperty("Size", 40);
	//	font2->setProperty("Name", "Microsoft YaHei");
	//	font2->setProperty("Bold", 1);
	//	QAxObject* color = font2->querySubObject("Color");
	//	if (color)
	//		color->setProperty("RGB", 192);
	//	else
	//		qDebug() << "Failed to access Font Color property.";

	//	//qDebug() << font2->generateDocumentation();
	//}

	//tl::printPropertyBag(shapes, "shapes");
	int shapeCount = shapes->property("Count").toInt();
	for (int i = 1; i <= shapeCount; i++)
	{
		QAxObject* shape = shapes->querySubObject("Item(int)", i); // 获取第 i 个形状
		if (shape) {
			QString shapeName = shape->property("Name").toString(); // 获取形状的名称
			int shapeType = shape->property("Type").toInt(); // 获取形状的类型
			qDebug() << "形状" << i << ": 名称 =" << shapeName << ", 类型 =" << shapeType;
			//delete shape; // 释放形状对象
		}
	}

	qDebug() << "All operations completed successfully.";
}

//•	1：msoAutoShape
//•	13：msoPicture
//•	17：msoTextBox
void ppt::openPPTAndSavePictures(const QString& filePath, const QString& outputDir)
{
	QAxObject pptApp("PowerPoint.Application");
	CHECK_R(pptApp.isNull(), "Failed to create PowerPoint application object.");

	pptApp.setProperty("Visible", true);
	QAxObject* presentations = pptApp.querySubObject("Presentations");
	CHECK_R(!presentations, "Failed to access Presentations collection.");

	QAxObject* presentation = presentations->querySubObject("Open(const QString&)", filePath);
	CHECK_R(!presentation, "Failed to open PowerPoint presentation.");

	// Access the slides collection
	QAxObject* slides = presentation->querySubObject("Slides");
	CHECK_R(!slides, "Failed to access Slides collection.");

	int slideCount = slides->dynamicCall("Count").toInt();
	for (int i = 1; i <= slideCount; ++i) {
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));

		QAxObject* shapes = slide->querySubObject("Shapes");
		CHECK_R(!shapes, QString("Failed to access Shapes collection on slide %1").arg(i));

		int shapeCount = shapes->dynamicCall("Count").toInt();
		for (int j = 1; j <= shapeCount; ++j) {
			QAxObject* shape = shapes->querySubObject("Item(int)", j);
			CHECK_R(!shape, QString("Failed to access shape %1 on slide %2").arg(j).arg(i));

			QVariant shapeType = shape->dynamicCall("Type");
			CHECK_R(!shapeType.isValid(), QString("Failed to retrieve shape type for shape %1 on slide %2").arg(j).arg(i));

			if (shapeType.toInt() == 13) { // msoPicture
				QString pictureName = QString("Slide%1_Shape%2.png").arg(i).arg(j);
				QString picturePath = outputDir + "/" + pictureName;

				QAxObject* pictureRange = shape->querySubObject("Export(const QString&, int, int, int)", picturePath, 2, 0, 0);
				if (pictureRange) {
					qDebug() << "Saved picture from slide" << i << "shape" << j << "to" << picturePath;
				}
				else {
					qDebug() << "Failed to save picture from slide" << i << "shape" << j;
				}
			}
			else {
				qDebug() << "Shape" << j << "on slide" << i << "is not a picture.";
			}
		}
	}

	// Close the presentation
	presentation->dynamicCall("Close()");
	pptApp.dynamicCall("Quit()");
	qDebug() << "PowerPoint application closed.";
}

void ppt::insertPictureToSlide(QAxObject* slide, const QString& imagePath, double left, double top, double width, double height)
{
	if (!slide) {
		qDebug() << "Invalid slide object.";
		return;
	}
	QAxObject* shapes = slide->querySubObject("Shapes");
	if (!shapes) {
		qDebug() << "Failed to access Shapes collection.";
		return;
	}
	QAxObject* picture = shapes->querySubObject("AddPicture(const QString&, bool, bool, double, double, double, double)",
		imagePath, false, true, left, top, width, height);
	if (!picture) {
		qDebug() << "Failed to insert picture into slide.";
		return;
	}
}


void ppt::openPPTAndChangeAllTextBoxSize()
{
	QAxObject pptApp("PowerPoint.Application");
	if (pptApp.isNull()) {
		qDebug() << "Failed to create PowerPoint application object.";
		return;
	}
	pptApp.setProperty("Visible", true);
	QAxObject* presentations = pptApp.querySubObject("Presentations");
	if (!presentations) {
		qDebug() << "Failed to access Presentations collection.";
		return;
	}
	//connect(presentations, &QAxBase::exception, this, &ppt::onException);

	//! 路径必须用反斜杠或双斜杠，不能用正斜杠
	//QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\RD\\pptQt\\temp\\0601.pptx");
	QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\RD_PY\\forPPT\\src\\temp\\test03.pptx");
	if (!presentation) {
		qDebug() << "Failed to open PowerPoint presentation.";
		return;
	}
	//QAxObject* slideShowWindow = presentation->querySubObject("SlideShowWindow");
	//QAxObject* view = slideShowWindow->querySubObject("View");

	QAxObject* slides = presentation->querySubObject("Slides");
	if (!slides) {
		qDebug() << "Failed to access Slides collection.";
		return;
	}
	int slideCount = slides->dynamicCall("Count").toInt();
	for (int i = 1; i <= slideCount; ++i) {
		//view->dynamicCall("GotoSlide(int)", i);
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		if (!slide) {
			qDebug() << "Failed to access slide" << i;
			continue;
		}
		QAxObject* shapes = slide->querySubObject("Shapes");
		if (!shapes) {
			qDebug() << "Failed to access Shapes collection on slide" << i;
			continue;
		}
		int shapeCount = shapes->dynamicCall("Count").toInt();
		for (int j = 1; j <= shapeCount; ++j) {
			QAxObject* shape = shapes->querySubObject("Item(int)", j);
			if (!shape) {
				qDebug() << "Failed to access shape" << j << "on slide" << i;
				continue;
			}
			QVariant shapeType = shape->dynamicCall("Type");
			if (!shapeType.isValid()) {
				continue;
			}
			if (shapeType.toInt() == 17) { // msoTextBox
				QVariant left = shape->property("Left");
				QVariant top = shape->property("Top");
				QVariant width = shape->property("Width");
				QVariant height = shape->property("Height");
				qDebug() << "Shape" << j << "on slide" << i << "is a TextBox with properties:"
					<< "Left:" << left.toDouble() / 28.3465 << "Top:" << top.toDouble() / 28.3465
					<< "Width:" << width.toDouble() / 28.3465 << "Height:" << height.toDouble() / 28.3465;
				QAxObject* textFrame = shape->querySubObject("TextFrame");
				qDebug() << "find text box";
				shape->setProperty("AutoSize", true);
				//shape->setProperty("Width", AxTools::cm(10)); // Set width to 10 cm
				//shape->setProperty("Height", AxTools::cm(5)); // Set height to 5 cm
				//if (textFrame) {
				//	textFrame->setProperty("AutoSize", false);
				//	textFrame->setProperty("Width", AxTools::cm(10)); // Set width to 10 cm
				//	textFrame->setProperty("Height", AxTools::cm(5)); // Set height to 5 cm
				//	qDebug() << "Changed size of TextBox on slide" << i << "shape" << j;
				//}
				//else {
				//	qDebug() << "Failed to access TextFrame for shape" << j << "on slide" << i;
				//}
			}
		}
	}
	// Save the modified presentation
	//! 路径必须用反斜杠或双斜杠，不能用正斜杠
	//presentation->dynamicCall("SaveAs(const QString&)", "D:\\RD\\pptQt\\temp\\0601_modified.pptx");
	presentation->dynamicCall("SaveAs(const QString&)", "D:\\RD_PY\\forPPT\\src\\temp\\test03-1.pptx");
	qDebug() << "Presentation saved with modified TextBox sizes.";

	// Close the presentation
	presentation->dynamicCall("Close()");
	// Quit PowerPoint application
	pptApp.dynamicCall("Quit()");
	qDebug() << "PowerPoint application closed.";
}

void ppt::onException(int code, const QString& source, const QString& desc, const QString& help)
{
	qDebug() << "Exception caught:";
	qDebug() << "Code:" << code;
	qDebug() << "Source:" << source;
	qDebug() << "Description:" << desc;
	qDebug() << "Help:" << help;
}

void ppt::testFindAllShapes()
{
	QAxObject pptApp("PowerPoint.Application");
	CHECK_R(pptApp.isNull(), "Failed to create PowerPoint application object.");

	pptApp.setProperty("Visible", true);
	QAxObject* presentations = pptApp.querySubObject("Presentations");
	CHECK_R(!presentations, "Failed to access Presentations collection.");

	//QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\RD\\pptQt\\temp\\presentation.pptx");
	QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\temp\\test.pptx");
	CHECK_R(!presentation, "Failed to open PowerPoint presentation.");

	// Access the slides collection
	QAxObject* slides = presentation->querySubObject("Slides");
	CHECK_R(!slides, "Failed to access Slides collection.");

	int slideCount = slides->dynamicCall("Count").toInt();
	for (int i = 1; i <= slideCount; ++i)
	{
		QAxObject* slide = slides->querySubObject("Item(int)", i);
		CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
		qDebug() << "Processing slide" << i << "==========";
		Slide aSlide;
		aSlide.fromSlide(slide);
		aSlide.dump("D:\\RD\\pptQt\\temp\\slide.json");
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
		}

		////! 箭头不好插入，因为没有箭头形状，只有线条，用图片算了
		//for (int j = 1; j <= shapeCount; j++)
		//{
		//	QAxObject* shape = shapes->querySubObject("Item(int)", j); // 获取第 j 个形状
		//	QString shapeName = shape->property("Name").toString(); // 获取形状的名称
		//	if (shapeName.contains("Arrow"))
		//	{
		//		qDebug() << "Found shape with name containing 'Arrow':" << shapeName;
		//		// 处理箭头形状
		//		QAxObject* lineFormat = shape->querySubObject("Line");
		//		if (lineFormat) {
		//			//auto headStyle = lineFormat->dynamicCall("BeginArrowheadStyle");
		//			tl::printPropertyBag(lineFormat, "line format");
		//			lineFormat->setProperty("BeginArrowheadStyle", 1); // 设置起始箭头样式 不成功
		//			lineFormat->setProperty("EndArrowheadStyle", 3); // 设置结束箭头样式 不成功
		//			lineFormat->querySubObject("EndArrowheadStyle(int)", 3);
		//			lineFormat->setProperty("Weight", 2); // 设置线条粗细
		//			QAxObject* foreColor = lineFormat->querySubObject("ForeColor");
		//			if (foreColor) {
		//				foreColor->setProperty("RGB", 255); // 设置颜色为红色
		//			}
		//		}
		//	}
		//}
	}
}

void ppt::testReplaceText()
{
	QAxObject pptApp("PowerPoint.Application");
	CHECK_R(pptApp.isNull(), "Failed to create PowerPoint application object.");

	pptApp.setProperty("Visible", true);
	QAxObject* presentations = pptApp.querySubObject("Presentations");
	CHECK_R(!presentations, "Failed to access Presentations collection.");

	QAxObject* presentation = presentations->querySubObject("Open(const QString&)", "D:\\RD\\pptQt\\temp\\presentation.pptx");
	CHECK_R(!presentation, "Failed to open PowerPoint presentation.");
	tl::replaceTextInPresentation(presentation, "##日期##", "2025年7月29日");
}

