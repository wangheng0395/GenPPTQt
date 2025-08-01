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
    for (int i = shapeCount; i >= 1; --i) { // Iterate in reverse to avoid index shifting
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
    return isShapeNameContains(obj, "Picture") || isShapeNameContains(obj, "图片");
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

bool tl::isTextBoxContains(QAxObject* shape, const QString& key)
{

    QAxObject* textFrame = shape->querySubObject("TextFrame");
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
    if (!tl::isTextBox(shape))
    {
        return nullptr;
    }
    QAxObject* textFrame = shape->querySubObject("TextFrame");
    if (textFrame)
    {
        QAxObject* textRange = textFrame->querySubObject("TextRange");
        if (textRange)
        {
            return textRange;
        }
    }
    return nullptr;
}

QAxObject* tl::getTextRangeByKey(QAxObject* slide, const QString& key)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i); // 获取第 j 个形状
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
        QAxObject* shape = shapes->querySubObject("Item(int)", i); // 获取第 j 个形状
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
