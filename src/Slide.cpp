#include "Slide.h"

#include <QFile>
#include <QAxObject>
#include <QCoreApplication>
#include <QDebug>

#include <spdlog/spdlog.h>

#include "AxTools.h"
#include "Utils.h"
#include "Bible.h"
#include "PptDefine.h"

Slide::Slide()
{
}

Slide::~Slide()
{
}

void Slide::toJson(QJsonObject& j) const
{
    QJsonArray arr;
    for (const auto& sp : _shapes)
    {
        QJsonObject j;
        sp->toJson(j);
        arr.append(j);
    }
    j["shapes"] = arr;
}

void Slide::fromJson(const QJsonObject& j)
{
    QJsonArray arr = j["shapes"].toArray();
    for (const auto& v : arr)
    {
        QJsonObject j = v.toObject();
        if (j["type"].toString() == "TextBox")
        {
            TextBox* s = new TextBox;
            s->fromJson(j);
            _shapes.append(s);
        }
        else if (j["type"].toString() == "Picture")
        {
            Picture* s = new Picture;
            s->fromJson(j);
            _shapes.append(s);
        }
        else if (j["type"].toString() == "Rect")
        {
            Rect* s = new Rect;
            s->fromJson(j);
            _shapes.append(s);
        }
        else if (j["type"].toString() == "Arrow")
        {
            Arrow* s = new Arrow;
            s->fromJson(j);
            _shapes.append(s);
        }
    }
}

void Slide::fromSlide(QAxObject* slide)
{
    if (!tl::isSlide(slide))
    {
        return;
    }
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i); // 获取第 j 个形状
        if (!shape) {
            spdlog::error("failed to access shape!");
            continue;
        }
        if (tl::isTextBox(shape))
        {
            TextBox* box = new TextBox;
            box->fromShape(shape);
            _shapes.append(box);
        }
        else if (tl::isRectangle(shape))
        {
            Rect* rect = new Rect;
            rect->fromShape(shape);
            _shapes.append(rect);
        }
        else if (tl::isPicture(shape))
        {
            Picture* pic = new Picture;
            pic->fromShape(shape);
            _shapes.append(pic);
        }
        else if (tl::isArrow(shape))
        {
            Arrow* arrow = new Arrow;
            arrow->fromShape(shape);
            _shapes.append(arrow);
        }
    }
}

void Slide::dump(const char* path)
{
    QJsonObject j;
    toJson(j);
    QJsonDocument jsonDocument(j);

    // 打开文件以写入
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        spdlog::error("无法打开文件进行写入");
        return;
    }
    file.write(jsonDocument.toJson(QJsonDocument::JsonFormat::Indented));
    file.close();
}

SlideT::SlideT(const QString& title, bool hasBottomPic)
    :_title(title), _hasBottomPic(hasBottomPic)
{
}

SlideT::~SlideT()
{
}

void SlideT::createSlide(QAxObject* slide)
{
    if (_hasBottomPic)
    {
        QString picPath = QCoreApplication::applicationDirPath() + "/data/bottom.png";
        Picture pic(0, 12.29, 33.87, 6.76, picPath);
        pic.createShape(slide);
    }
    if (_title.isEmpty())
    {
        return;
    }

    Rect rect(0.93, 1.52, 2.62, 0.23, 5212367);
    rect.createShape(slide);

    TextBox box(0, 0, 3.84, 1.85, _title, 44, 0, 0);
    box.fontName = "华文新魏";
    box.createShape(slide);
}


void ShiliSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    TextBox box(6.13, 2.92, 21.72, 6.92, "始礼公祷\n\n主席", 44, 1, 0);
    box.align = 2;
    box.createShape(slide);
    tl::setRangeSize(box.getTextRange(), 5, 7, 32);
    tl::setRangeLineSpace(box.getTextRange(), 1.5);
}

void ZhengDaoSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    TextBox box(6.13, 2.92, 21.72, 6.92, "为证道和听道祈求圣灵帮助\n\n主席", 44, 1, 0);
    box.align = 2;
    box.createShape(slide);
    tl::setRangeSize(box.getTextRange(), 13, 15, 32);
    tl::setRangeLineSpace(box.getTextRange(), 1.5);
}

void ZhengDaoSlide2::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    QString para = QString("《%1》\n%2\n%3").arg(_zhuti).arg(_jingWen).arg(_jiangYuan);
    TextBox box(2, 2.52, 29.87, 7.7, para, 44, 1, 0);
    box.align = 2;
    box.createShape(slide);
    QAxObject* textRange = box.getTextRange();
    int size1 = _zhuti.size() + 2;
    int size2 = _jingWen.size();
    int size3 = _jiangYuan.size();
    int start1 = size1 + 1;
    int end1 = start1 + size2;
    int start2 = end1 + 1;
    int end2 = start2 + size3;
    tl::setRangeSize(textRange, start1, end1, 32);
    tl::setRangeSize(textRange, start2, end2, 40);
    tl::setRangeLineSpace(textRange, 1.5);
}

void FengxianSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    TextBox box(6.13, 2.92, 21.72, 6.92, "为奉献蒙主悦纳祷告\n\n奉献感恩 ", 44, 1, 0);
    box.align = 2;
    box.createShape(slide);
    tl::setRangeSize(box.getTextRange(), 11, 15, 32);
    tl::setRangeLineSpace(box.getTextRange(), 1.5);
}

void RenzuiSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    TextBox box(4, 6, 25.87, 2, "各人各家在神面前作认罪悔改的祷告", 40, 1, 0);
    box.align = 2;
    box.createShape(slide);
}

void GongdaoSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    QString para = QString("本周公祷\n\n%1").arg(_gongdaoren);
    TextBox box(6.13, 2.92, 21.72, 6.92, para, 44, 1, 0);
    box.align = 2;
    box.createShape(slide);
    tl::setRangeSize(box.getTextRange(), 7, 15, 40);
    tl::setRangeLineSpace(box.getTextRange(), 1.5);
}

void ZhudaowenSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    QString para = "我们在天上的父，愿人都尊你的名为圣。\n\
愿你的国降临。\n\
愿你的旨意行在地上，如同行在天上。\n\
我们日用的饮食，今日赐给我们。\n\
免我们的债，如同我们免了人的债。\n\
不叫我们遇见试探，救我们脱离凶恶。\n\
因为国度、权柄、荣耀，全是你的，直到永远。\n\
阿们！\n";
    TextBox box(6.9, 0.4, 21, 11.7, para, 28, 1, 0);
    box.createShape(slide);
    tl::setRangeLineSpace(box.getTextRange(), 1.2);
    TextBox box2(0.3, 4.7, 6, 2, "主祷文", 36, 1, 0);
    box2.fontName = "华文新魏";
    box2.createShape(slide);
}

void ZhufuSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    if (!_zhufu.startsWith("牧师："))
    {
        _zhufu.prepend("牧师：");
    }
    int endStart = _zhufu.size() + 1;
    _zhufu.append("\n\n会众：哈利路亚！阿们！");
    int endEnd = endStart + 13;
    TextBox box(1, 2.5, 31.87, 9.8, _zhufu, 32, 1, 0);
    box.createShape(slide);
    tl::setRangeColor(box.getTextRange(), endStart, endEnd, 192);
}


void BibleSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    createBibleTitle(slide);

    QString bibleStr = Bible::GBible().getVersesWithoutNumber(_bibleRec);
    bibleStr.prepend("主席：");
    int endStart = bibleStr.size() + 1;
    bibleStr.append("\n\n").append(tail);//会众：阿们！
    int endEnd = bibleStr.size();
    TextBox bibleBox(1, 2.5, 31.87, 9.8, bibleStr, 32, 1, 0);
    bibleBox.createShape(slide);
    tl::setRangeColor(bibleBox.getTextRange(), endStart, endEnd, 192);
}

void BibleSlide::createBibleTitle(QAxObject* slide)
{
    QString bibleTitle = _bibleRec.getTitle();
    TextBox titleBox(5, 0.7, 17, 1.6, bibleTitle, 24, 0, 0);
    titleBox.createShape(slide);
}


void DujingSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    createBibleTitle(slide);

    QStringList verses = Bible::GBible().getVersesNoNumByRecord(_bibleRec);
    int lineNum = verses.size();
    QStringList lines;
    for (size_t i = 0; i < lineNum; i++)
    {
        QString prefix = i % 2 == 0 ? "主席：" : "会众：";
        if (i == lineNum - 1) { prefix = "齐颂："; }
        QString newLine = prefix + verses[i];
        lines.append(newLine);
    }
    QString para = lines.join("\n");
    TextBox bibleBox(1, 2, 31.87, 10, para, 30, 1, 0);
    bibleBox.isQiYing = true;
    bibleBox.createShape(slide);
}

void XujiangSlide::createSlide(QAxObject* slide)
{
    SlideT::createSlide(slide);
    createBibleTitle(slide);
    QStringList verses = Bible::GBible().getVersesByRecord(_bibleRec);
    QString para = verses.join("\n");
    TextBox bibleBox(1, 2, 31.87, 10, para, 30, 1, 0);
    bibleBox.createShape(slide);

    TextBox(28, 0.2, 5, 2, "会众请坐", 24, 0, 0).createShape(slide);

}

void ShigeSlide::fromSlide(QAxObject* slide)
{
    QAxObject* shapes = slide->querySubObject("Shapes");
    int shapeCount = shapes->property("Count").toInt();
    for (int i = 1; i <= shapeCount; i++)
    {
        QAxObject* shape = shapes->querySubObject("Item(int)", i);
        if (tl::isArrow(shape))
        {
            tl::getArrowLoc(shape, _arrLeft, _arrTop);
            _hasArrow = true;
        }
        else if (tl::isPicture(shape))
        {
            double left, top, width, height;
            tl::getPictureLoc(shape, left, top, width, height);
            if (left < 0.1 || top>12) //! 底部的背景图
                continue;
            _left = left;
            _top = top;
            _width = width;
            _height = height;
            QAxObject* pictureRange = shape->querySubObject("Export(const QString&, int, int, int)", _picPath, 2, 0, 0);
            //if (!pictureRange)
            //    spdlog::error("诗歌图片保存失败：《{}》，请手动复制！", _shigeTitle.toStdString());
        }
    }
}

void ShigeSlide::createSlide(QAxObject* slide)const
{
    tl::deleteTextBoxHasBracket(slide);

    if (ut::isFileExists(_picPath))
    {

        Picture pic(_left, _top, _width, _height, _picPath);
        pic.createShape(slide);
    }
    else
    {
        spdlog::error("歌词图片未找到，请检查《{}》。", _shigeTitle.toStdString());
    }

    if (_hasArrow)
    {
        if (!tl::moveArrow(slide, _arrLeft, _arrTop))
        {
            spdlog::error("诗歌《{}》可能出错了，请检查。", _shigeTitle.toStdString());
        }
    }
}



static QAxObject* create_slide(QAxObject* slides)
{
    QAxObject* slide = slides->querySubObject("Add(int, int)", 1, 2); // 添加新幻灯片
    if (!slide) {
        spdlog::error("failed to create slide!");
        return nullptr;
    }
    //// 设置幻灯片的背景颜色
    //slide->setProperty("BackgroundStyle", 1); // 1: ppBackgroundStyleBlank
    //slide->setProperty("BackgroundColor", 16777215); // 白色背景
    tl::clearSlide(slide);
    return slide;
}
void test_create_slide(QAxObject* slides)
{
    //SlideT aS("标题", true);
    //aS.createSlide(slide);

    //Arrow ar(2, 5, 0.8, 0.3, 192);
    //ar.createShape(slide);

    //TextBox box(4, 6, 20, 8, "测试", 20, 1, 0);
    //box.fontName = "宋体";
    //box.align = 3;
    //box.createShape(slide);
    QAxObject* slide = create_slide(slides);
    BibleRecord rec("彼前1:18-19");
    BibleSlide("宣召", rec, "会众：阿们！").createSlide(slide);
    slide = create_slide(slides);
    BibleSlide("宣赦", rec, "会众：阿们！").createSlide(slide);
    slide = create_slide(slides);
    DujingSlide(rec).createSlide(slide);
    slide = create_slide(slides);
    XujiangSlide(rec).createSlide(slide);
    slide = create_slide(slides);
    ShiliSlide().createSlide(slide);
    slide = create_slide(slides);
    RenzuiSlide().createSlide(slide);
    slide = create_slide(slides);
    ZhengDaoSlide().createSlide(slide);
    slide = create_slide(slides);
    ZhengDaoSlide2("主题", "讲员", "罗马书").createSlide(slide);
    slide = create_slide(slides);
    BibleSlide("奉献", rec, "会众：感谢上帝！").createSlide(slide);
    slide = create_slide(slides);
    FengxianSlide().createSlide(slide);
    slide = create_slide(slides);
    BibleSlide("公祷", rec, "会众：哈利路亚！阿们！").createSlide(slide);
    slide = create_slide(slides);
    GongdaoSlide("XXXX XXX").createSlide(slide);
    slide = create_slide(slides);
    ZhudaowenSlide().createSlide(slide);
    slide = create_slide(slides);
    ZhufuSlide("牧师：愿上帝赐福你们！").createSlide(slide);
    slide->dynamicCall("Copy()");
    slide = create_slide(slides);

    //slide->dynamicCall("Select()");
    slide->dynamicCall("Delete()");


}



