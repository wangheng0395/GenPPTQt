#include "AxTools.h"

#include <QAxObject>
#include <QVariant>
#include <QDebug>


#include <spdlog/spdlog.h>

#include "PptDefine.h"
#include "Utils.h"






bool tl::isSlide(QAxObject* obj)
{
    if (!obj) return false;
    QVariant slideId = obj->property("SlideID");
    int type = obj->property("Type").toInt();
    return slideId.isValid() && slideId.toInt() > 0;
}

//void AxTools::clearSlide(QAxObject* obj)
//{
//	if (!isSlide(obj))
//	{
//		return;
//	}
//	// remove all shapes from the slide
//	if (!obj) return;
//	QAxObject* shapes = obj->querySubObject("Shapes");
//	if (shapes) {
//		QAxObject* items = shapes->querySubObject("Item(int)", 1);
//		while (items) {
//			shapes->querySubObject("Item(int)", 1)->dynamicCall("Delete()");
//			items = shapes->querySubObject("Item(int)", 1);
//		}
//	}
//}


void tl::clearSlide(QAxObject* slide)
{
    if (!isSlide(slide)) return;
    QAxObject* shapes = slide->querySubObject("Shapes");
    if (!shapes) {
        qDebug() << "Failed to access Shapes collection.";
        return;
    }
    int shapeCount = shapes->property("Count").toInt();
    for (int i = shapeCount; i >= 1; --i) {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (!shape) {
            qDebug() << "Failed to access shape at index" << i;
            continue;
        }
        shape->dynamicCall("Delete()");
    }

}
double tl::cm(double in)
{
    return in * 28.3465;// 1 cm = 28.3465 points in PowerPoint
}

double tl::toCm(double in)
{
    return in / 28.3465; // Convert points to cm
}

void tl::toCm2(double& in)
{
    in /= 28.3465;
}

double tl::inch(double in)
{
    return in * 72.0; // 1 inch = 72 points in PowerPoint
}

double tl::toInch(double in)
{
    return in / 72.0; // Convert points to inches
}

void tl::toInch2(double& in)
{
    in /= 72.0;
}

int tl::getShapeType(QAxObject* obj)
{
    int shapeType = -1;
    QVariant typeVariant = obj->dynamicCall("Type"); // 使用 dynamicCall 获取 Type 属性
    if (typeVariant.isValid())
    {
        shapeType = typeVariant.toInt(); // 将结果转换为整数
    }
    return shapeType;
}

bool tl::hasProperty(QAxObject* obj, const char* name)
{
    if (!obj)
        return false;
    auto namePro = obj->property(name);
    if (!namePro.isValid())
        return false;
    return true;
}

bool tl::isShapeNameContains(QAxObject* obj, const char* name)
{
    if (!hasProperty(obj, "Name"))
        return false;
    QString shapeName = obj->property("Name").toString(); // 获取形状的名称
    if (shapeName.contains(name))
        return true;
    return false;
}

bool tl::isArrow(QAxObject* obj)
{
    return isShapeNameContains(obj, "Straight Arrow Connector") || isShapeNameContains(obj, "箭头");
}

void tl::getArrowLoc(QAxObject* obj, double& left, double& top)
{
    left = obj->property("Left").toDouble();
    top = obj->property("Top").toDouble();
    tl::toCm2(left);
    tl::toCm2(top);
}

bool tl::isRectangle(QAxObject* obj)
{
    return isShapeNameContains(obj, "Rectangle") || isShapeNameContains(obj, "矩形");
}

bool tl::isTextBox(QAxObject* obj)
{
    return isShapeNameContains(obj, "TextBox") || isShapeNameContains(obj, "文本框")
        || getShapeType(obj) == 17 || getShapeType(obj) == 1;

    //QAxObject* textFrame = obj->querySubObject("TextFrame");
    //if (!textFrame) return false;
    //QAxObject* textRange = textFrame->querySubObject("TextRange");
    //if (!textRange) return false;
    //return true;
}

bool tl::isPicture(QAxObject* obj)
{
    return isShapeNameContains(obj, "Picture") || isShapeNameContains(obj, "图片") || getShapeType(obj) == 13;
}

void tl::getPictureLoc(QAxObject* obj, double& left, double& top, double& width, double& height)
{
    left = obj->property("Left").toDouble();
    top = obj->property("Top").toDouble();
    width = obj->property("Width").toDouble();
    height = obj->property("Height").toDouble();
    tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
}

void tl::printPropertyBag(QAxObject* obj, const QString& prefix)
{
    if (!obj)
    {
        return;
    }
    qDebug() << prefix << "Property Bag:";
    auto properties = obj->propertyBag();
    for (auto it = properties.constBegin(); it != properties.constEnd(); ++it)
    {
        qDebug() << prefix << it.key() << ":" << it.value();
    }
}

void tl::printAutoShapeType(QAxObject* obj)
{
    if (!obj)
    {
        spdlog::error("Invalid QAxObject provided for printAutoShapeType.");
        return;
    }
    auto sptype = obj->dynamicCall("AutoShapeType");
    if (sptype.isValid())
    {
        qDebug() << "auto shape type:" << sptype; // 输出箭头形状类型
    }
}

bool tl::getFontPro(QAxObject* font, QString& name, double& size, int& bold, int& color)
{
    if (!font)
        return false;
    name = font->property("Name").toString();
    size = font->property("Size").toDouble();
    bold = font->property("Bold").toInt();
    QAxObject* colorPro = font->querySubObject("Color");
    color = colorPro->property("RGB").toInt();
    //colorPro->setProperty("RGB", 5212367);
    return true;
}


void tl::setRangeSize(QAxObject* textRange, int start, int end, int size)
{
    CHECK_R(!textRange, "get text range failed");
    QAxObject* subRange = textRange->querySubObject("Characters(int,int)", start, end);
    QAxObject* font = subRange->querySubObject("Font");
    if (font) { font->setProperty("Size", size); }
}

void tl::setRangeColor(QAxObject* textRange, int start, int end, int color)
{
    CHECK_R(!textRange, "get text range failed");
    QAxObject* subRange = textRange->querySubObject("Characters(int,int)", start, end);
    CHECK_R(!subRange, "get sub text range failed");
    QAxObject* font = subRange->querySubObject("Font");
    QAxObject* colorPro = font->querySubObject("Color");
    if (colorPro) { colorPro->setProperty("RGB", color); }
}

void tl::setRangeLineSpace(QAxObject* textRange, double space)
{
    CHECK_R(!textRange, "text range is null");
    QAxObject* paraFormat = textRange->querySubObject("ParagraphFormat");
    CHECK_R(!paraFormat, "get paragraph format failed");
    paraFormat->setProperty("SpaceWithin", space);
}


void tl::creatLine(QAxObject* slide, double left, double top, double right, double top2, double weight, int color)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    CHECK_R(!shapes, "Failed to access Shapes collection.");

    //! 输入起点和终点坐标
    QAxObject* line = shapes->querySubObject("AddLine(float, float, float, float)", tl::cm(left), tl::cm(top), tl::cm(right), tl::cm(top2)); // 插入一条线
    CHECK_R(!line, "Failed to insert line.");
    QAxObject* lineFormat = line->querySubObject("Line");
    //lineFormat->setProperty("BeginArrowheadStyle", 1); //! 没用
    //lineFormat->setProperty("EndArrowheadStyle", 1);   //! 没用
    lineFormat->setProperty("Weight", weight);
    QAxObject* arrColor = lineFormat->querySubObject("ForeColor");
    arrColor->setProperty("RGB", color);
}

void tl::creatArrow(QAxObject* slide, double left, double top, double right, double top2)
{
    creatLine(slide, left, top, right, top2, 2.25, 5212367);
    creatLine(slide, right - 0.41, top2 - 0.15, right - 0.01, top2 + 0.02, 2.25, 5212367);
    creatLine(slide, right - 0.41, top2 + 0.15, right - 0.01, top2 - 0.02, 2.25, 5212367);
}

QAxObject* tl::getArrow(QAxObject* slide)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    if (!shapes)
    {
        spdlog::error("getArrow: can't get shapes");
        return nullptr;
    }
    int nShape = shapes->property("Count").toInt();
    for (int i = 1; i <= nShape; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (isArrow(shape))
            return shape;
    }
    return nullptr;
}

bool tl::moveArrow(QAxObject* slide, double left, double top)
{
    QAxObject* arrow = getArrow(slide);
    if (!arrow)
    {
        spdlog::error("moveArrow: can't get arrow.");
        return false;
    }
    arrow->setProperty("Left", tl::cm(left));
    arrow->setProperty("Top", tl::cm(top));
    return true;
}

void tl::creatArrow(QAxObject* slide, double left, double top)
{
    creatArrow(slide, left, top, left + 1.35, top);
}

void tl::copySlide(QAxObject* slides, int page)
{
    CHECK_R(!slides, "Failed to access Slides collection.");
    QAxObject* slide = slides->querySubObject("Item(int)", page);
    CHECK_R(!slide, "failed to access slide.");

    slide->dynamicCall("Copy()");
    //slides->dynamicCall("Paste()"); //! 这个会粘贴到最后
    slides->dynamicCall("Paste(int)", page + 1);
}

void tl::copySlide(QAxObject* slides, int page, int objPage)
{
    CHECK_R(!slides, "Failed to access Slides collection.");
    QAxObject* slide = slides->querySubObject("Item(int)", page);
    CHECK_R(!slide, "failed to access slide.");

    slide->dynamicCall("Copy()");
    //slides->dynamicCall("Paste()"); //! 这个会粘贴到最后
    slides->dynamicCall("Paste(int)", objPage);
}

void tl::deleteTextBoxHasBracket(QAxObject* slide)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    if (!shapes)
    {
        spdlog::error("getArrow: can't get shapes");
        return;
    }
    int nShape = shapes->property("Count").toInt();
    for (int i = 1; i <= nShape; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (isTextBox(shape))
        {
            QString content = getTextBoxContent(shape);
            if (content.contains("《"))
            {
                deleteShape(shape);
                break;
            }
        }
    }
}

static void printTextBox(QAxObject* obj)
{
    if (!tl::isTextBox(obj))
    {
        spdlog::error("is not text box");
        return;
    }
    double left = obj->property("Left").toDouble();
    double top = obj->property("Top").toDouble();
    double width = obj->property("Width").toDouble();
    double height = obj->property("Height").toDouble();
    tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
    QAxObject* textFrame = obj->querySubObject("TextFrame");
    CHECK_R(!textFrame, "Failed to access TextFrame.");
    QAxObject* textRange = textFrame->querySubObject("TextRange");
    QAxObject* font = textRange->querySubObject("Font");
    CHECK_R(!font, "font is null");
    QString name;
    double size;
    int bold;
    int color;
    tl::getFontPro(font, name, size, bold, color);
    QString text = textRange->property("Text").toString();
    QStringList lines = text.split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);
    spdlog::info("textbox: left:{}, top:{}, wid:{}, height:{}", left, top, width, height);
    spdlog::info("font: name:{}; size:{}; bold:{}; color:{}", name.toStdString().c_str(), size, bold, color);
    for (const auto& line : lines)
    {
        spdlog::info("text line: {}", line.toStdString().c_str());
    }
}

static void printRectangle(QAxObject* obj)
{
    if (!tl::isRectangle(obj))
    {
        spdlog::error("is not rectangle");
        return;
    }
    double left = obj->property("Left").toDouble();
    double top = obj->property("Top").toDouble();
    double width = obj->property("Width").toDouble();
    double height = obj->property("Height").toDouble();
    tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
    QAxObject* fill = obj->querySubObject("Fill");
    CHECK_R(!fill, "Failed to access Fill.");
    QAxObject* foreColor = fill->querySubObject("ForeColor");
    CHECK_R(!foreColor, "Failed to access ForeColor object of rectangle.");
    int colorIdx = foreColor->property("RGB").toInt();
    spdlog::info("rectangle: left:{}, top:{}, wid:{}, height:{}, color:{}", left, top, width, height, colorIdx);
}

static void printPicture(QAxObject* obj)
{
    if (!tl::isPicture(obj))
    {
        spdlog::error("is not picture");
        return;
    }
    double left = obj->property("Left").toDouble();
    double top = obj->property("Top").toDouble();
    double width = obj->property("Width").toDouble();
    double height = obj->property("Height").toDouble();
    tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
    spdlog::info("picture: left:{}, top:{}, wid:{}, height:{}", left, top, width, height);
}

static void printArrow(QAxObject* obj)
{
    if (!tl::isArrow(obj))
    {
        spdlog::error("is not arrow");
        return;
    }

    double left = obj->property("Left").toDouble();
    double top = obj->property("Top").toDouble();
    double width = obj->property("Width").toDouble();
    double height = obj->property("Height").toDouble();
    tl::toCm2(left); tl::toCm2(top); tl::toCm2(width); tl::toCm2(height);
    QAxObject* lineFormat = obj->querySubObject("Line");
    CHECK_R(!lineFormat, "get line format failed!");
    QAxObject* foreColor = lineFormat->querySubObject("ForeColor");
    CHECK_R(!foreColor, "get fore Color failed!");
    int colorIdx = foreColor->property("RGB").toInt();

    spdlog::info("arrow: left:{}, top:{}, wid:{}, height:{}, color:{}", left, top, width, height, colorIdx);
}


void tl::printShapeInfo(QAxObject* obj)
{
    QString shapeName = obj->property("Name").toString(); // 获取形状的名称
    int shapeType = -1;
    QVariant typeVariant = obj->dynamicCall("Type"); // 使用 dynamicCall 获取 Type 属性
    if (typeVariant.isValid())
    {
        shapeType = typeVariant.toInt(); // 将结果转换为整数
    }
    spdlog::info("形状名称：{}; 类型：{}", shapeName.toStdString(), shapeType);
    if (isTextBox(obj))
    {
        QString text = getTextBoxContent(obj);
        spdlog::info("文本内容：{}", text.toStdString());

        //printTextBox(obj);
    }
    return;

    if (isRectangle(obj))
    {
        printRectangle(obj);
    }
    else if (isPicture(obj))
    {
        printPicture(obj);
    }
    else if (isArrow(obj))
    {
        printArrow(obj);
    }

}

QString tl::getDocxContent(const QString& path)
{
    QString text;

    QAxObject* wordApplication = new QAxObject("Word.Application");
    if (wordApplication->isNull()) {
        wordApplication = new QAxObject("kwps.Application");
        if (wordApplication->isNull())
        {
            spdlog::error("无法启动 Word 应用程序!");
            return text;
        }
    }

    wordApplication->setProperty("Visible", false);

    QAxObject* documents = wordApplication->querySubObject("Documents");
    if (!documents) {
        spdlog::error("无法获取文档集合");
        return text;
    }

    QAxObject* document = documents->querySubObject("Open(const QString&)", path);
    if (!document) {
        spdlog::error("无法打开文档:{}", path.toStdString());
        return text;
    }

    // 获取文档内容
    QAxObject* content = document->querySubObject("Content");
    if (!content) {
        spdlog::error("无法获取文档内容");
        return text;
    }
    text = content->property("Text").toString();
    // 关闭文档
    document->dynamicCall("Close()");
    // 退出 Word 应用程序
    wordApplication->dynamicCall("Quit()");

    // 释放内存
    delete document;
    delete documents;
    delete wordApplication;
    return text;
}

void tl::replaceTextInPresentation(QAxObject* prs, const QString& old, const QString& newStr)
{
    QAxObject* slides = prs->querySubObject("Slides");
    CHECK_R(!slides, "Failed to access Slides collection.");

    int slideCount = slides->dynamicCall("Count").toInt();
    for (int i = 1; i <= slideCount; ++i)
    {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));

        QAxObject* shapes = slide->querySubObject("Shapes");
        int shapeCount = shapes->property("Count").toInt();
        for (int j = 1; j <= shapeCount; j++)
        {
            QAxObject* shape = shapes->querySubObject("Item(int)", j); // 获取第 j 个形状
            if (!tl::isTextBox(shape))
            {
                continue;
            }
            QAxObject* textFrame = shape->querySubObject("TextFrame");
            CHECK_R(!textFrame, "Failed to access TextFrame.");
            QAxObject* textRange = textFrame->querySubObject("TextRange");
            CHECK_R(!textRange, "Failed to access TextRange.");
            QString originText = textRange->property("Text").toString();
            originText.replace(old, newStr);
            textRange->setProperty("Text", originText);
        }
    }
}



void tl::deleteShape(QAxObject* shape)
{
    if (shape)
    {
        shape->dynamicCall("Delete()");
    }
}

QString tl::getTextBoxContent(QAxObject* shape)
{
    QString res;
    if (!tl::isTextBox(shape)) return res;
    auto textRange = getTextRange(shape);
    if (!textRange) return res;
    res = textRange->property("Text").toString();
    return res;
}

QString tl::getTextBoxContentByKey(QAxObject* shape, const QString& key)
{
    QString res;
    if (!tl::isTextBox(shape)) return res;
    auto textRange = getTextRange(shape);
    if (!textRange) return res;
    QString originText = textRange->property("Text").toString();
    if (originText.contains(key))
    {
        res = originText;
    }
    return res;
}

QString tl::getKeyText(QAxObject* shape)
{
    QString res;
    if (!tl::isTextBox(shape)) return res;
    auto textRange = getTextRange(shape);
    if (!textRange) return res;
    QString originText = textRange->property("Text").toString();
    res = ut::getStrBetweenPounds(originText);
    return res;
}

QStringList tl::getKeyTexts(QAxObject* shape)
{
    QStringList res;
    if (!tl::isTextBox(shape)) return res;
    auto textRange = getTextRange(shape);
    if (!textRange) return res;
    QString originText = textRange->property("Text").toString();
    QStringList lines = originText.split(QRegExp("[\\r\\n]"), QString::SkipEmptyParts);
    for (const auto& line : lines)
    {
        QString key = ut::getStrBetweenPounds(line);
        if (!key.isEmpty())
        {
            res.append(key);
        }
    }
    return res;
}

QString tl::getShigeTitle(QAxObject* slide)
{
    QString res;
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (!tl::isTextBox(shape))
            continue;
        if (isTextBoxContains(shape, "《"))
        {
            QString str = getTextBoxContent(shape);
            res = ut::getContentBetweenAngleBracketsCN(str);
        }
    }
    return res;
}

bool tl::isTextBoxContains(QAxObject* shape, const QString& key)
{
    QAxObject* textFrame = shape->querySubObject("TextFrame");
    if (!textFrame)
        return false;
    QAxObject* textRange = getTextRange(shape);
    if (!textRange)
        return false;
    QString originText = textRange->property("Text").toString();
    if (originText.contains(key))
        return true;
    return false;
}

QAxObject* tl::getTextRange(QAxObject* shape)
{
    QAxObject* textFrame = shape->querySubObject("TextFrame");
    if (!textFrame || textFrame->isNull())
    {
        return nullptr;
    }
    MsgObject msgHandler;
    QObject::connect(textFrame, SIGNAL(exception(int, QString, QString, QString)), &msgHandler, SLOT(handleException(int, QString, QString, QString)));
    QAxObject* textRange = textFrame->querySubObject("TextRange");
    if (msgHandler.hasError)
        return nullptr;
    if (textRange)
    {
        return textRange;
    }
    return nullptr;
}

QAxObject* tl::getTextRangeByKey(QAxObject* slide, const QString& key)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (!tl::isTextBox(shape))
            continue;
        if (isTextBoxContains(shape, key))
            return getTextRange(shape);
    }
    return nullptr;
}

bool tl::isSlideContainsKey(QAxObject* slide, const QString& key)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (!tl::isTextBox(shape))
            continue;
        if (isTextBoxContains(shape, key))
            return true;
    }
    return false;
}

void tl::replaceTextRangeContent(QAxObject* textRange, const QString& key, const QString& val)
{
    CHECK_R(!textRange, "replaceTextRangeContent: Failed to access TextRange.");
    QString originText = textRange->property("Text").toString();
    originText.replace(key, val);
    textRange->setProperty("Text", originText);
}

void tl::MsgObject::handleException(int code, const QString& source, const QString& desc, const QString& help)
{
    //spdlog::info("code:{}; source:{}; desc:{}; help:{}", code, source.toStdString(), desc.toStdString(), help.toStdString());
    hasError = true;
}
