#include "GenPPT.h"

#include <algorithm>
#include <vector>
#include <set>
#include <iostream>
#include <thread>
#include <chrono>

#include <QAxObject>
#include <QDebug>
#include <QCoreApplication>
#include <QMap>
#include <QVector>
#include <QDir>

#include <spdlog/spdlog.h>

#include "AxTools.h"
#include "Utils.h"
#include "Replace.h"
#include "PptDefine.h"
#include "Plan.h"
#include "Slide.h"


static QString getTempPicDir()
{
    QString curDir = QCoreApplication::applicationDirPath();
    QString tempDir = curDir + "/tempPics";
    return tempDir;
}

static bool makeTempPicDir(QString& path)
{
    QString tempDir = getTempPicDir();
    QDir dir(tempDir);
    if (dir.exists())
    {
        ut::removeFolder(tempDir);
    }
    path = tempDir;
    return dir.mkdir(tempDir);
}


static void getShigeSlides(QMap<QString, QVector<ShigeSlide>>& theMap, const QString& path)
{
    if (!QDir().exists(path))
    {
        spdlog::error("诗歌合集路径错误：{}", path.toStdString());
        return;
    }

    QString collectionFileName = QFileInfo(path).fileName();

    // 创建 QAxObject 实例，连接到 WPS 的 Application 对象
    QAxObject* wpsApp = new QAxObject("kwpp.Application"); //! ppt
    if (wpsApp->isNull()) {
        wpsApp = new QAxObject("PowerPoint.Application"); //! pptx
        if (wpsApp->isNull()) {
            spdlog::error("无法连接到 PowerPoint Application 对象，请确保 PowerPoint/WPS 已安装。");
            return;
        }
    }
    wpsApp->setProperty("Visible", false);

    QString picDir;
    if (!makeTempPicDir(picDir))
    {
        spdlog::error("创建临时文件夹失败，请检查！");
        return;
    }

    static QString picPrefixs[10] =
    {
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF0_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF1_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF2_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF3_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF4_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF5_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF6_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF7_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF8_",
        "8A2B231F-63DC-4A19-BD50-9C812E4D0ACF9_",
    };

    QString aPath = path;
    aPath.replace("/", "\\");
    QAxObject* presentations = wpsApp->querySubObject("Presentations");
    QAxObject* presentation = presentations->querySubObject("Open(const QString&)", aPath);
    if (!presentation) {
        spdlog::error("无法打开文档，请检查路径是否正确。");
        return;
    }
    QAxObject* slides = presentation->querySubObject("Slides");
    if (!slides)
    {
        spdlog::error("打开 ppt/wps 失败");
        return;
    }

    int shigeNum = theMap.size();
    int foundNum = 0;

    int picPrefixIdx = 0;
    bool findBeginPage = false;
    QString currShigeTitle = "";
    int nSlide = slides->dynamicCall("Count").toInt();
    for (int i = 1; i <= nSlide; ++i)
    {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
        QString title = tl::getShigeTitle(slide);
        if (title.isEmpty())
        {
            if (findBeginPage == false)
            {
                continue;
            }
            if (!currShigeTitle.isEmpty())
            {
                ShigeSlide ss;
                ss._picPath = QString("%1/%2%3.png").arg(picDir).arg(picPrefixs[picPrefixIdx]).arg(i);
                ss._picPath.replace("/", "\\");
                ss._shigeTitle = currShigeTitle;
                ss.fromSlide(slide);
                //if (ss._arrLeft == 0 || ss._arrTop == 0)
                //{
                //    //spdlog::error("箭头位置可能有问题，请检查《{}》", currShigeTitle.toStdString());
                //}
                if (ss._left == 0 || ss._width == 0 || ss._height == 0)
                {
                    spdlog::error("诗歌图片可能有问题，请检查《{}》", currShigeTitle.toStdString());
                }
                theMap[currShigeTitle].append(ss);
            }
            continue;
        }
        if (theMap.contains(title))
        {
            if (!theMap[title].isEmpty())
            {
                spdlog::error("找到了两个版本的《{}》, 请检查当前版本是否正确！", title.toStdString());
            }
            else
            {
                currShigeTitle = title;
                findBeginPage = true;
                picPrefixIdx++;
                spdlog::info("从 {} 中找到了诗歌：《{}》", collectionFileName.toStdString(), currShigeTitle.toStdString());
                foundNum++;
                if (i + 1 == nSlide)
                {
                    spdlog::error("诗歌《{}》没有歌词", currShigeTitle.toStdString());
                }
                else
                {
                    QAxObject* nslide = slides->querySubObject("Item(int)", i + 1);
                    if (!tl::getShigeTitle(nslide).isEmpty())
                    {
                        spdlog::error("诗歌《{}》没有歌词", currShigeTitle.toStdString());
                    }
                }
            }
        }
        else
        {
            findBeginPage = false;
            currShigeTitle = "";
            if (foundNum == shigeNum)
            {
                break;
            }
        }
    }

    presentation->dynamicCall("Close()");
    wpsApp->dynamicCall("Quit()");
}

void test_get_shige()
{
    QString path = "E:\\RD\\occvtktest2\\build\\pptQt\\src\\Debug\\诗歌合集0803.pptx";
    QMap<QString, QVector<ShigeSlide>> theMap;
    theMap["我拿什么献给你"] = QVector<ShigeSlide>();
    theMap["颂主化工"] = QVector<ShigeSlide>();
    getShigeSlides(theMap, path);

    for (const auto& it : theMap)
    {
        spdlog::info(it.size());
        for (const auto& ss : it)
        {
            spdlog::info("title:{}, picpath:{}, arrow:({},{}), pic:({},{},{},{})", ss._shigeTitle.toStdString(), ss._picPath.toStdString(),
                ss._arrLeft, ss._arrTop, ss._left, ss._top, ss._width, ss._height);
        }
    }
}


QString getPlanFile()
{
    QString res;
    QString currDir = QCoreApplication::applicationDirPath();
    QStringList files = ut::getFilesInDir(currDir);
    QStringList planFiles;
    for (const auto& f : files)
    {
        if (f.contains("崇拜流程") && QFileInfo(f).suffix().toLower() == "docx")
            planFiles.append(f);
    }
    if (planFiles.isEmpty())
    {
        return res;
    }
    if (planFiles.size() == 1)
    {
        res = planFiles[0];
        return res;
    }
    if (planFiles.size() > 1)
    {

        std::cout << "找到多个崇拜流程：\n";
        for (int i = 0; i < planFiles.size(); ++i)
        {
            std::cout << QString("[%1] %2").arg(i + 1).arg(planFiles[i]).toStdString() << "\n";
        }
        std::cout << "请选择一个文件(输入文件前面的编号)：\n";

        int num = 0;
        bool isGetNum = false;
        QString numStr;
        do
        {
            std::string line;
            std::getline(std::cin, line);
            numStr = QString::fromStdString(line).trimmed();
            num = numStr.toInt(&isGetNum);
            if (!isGetNum)
            {
                std::cout << "输入非法，请重新输入：\n";
            }
        } while (!isGetNum);

        if (num < 1 || num > planFiles.size())
        {
            std::cout << "编号超出范围！\n";
            return res;
        }
        res = planFiles[num - 1];
    }
    return res;
}

static QString getShigeCollectionFile()
{
    QString res;
    QString currDir = QCoreApplication::applicationDirPath();
    QStringList files = ut::getFilesInDir(currDir);
    QStringList hejiFiles;
    for (const auto& f : files)
    {
        if (f.contains("诗歌合集") && QFileInfo(f).suffix().toLower() == "pptx")
            hejiFiles.append(f);
    }
    if (hejiFiles.isEmpty())
    {
        return res;
    }
    return hejiFiles[0];
}


void GenPPT()
{
    QString currDir = QCoreApplication::applicationDirPath();
    QString templatePath = currDir + "/data/template.pptx";
    templatePath.replace("/", "\\");
    //! 查找模板
    if (!ut::isFileExists(templatePath))
    {
        spdlog::error("无法找到PPT模板：{}", templatePath.toStdString());
        return;
    }
    //! 查找流程文件
    QString planPath = getPlanFile();
    if (planPath.isEmpty())
    {
        spdlog::error("无法找到流程文件！");
        return;
    }
    if (!ut::isFileExists(planPath))
    {
        spdlog::error("流程文件不存在：{}", planPath.toStdString());
        return;
    }
    //! 设定结果文件路径
    QString resPath = currDir + "/主日.pptx";
    int suffIdx = 1;
    while (ut::isFileExists(resPath))
    {
        resPath = QString("%1/主日%2.pptx").arg(currDir).arg(suffIdx);
        suffIdx++;
        if (suffIdx > 100)break;
    }
    resPath.replace("/", "\\");

    //! 解析流程
    Plan plan(planPath);
    if (!plan.isParseSuccess)
    {
        spdlog::error("流程解析错误！");
        return;
    }

    //! 从诗歌合集中查找诗歌
    spdlog::info("从诗歌合集中查找诗歌......");
    QString hejiFile = getShigeCollectionFile();
    QMap<QString, QVector<ShigeSlide>> shigeMap;
    for (const QString& shige : plan.ChangShi)
    {
        shigeMap[shige] = QVector<ShigeSlide>();
    }
    if (ut::isFileExists(hejiFile))
    {
        getShigeSlides(shigeMap, hejiFile);
    }
    else
    {
        spdlog::error("未找到诗歌合集文件，如果需要自动复制诗歌，请把诗歌合集文件放到当前程序目录下");
    }

    // 创建 QAxObject 实例，连接到 WPS 的 Application 对象
    QAxObject* wpsApp = new QAxObject("kwpp.Application");
    if (wpsApp->isNull()) {
        wpsApp = new QAxObject("PowerPoint.Application");
        if (wpsApp->isNull()) {
            spdlog::error("无法连接到 PowerPoint Application 对象，请确保 PowerPoint/WPS 已安装。");
            return;
        }
    }
    wpsApp->setProperty("Visible", false);

    QAxObject* presentations = wpsApp->querySubObject("Presentations");
    QAxObject* presentation = presentations->querySubObject("Open(const QString&)", templatePath);
    if (!presentation) {
        spdlog::error("无法打开文档，请检查路径是否正确。");
        return;
    }

    QAxObject* slides = presentation->querySubObject("Slides");
    if (!slides)
    {
        spdlog::error("打开 ppt/wps 失败");
        return;
    }

    //![1] 移除多余的slide
    int nSlide = slides->dynamicCall("Count").toInt();
    std::set<int> idset;
    //! 圣餐
    int shengcanStart{ 0 }, shengcanEnd{ 0 };
    for (int i = 1; i <= nSlide; ++i) {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
        if (tl::isSlideContainsKey(slide, "#圣餐日期#"))
            shengcanStart = i;
        if (tl::isSlideContainsKey(slide, "#圣餐结束#"))
            shengcanEnd = i;
    }
    bool hasShengcan = plan.has_shengcan;
    if (hasShengcan)
    {
        if (shengcanEnd != 0)
            idset.insert(shengcanEnd);
    }
    else
    {
        if (shengcanStart != 0 && shengcanEnd != 0)
        {
            for (int i = shengcanStart; i <= shengcanEnd; i++)
                idset.insert(i);
        }
    }
    //! 认信
    QString renxinKey = "#renxin_key";
    if (plan.RenXin == "十诫") renxinKey = "#renxin_shijie";
    if (plan.RenXin == "海德堡要理问答") renxinKey = "#renxin_haidebao";
    if (plan.RenXin == "尼西亚信经") renxinKey = "#renxin_nixiya";
    if (plan.RenXin == "使徒信经") renxinKey = "#renxin_shituxinjing";
    for (int i = 1; i <= nSlide; ++i)
    {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
        if (tl::isSlideContainsKey(slide, "#renxin") && !tl::isSlideContainsKey(slide, renxinKey))
        {
            idset.insert(i);
        }
    }
    //!排序
    std::vector<int>idxsToDelete;
    idxsToDelete.insert(idxsToDelete.end(), idset.begin(), idset.end());
    std::sort(idxsToDelete.begin(), idxsToDelete.end(), [](int a, int b) {return a > b; });
    //! 删除
    for (int i : idxsToDelete)
    {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
        slide->dynamicCall("Delete()");
    }
    //! 删除后重新获取nSlide！！
    nSlide = slides->dynamicCall("Count").toInt();

    //! [2] 执行替换
    spdlog::info("开始生成PPT......");

    for (int i = 0; i < 10; i++)
    {
        plan.ChangShi.append(""); //! 防止空指针异常
    }

    int fengxianShige = plan.has_shengcan ? 5 : 4;
    QMap<QString, ReShape*> key_fun_map = {
        {"#宣召章节#", new ReBibleTitle("#宣召章节#",plan.XuanZhao)},
        {"#宣召经文#", new ReBible("#宣召经文#",plan.XuanZhao,"会众：阿们！")},
        {"#宣赦章节#", new ReBibleTitle("#宣赦章节#",plan.XuanShe)},
        {"#宣赦经文#", new ReBible("#宣赦经文#",plan.XuanShe,"会众：阿们！")},
        {"#读经章节#", new ReBibleTitle("#读经章节#",plan.DuJing)},
        {"#读经经文#", new ReDujing("#读经经文#",plan.DuJing)},
        {"#宣讲章节#", new ReBibleTitle("#宣讲章节#",plan.XuanJiang)},
        {"#宣讲经文#", new ReXuanjiang("#宣讲经文#",plan.XuanJiang)},
        {"#主题#", new ReShape("#主题#",plan.ZhuTi)},
        {"#证道章节#", new ReShape("#证道章节#",plan.XuanJiang.getTitle())},
        {"#讲员#", new ReShape("#讲员#",plan.JiangYuan)},
        {"#圣餐经文章节#", new ReBibleTitle("#圣餐经文章节#",plan.ShengCanDuJing1)},
        {"#圣餐经文#", new ReBible("#圣餐经文#",plan.ShengCanDuJing1,"")},
        /*{"#圣餐经文章节2#", new ReBibleTitle("#圣餐经文章节2#",plan.ShengCanDuJing2)},
        {"#圣餐经文2#", new ReBible("#圣餐经文2#",plan.ShengCanDuJing2,"")},*/
        {"#奉献章节#", new ReBibleTitle("#奉献章节#",plan.FengXian)},
        {"#奉献经文#", new ReBible("#奉献经文#",plan.FengXian,"会众：感谢上帝！")},
        {"#公祷章节#", new ReBibleTitle("#公祷章节#",plan.GongDao)},
        {"#公祷经文#", new ReBible("#公祷经文#",plan.GongDao,"会众：哈利路亚！阿们！")},
        {"#公祷人员#", new ReShape("#公祷人员#",plan.GongDaoRen)},
        {"#祝福#", new ReZhufu("#祝福#",plan.zhufu_str,"会众：哈利路亚！阿们！")},
        {"#唱诗1#", new ReShape("#唱诗1#",QString("《%1》").arg(plan.ChangShi[0]))},
        {"#唱诗2#", new ReShape("#唱诗2#",QString("《%1》").arg(plan.ChangShi[1]))},
        {"#唱诗3#", new ReShape("#唱诗3#",QString("《%1》").arg(plan.ChangShi[2]))},
        {"#唱诗4#", new ReShape("#唱诗4#",QString("《%1》").arg(plan.ChangShi[3]))},
        {"#圣餐唱诗#", new ReShape("#圣餐唱诗#",QString("《%1》").arg(plan.ChangShi[4]))},
        {"#唱诗5#", new ReShape("#唱诗5#",QString("《%1》").arg(plan.ChangShi[fengxianShige]))}, //! 奉献
        {"#日期#", new ReShape("#日期#",plan.date)},
        {"#圣餐日期#", new ReShape("#圣餐日期#",plan.date)},
    };

    for (int i = 1; i <= nSlide; ++i) {
        QAxObject* slide = slides->querySubObject("Item(int)", i);
        CHECK_R(!slide, QString("Failed to access slide %1").arg(i));

        QAxObject* shapes = slide->querySubObject("Shapes");
        CHECK_R(!shapes, QString("Failed to access Shapes collection on slide %1").arg(i));

        int shapeCount = shapes->dynamicCall("Count").toInt();
        for (int j = 1; j <= shapeCount; ++j) {
            QAxObject* shape = shapes->querySubObject("Item(int)", j);
            CHECK_R(!shape, QString("Failed to access shape %1 on slide %2").arg(j).arg(i));

            if (!tl::isTextBox(shape))
                continue;

            QStringList keys = tl::getKeyTexts(shape);
            if (keys.isEmpty()) continue;
            for (const QString& key : keys)
            {
                if (key_fun_map.contains(key))
                {
                    key_fun_map[key]->replace(tl::getTextRange(shape));
                }
            }
        }
    }

    //! 诗歌的处理
    spdlog::info("开始复制诗歌......");
    QList<QString> shigeKeys = shigeMap.keys();
    for (const QString& shige : shigeKeys)
    {
        nSlide = slides->dynamicCall("Count").toInt();
        if (shigeMap[shige].isEmpty())
        {
            spdlog::error("未在诗歌合集中找到《{}》，请手动制作", shige.toStdString());
            continue;
        }
        spdlog::info("复制诗歌《{}》", shige.toStdString());
        const auto& shigeSlides = shigeMap[shige];
        for (int i = 1; i <= nSlide; ++i)
        {
            QAxObject* slide = slides->querySubObject("Item(int)", i);
            CHECK_R(!slide, QString("Failed to access slide %1").arg(i));
            QString title = tl::getShigeTitle(slide);
            if (title != shige)
            {
                continue;
            }
            int sNum = shigeSlides.size();
            for (size_t j = 0; j < sNum; j++)
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(100));
                tl::copySlide(slides, i, i + j + 1);
                QAxObject* newSlide = slides->querySubObject("Item(int)", i + j + 1);
                shigeSlides[j].createSlide(newSlide);
            }
            break;
        }
    }
    spdlog::info("诗歌复制完成。");

    ut::removeFolder(getTempPicDir());

    presentation->dynamicCall("SaveAs(const QString&)", resPath);
    presentation->dynamicCall("Close()");
    wpsApp->dynamicCall("Quit()");
    spdlog::info("PPT已生成：{}", resPath.toStdString());
}
