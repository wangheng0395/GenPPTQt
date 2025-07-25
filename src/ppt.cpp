#include "ppt.h"


#include <QDebug>
#include <QAxObject>


#include "AxTools.h"


#define CHECK_R(condition, errorMessage) \
    if (condition) { \
        qDebug() << errorMessage; \
        return; \
    }

ppt::ppt(QWidget* parent)
	: QMainWindow(parent)
	, ui(new Ui::pptClass())
{
	ui->setupUi(this);
	ui->mainToolBar->addAction(tr("PPT"), this, &ppt::testPPT);
	ui->mainToolBar->addAction(tr("PPT2"), this, &ppt::openPPTAndChangeAllTextBoxSize);
}

ppt::~ppt()
{
	delete ui;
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
	AxTools::clearSlide(slide);
	slide = slides->querySubObject("Add(int, int)", 2, 2); // 1: Slide index, 2: ppLayoutBlank
	CHECK_R(!slide, "Failed to add a new slide.");

	CHECK_R(!AxTools::isSlide(slide), "Failed to verify slide object.");

	// Access the shapes collection of the slide
	QAxObject* shapes = slide->querySubObject("Shapes");
	CHECK_R(!shapes, "Failed to access Shapes collection.");

	AxTools::clearSlide(slide);

	// Add a rectangle
	QAxObject* rectangle = shapes->querySubObject("AddShape(int, double, double, double, double)",
		1, AxTools::cm(5), AxTools::cm(5), AxTools::cm(10), AxTools::cm(2));
	CHECK_R(!rectangle, "Failed to add rectangle.");

	// Add a textbox
	QAxObject* textBox = shapes->querySubObject("AddTextbox(int, double, double, double, double)",
		1, AxTools::cm(5), AxTools::cm(5), AxTools::cm(25), AxTools::cm(2));
	CHECK_R(!textBox, "Failed to add textbox.");

	//! 添加测试文字
	QAxObject* textFrame = textBox->querySubObject("TextFrame");
	CHECK_R(!textFrame, "Failed to access TextFrame.");
	QAxObject* textRange = textFrame->querySubObject("TextRange");
	CHECK_R(!textRange, "Failed to access TextRange.");
	textRange->setProperty("Text", "This is a test text in the textbox.");

	// 设置字体属性
	QAxObject* font = textRange->querySubObject("Font");
	if (font) {
		font->setProperty("Name", "黑体");
		font->setProperty("Size", 20);
		font->setProperty("Bold", true);
		font->setProperty("RGB", 0xFF00FF); // 蓝色
	}

	textRange->setProperty("Text", "红色文字\r\n绿色文字");

	auto trbag = textRange->propertyBag();
	qDebug() << "textRange properties:" << trbag;

	// 设置第一行为红色
	QAxObject* line1 = textRange->querySubObject("Characters(int,int)", 1, 4); // "红色文字" 4个字符
	QAxObject* font1 = line1->querySubObject("Font");
	if (font1) {
		font1->setProperty("RGB", 0x0000FF); // 红色 (0x0000FF 是红色，PowerPoint的RGB顺序为BGR)
	}

	// 设置第二行为绿色
	QAxObject* line2 = textRange->querySubObject("Characters(int,int)", 6, 4); // "绿色文字" 4个字符，6是第二行第一个字符的位置
	QAxObject* font2 = line2->querySubObject("Font");
	if (font2) {
		font2->setProperty("RGB", 33280); // 绿色
		font2->setProperty("Size", 40);

		QAxObject* color = font2->querySubObject("Color");
		if (color)
		{
			qDebug() << "Font color:" << color->property("RGB").toInt(); // 获取字体颜色
			color->setProperty("RGB", 192);
		}
		else {
			qDebug() << "Failed to access Font Color property.";
		}

		//qDebug() << font2->generateDocumentation();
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

