#include "THelper.h"
#include "DrLog.h"
#include <QWindow>
#include <qdir.h>
#include <qdiriterator.h>
#include <qfont.h>
#include <QRandomGenerator>
#include <QCryptographicHash>
#include <qregularexpression.h>
#include <QAction>
#include "CbwXml.h"
#include "TTypeConvert.h"

#pragma region THelper {
QGuiApplication * THelper::Application = nullptr;
unsigned int THelper::AppStatus = 0;
unsigned int THelper::EscapeMode = TOption::ESCAPE_LessThan | TOption::ESCAPE_GreaterThan | TOption::ESCAPE_Quot |
                                   TOption::ESCAPE_NewLine | TOption::ESCAPE_Tab;

#pragma region THelper::常用功能函数 {
/** @brief 程序初始化工作
 * @param app - main程序中创建的App对象
 */
void THelper::InitApp(QGuiApplication *app)
{
    THelper::Application = app;
    TApp::Timer.start();
    QFont f = app->font();
    f.setFamily(u8"微软雅黑");
    app->setFont(f);
    THelper::Log::SaveInfo("");
    drInfo("程序开始运行...");
}
/** @brief 格式化字符串 - 传统的％s %d等形式
 * @param **示例** - THelper::Format("<Request %d />", {1}) 
 * @param format - 格式化字符串
 * @note 本格式化为传统的％s %d等形式
 * @return 格式化字符串结果
 */
QString THelper::Format(const QString format, ...) {
    DRGRAPH_FORMAT_STRING;
    return result;
}
/** @brief 格式化字符串 - %1 %2 %3 ... 
 * @param **示例** - THelper::FormatN("<Request %1 />", {content}) 
 * @param format - 格式化字符串
 * @param args - 参数列表
 * @return 格式化字符串结果
 */
QString THelper::FormatN(const QString &format, const QVariantList &args) {
    QString result = format;
    for (const QVariant &arg : args) {
        result = result.arg(arg.toString());
    }
    return result;
}
#pragma endregion THelper::常用功能函数}

#pragma region THelper::Util {

/**
 * @brief 兼容window的GetTickCount
 * @return TApp::Timer启动后的毫秒数
 */
qint64 THelper::Util::GetTickCount()
{
    return TApp::Timer.elapsed();
}

/** @brief 获取选项值对应信息
 * @param optionValue - 非期望的选项值
 * @note 根据optionValue中有数据的位，确定哪些选项值不是被调用函数(一般而言会有TOpionts参数)范围内的，若有则报告
 * 本函数主要给开发人员使用，用以提示有非期望的调用Option
 * @return 非期望的选项值对应信息
 */
QString THelper::Util::GetOptionHint(int optionValue) {
    int value = 0x1;
    QString result = "";
    while(optionValue) {
        if(optionValue % 2 == 1)
            result += FORMAT(" 0x%x;", value);
        optionValue >>= 1;
        value <<= 1;
    }
    return result;
}
/** @brief 计算x % base 在[0, base)之间的结果
 * @param x - 待处理数值
 * @param base - 基数
 * @note 计算 x % base 折合到[0, base)之间的结果
 * @return x % base 在[0, base)之间的结果
*/
int THelper::Util::Mod(int x, int y) {
    if(y <= 1)
        return 0;
    x = x % y;
    if(x < 0)
        x += y;
    return x;
}

/** @brief 取得 0 - highest之间的随机数
 * @param highest - 目标范围
 * @return 0 - highest之间的随机数
 */
int THelper::Util::Random(int highest)
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 10, 0)
    return QRandomGenerator::global()->bounded(highest);
#else
    qsrand(QTime::currentTime().msec());
    return qrand() % highest;
#endif
}
/** @brief 读入图标
 * @param iconFileName - 图片文件名称
 * @return
 */
QIcon THelper::Util::LoadIcon(const QString &iconFileName) {
    QIcon icon(iconFileName);
    icon.addPixmap(icon.pixmap(92));
    return icon;
}       
CbwXmlNode * __fastcall localGetWorkingStatusNode(CbwXmlNode * parentNode, QString& attributeName) {
    QString category = THelper::String::GetStringAt(attributeName, "#", 0).trimmed();
    attributeName = THelper::String::GetStringAt(attributeName, "#", 1).trimmed();
    QStringList pathes = category.split(".");
    foreach(QString str, pathes) {
        CbwXmlNode * destNode = parentNode->NodeByAttribute("name", str);
        if(!destNode) {
            destNode = parentNode->AddNode("statusItem");
            destNode->AddAttribute("name", str);
        }
        parentNode = destNode;
    }
    return parentNode;
} 
/** @brief 添加一个工作状态单项
 * @param itemName - 目标位置
 * @param name - 工作状态属性名
 * @param value - 工作状态属性
 */
void THelper::Util::AddWorkingStatus(QString destName, QString name, QString value) {
    QString fileName = THelper::File::GetFile_WorkingStatus();
    QString attributeName = name.contains("#") ? destName + "." + name : destName + "#" + name;
    CbwXML * xml = new CbwXML(fileName, "WorkingStatus");
    if(THelper::File::FileExists(fileName))
        xml->Read();
    CbwXmlNode * destNode = localGetWorkingStatusNode(xml->getRootNode(), attributeName);
    destNode->AddAttribute(attributeName, value);
    xml->Save();
    delete xml;
    // RefreshApplicationStatusXML(!DRGRAPH_FLAG_REBUILD);	// 自动更新内存对象【不存在就不会再更新】
}
/** @brief 添加多个工作状态单项
 * @param itemName - 目标位置
 * @param nameValues - 工作状态属性名值对
 */
void THelper::Util::AddWorkingStatus(QString destName, QString nameValues) {
    QString fileName = THelper::File::GetFile_WorkingStatus();
    CbwXML * xml = new CbwXML(fileName, "WorkingStatus");
    if(THelper::File::FileExists(fileName))
        xml->Read();
    CbwXmlNode * destNode = localGetWorkingStatusNode(xml->getRootNode(), destName);
    CbwXmlNode * valueNode = CbwXmlNode::BuildFromString(nameValues);
    TNameValues attributes = valueNode->getAttributes();
    ITER(attributes) {
        destNode->AddAttribute(it->first, it->second);
    }
    delete valueNode;
    xml->Save();
    delete xml;
    // RefreshApplicationStatusXML(!DRGRAPH_FLAG_REBUILD);	// 自动更新内存对象【不存在就不会再更新】
}
/** @brief 获取工作状态单项
 * @param itemName - 目标位置
 * @param attributeName - 目标属性名
 * @param defaultValue - 缺省属性值
 * @return 工作状态单项值
 */
QString THelper::Util::GetWorkingStatus(QString destName, QString name, QString defaultValue) {
    QString fileName = THelper::File::GetFile_WorkingStatus();
    QString result = defaultValue;
    CbwXML * xml = new CbwXML(fileName, "WorkingStatus");
    if(THelper::File::FileExists(fileName))
        xml->Read();
    QString attributeName = name.contains("#") ? destName + "." + name : destName + "#" + name;
    CbwXmlNode * destNode = localGetWorkingStatusNode(xml->getRootNode(), attributeName);
    if(destNode)
        result = destNode->AttributeValueByName(attributeName, defaultValue);
    delete xml;
    return result;
}
/**
 * @brief BindObject - 绑定两对象
 * @param object1 - 对象1
 * @param object2 - 对象2
 * @param option - 选项范围 [TOption::Forward | TOption::Backward | TOption::BiDir]
 *               - TOption::Forward 正向，即将对象2绑定到对象1的BIND属性上
 *               - TOption::Backward 反向，即将对象1绑定到对象2的BIND属性上
 *               - TOption::BiDir 双向，互相绑定
 */
void THelper::Util::BindObject(QObject *object1, QObject *object2, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Dir_Forward | TOption::Dir_Backward | TOption::Dir_BiDir);
    if(option & TOption::Dir_Forward || TOption::Dir_BiDir) {
        if(object1->property(BIND).toString().length() > 0)
            drWarning(QString("对象[%1]已绑定内容 %2，请检查...%3")
                .arg(THelper::Debug::GetHint_Object(object1))
                .arg(object1->property(BIND).toString())
                .arg(SOURCE_POS_LOG));
        object1->setProperty(BIND, FORMAT("%lu", CAST_Tv(unsigned long, object2)));
    }
    if(option & TOption::Dir_Backward || TOption::Dir_BiDir) {
        if(object2->property(BIND).toString().length() > 0)
            drWarning(QString("对象[%1]已绑定内容 %2，请检查...%3")
                .arg(THelper::Debug::GetHint_Object(object2))
                .arg(object2->property(BIND).toString())
                .arg(SOURCE_POS_LOG));
        object2->setProperty(BIND, FORMAT("%lu", CAST_Tv(unsigned long, object1)));
    }
}
/** @brief 取得目标对象所绑定的对象
 * @param object - 目标对象
 * @return 目标对象所绑定的对象
 */
QObject *THelper::Util::GetBindObject(QObject *object) {
    QString value = object->property(BIND).toString();
    if(value.length()) {
        unsigned long v = value.toLong();
        QObject * obj = reinterpret_cast<QObject *>(v);
        return obj;
    }
    return nullptr;
}
/** @brief 目标对象绑定值
 * @param object - 目标对象
 * @param value - 目标对象所绑定值
 */
void THelper::Util::BindValue(QObject *object, QVariant value) {
    if(object->property(BIND).toString().length() > 0)
        drWarning(QString("对象[%1]已绑定内容 %2，请检查...%3")
            .arg(THelper::Debug::GetHint_Object(object))
            .arg(object->property(BIND).toString())
            .arg(SOURCE_POS_LOG));
    object->setProperty(BIND, value);
}
/** @brief 取得目标对象所绑定的值
 * @param object - 目标对象
 * @return 目标对象所绑定值
 */
QVariant THelper::Util::GetBindValue(QObject *object) {
    return object->property(BIND);
}
/** @brief 判断两个范围是否相交
 * @param area1 - 范围1
 * @param area2 - 范围2
 * @return 两个范围相交的标志
 */
bool THelper::Util::IsIntersectAreas(QPoint area1, QPoint area2) {
    int x1 = std::min(area1.x(), area1.y());
    int y1 = std::max(area1.x(), area1.y());
    int x2 = std::min(area2.x(), area2.y());
    int y2 = std::max(area2.x(), area2.y());
    if(IS_IN_RANGE(x1, x2, y2) || IS_IN_RANGE(y1, x2, y2) ||
        IS_IN_RANGE(x2, x1, y1) || IS_IN_RANGE(y2, x1, y1))
        return true;
    return false;
}
/** @brief 判断目标范围与多个范围间是否相交
 * @param area - 目标范围
 * @param areas - 多个范围
 * @return 目标范围与多个范围间相交标志
 */
bool THelper::Util::IsIntersectAreas(QPoint area, std::vector<QPoint> areas) {
    ITER(areas) {
        if(IsIntersectAreas(*it, area))
            return true;
    }
    return false;
}
/**
 * @brief GetTag 获取对象的Tag属性值
 * @param object - 目标对象
 * @return 目标对象的Tag属性值
 */
int THelper::Util::GetTag(QObject *object)
{
    QVariant value = THelper::RTTI::GetPropertyValue(object, "Tag");
    if(value.canConvert<int>())
        return value.value<int>();
    if(value.canConvert<QString>()) {
        QString s = value.value<QString>();
        if(s.isEmpty())
            return 0;
        if(s.toLower() == "true")
            return 1;
        return s.toInt();
    }
    return 0;
}
#pragma endregion THelper::Util }

#pragma region THelper::File {
#define FILE_PREFIX "file:///"
// 取得程序文件名称
QString THelper::File::GetFile_Application(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix);
    QString result = THelper::Application->applicationFilePath();
#ifdef QT_DEBUG
    result.replace("d.exe", ".exe");
#endif
    if(option & TOption::File_InsertPrefix)
        result = FILE_PREFIX + result;
    return result;
}
// 取得程序输出日志文件名称
QString THelper::File::GetFile_ApplicationLog(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_AutoBackup);
    QString appFileName = GetFile_Application();
    QString result = THelper::File::ExtractFilePath(appFileName) + THelper::File::ExtractPureFileName(appFileName) + "_Debug.log";
    if(option & TOption::File_AutoBackup)
        FileBackup(result);
    return result;
}

QString __fastcall THelper::File::GetFile_ApplicationOption(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_AutoBackup);
    QString appFileName = GetFile_Application();
    appFileName = ChangeFileExt(appFileName, ".Option.cfg");
    // UnicodeString fileName = THelper::File::GetPath_Application() + exeFileName;
    if(option & TOption::File_AutoBackup)
        FileBackup(appFileName); // 先备份下
    return appFileName;
}

// 取得程序工作状态文件名称 - 程序文件后缀名为_WorkingStatus.xml
QString THelper::File::GetFile_WorkingStatus(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_AutoBackup);
    QString fileName = FORMATn("%1%2_WorkingStatus.xml", {
                                                             THelper::File::GetPath_Application(),
                                                             THelper::File::ExtractPureFileName(THelper::File::GetFile_Application())
                                                         });
    if(option & TOption::File_AutoBackup)
        FileBackup(fileName);
    return fileName;
}
// 取得程序所在目录 {APP}/
QString THelper::File::GetPath_Application(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix | TOption::CreateWhenNoexisted);
    QString result = THelper::Application->applicationDirPath() + "/";
    if(option & TOption::File_InsertPrefix)
        result = FILE_PREFIX + result;
    return result;
}
// 取得资源目录 {APP}/res/
QString THelper::File::GetPath_Resource(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix | TOption::CreateWhenNoexisted);
    QString result = GetPath_Application(option) + "res/";
    if(option & TOption::CreateWhenNoexisted)
        CreateDirectory(result);
    return result;
}
// 取得调试目录 {APP}/debug/
QString THelper::File::GetPath_Debug(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix | TOption::CreateWhenNoexisted);
    QString result = GetPath_Application(option) + "debug/";
    if(option & TOption::CreateWhenNoexisted)
        CreateDirectory(result);
     return result;
}
// 取得备份目录 {APP}/backup/
QString THelper::File::GetPath_Backup(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix | TOption::CreateWhenNoexisted);
    QString result = GetPath_Application(option) + "backup/";
    if(option & TOption::CreateWhenNoexisted)
        CreateDirectory(result);
    return result;
}
// 取得语言包目录 {APP}/lang/
QString THelper::File::GetPath_Language(TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix | TOption::CreateWhenNoexisted);
    QString result = GetPath_Resource(option) + "lang/";
    if(option & TOption::CreateWhenNoexisted)
        CreateDirectory(result);
    return result;
}
// 判断文件是否存在
bool THelper::File::FileExists(QString fileName) {
    QFileInfo fi(fileName);
    bool result = fi.isFile();
    return result;
}
// 判断目录是否存在
bool THelper::File::DirExists(QString dirName) {
    THelper::String::EnsureExpectPath(dirName);
    QFileInfo fi(dirName);
    bool result = fi.isDir();
    return result;
}
// 备份fileName文件
bool THelper::File::FileBackup(QString fileName) {
    if(FileExists(fileName)) {
        QString baseFileName = ExtractPureFileName(fileName);
        QString destFileName = GetPath_Backup() + baseFileName + "/" + ExtractFileName(fileName);
        EnsurePath(destFileName);
        return QFile::copy(fileName, destFileName);
    }
    qDebug() << FORMATn("file [%1] is not existed, please check it...", {fileName});
    return false;
}
// 获取文件后缀名
QString THelper::File::ExtractFileExt(QString fileName) {
    QFileInfo fi(fileName);
    QString result = fi.suffix();
    return result;
}
// 获取文件名
QString THelper::File::ExtractFileName(QString fileName) {
    QFileInfo fi(fileName);
    QString result = fi.fileName();
    return result;
}
// 获取文件路径名
QString THelper::File::ExtractFilePath(QString fileName, TOptions option) {
    CHECK_OPTION_RANGE(TOption::File_InsertPrefix);
    QFileInfo fi(fileName);
    QString result = fi.absolutePath() + "/";
    if(option & TOption::File_InsertPrefix)
        result = FILE_PREFIX + result;
    return result;
}
// 获取文件名 － 无后缀名
QString THelper::File::ExtractPureFileName(QString fileName) {
    QFileInfo fi(fileName);
    QString result = fi.completeBaseName();
    return result;
}
// 改变后缀名, 支持 .ext / ext 形式
QString THelper::File::ChangeFileExt(QString fileName, QString newExt) {
    QString ext = ExtractFileExt(fileName);
    if(ext == newExt)
        return fileName;
    if(newExt.startsWith("."))  // 删除目标newExt中首位.
        newExt.replace(0, 1, "");
    if(ext.length() > 0) {  // 原后缀名存在，则替换后缀名
        if(newExt.length() > 0)
            return fileName.replace("." + ext, "." + newExt);
        else
            return fileName.replace("." + ext, "");
    }
    if(newExt.length() > 0) // 之前无后缀名，期望有新的后缀名，则直接添加 .newExt
        return fileName + "." + newExt;
    return fileName; // 之前无后缀名，
}
// 取得文件名，包括pathLevel级目录
QString THelper::File::GetAbbrFileName(QString fileName, int pathLevel) {
    ++pathLevel;
    if(pathLevel <= 0)
        return fileName;
    QStringList pathes = fileName.split("/");
    if(pathes.size() <= pathLevel + 1)
        return fileName;
    QString result = "..";
    int offset = pathes.size() - pathLevel;
    for(int i = 0; i < pathLevel; ++i)
        result += "/" + pathes[i + offset];
    return result;
}
// 创建目标目录 dir
bool THelper::File::CreateDirectory(QString dir) {
    if(dir.startsWith("file:///"))
        dir.replace("file:///", "/");
    QStringList dirs = dir.split("/");
    QString dirName = "/";
    for(int i = 0; i < dirs.size(); ++i) {
        dirName += dirs[i];
        QDir d(dirName);
        if(!d.exists() && !(d.mkdir(dirName)))
            return false;
        dirName += "/";
    }
    return true;
}
// 确保文件所在路径存在
void THelper::File::EnsurePath(QString fileName) {
    QString path = ExtractFilePath(fileName);
    if(!DirExists(path))
        CreateDirectory(path);
}
// 取得父路径名称
QString THelper::File::GetParentPath(QString path) {
    QStringList pathes = path.split("/");
    if(pathes.size() > 0 && pathes[pathes.size() - 1].length() == 0)
        pathes.removeAt(pathes.size() - 1); // 好象最后一项可能为空
    if(pathes.size() > 0) {
        pathes.removeAt(pathes.size() - 1);
        QString result = pathes.join("/");
        THelper::String::EnsureExpectPath(result);
        return result;
    }
    return "";
}
// 获取指定目录下指定后缀名的文件名列表
void THelper::File::BrowseDir(QStringList& fileNames, QString path, QString filters, TOptions option) {
    CHECK_OPTION_RANGE(TOption::DoInSub);
    THelper::String::EnsureWithEnd(path, "/");
    QDir dir(path);
    if(DirExists(path) == false)
        return;
    dir.setFilter(QDir::Files);
    dir.setSorting(QDir::Name);
    dir.setNameFilters(filters.split(";"));
    QStringList files = dir.entryList();
    for(int i = 0; i < files.size(); ++i) {
        fileNames.push_back(path + files[i]);
    }
    if(option & TOption::DoInSub) {
        QDirIterator it(path, QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
        while(it.hasNext()) {
            it.next();
            QFileInfo fileInfo = it.fileInfo();
            BrowseDir(fileNames, fileInfo.absoluteFilePath(), filters, option);
        }
    }
}

#include <windows.h>
void THelper::File::LocateFileInExplorer(QString fileName, QString operation)
{
    // 将 QString 转换为 LPCSTR
    QByteArray baOperation = operation.toLocal8Bit();
    LPCSTR lpcstrOperation = baOperation.constData();

    QByteArray baFile = fileName.toLocal8Bit();
    LPCSTR lpcstrFile = baFile.constData();

    // 调用 ShellExecute
    // HINSTANCE result =
    ShellExecuteA(NULL, lpcstrOperation, lpcstrFile, NULL, NULL, SW_SHOWNORMAL);
    // if (CAST_Tv(int, result) <= 32) {
    //     qWarning() << "ShellExecute failed with error code:" << (int)result;
    // } else {
    //     qDebug() << "ShellExecute succeeded.";
    // }
}

#pragma endregion THelper::File }

#pragma region THelper::String {

/** @brief 产生缩进的空白字符串
 * @param count 缩进级别
 * @param blankStr 缩进的空白字符串
 * @return 相应缩进级别的空白字符串
 */
QString THelper::String::Identation(int count, QString blankStr) {
    QString result;
    for (int i = 0; i < count; ++i)
        result += blankStr;
    return result;
}
// 确保str以tok结尾
QString THelper::String::GenerateKeyHash(const QString &key, const QString &salt)
{// 生成密钥哈希值
    QByteArray data;

    data.append( key.toUtf8() );      // 密钥
    data.append( salt.toUtf8() );     // 盐值
    data = QCryptographicHash::hash( data, QCryptographicHash::Sha1 ).toHex();  // 哈希值

    return data;
}

void THelper::String::EnsureWithEnd(QString& str, QString tok) {
    if(str.endsWith(tok) == false)
        str += tok;
}
// 确保str以tok开始
void THelper::String::EnsureWithStart(QString& str, QString tok) {
    if(str.startsWith(tok) == false)
        str = tok + str;
}
// 确保path以/结尾
void THelper::String::EnsureExpectPath(QString& path) {
    EnsureWithEnd(path, "/");
}
// 取得str中在quot外的subStr的位置

/** @brief 取得str中subStr在匹配quot对外的subStr的位置
 * @param str - 总的待检测处理字符串
 * @param subStr - 目标子串
 * @param quotChar - 分界字符，一般为 " 或 '
 * @param outQuotFlag - 调用时，在两分界字符范围外的标志
 * @return str中subStr在匹配quot对外的subStr的位置
 */
int THelper::String::PositionOfStringOutOfChar(QString str, QString subStr, QString quotChar, bool outQuotFlag) {
    int posOfSub = str.indexOf(subStr);
    int posOfQuot = str.indexOf(quotChar);
    if (posOfSub == TOption::StringPos_NotFound || posOfQuot == TOption::StringPos_NotFound)
        return posOfSub;
    if (posOfSub < posOfQuot)
        if (outQuotFlag)
            return posOfSub;
    str = str.mid(posOfQuot + quotChar.size());
    int expectPos = THelper::String::PositionOfStringOutOfChar(str, subStr, quotChar, false);
    if (expectPos == TOption::StringPos_NotFound)
        return 0;
    return posOfQuot + quotChar.size() - TOption::StringPos_First + expectPos;
}
// 字符串内容转化
QString THelper::String::EncodeText(QString str, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Encode_CanQuot | TOption::Encode_DirectRead | TOption::Encode_SaveXml | TOption::Encode_ReadXml);
    QString result = str;
    std::map<QString, QString> encodeMaps;
    if( (option & TOption::Encode_CanQuot) || (option & TOption::Encode_DirectRead)) {
        encodeMaps["\n"] = "&1;";
        encodeMaps["\t"] = "&2;";
        encodeMaps["\r"] = "&3;";
        encodeMaps["\'"] = "&4;";
        encodeMaps["\""] = "&5;";
        encodeMaps["<"] = "&6;";
        encodeMaps[">"] = "&7;";
    }
    if( (option & TOption::Encode_SaveXml) || (option & TOption::Encode_ReadXml)) {
        encodeMaps["\n"] = "&NL;";
        encodeMaps["\t"] = "&Tab;";
        encodeMaps["\r"] = "&Return;";
        encodeMaps["\'"] = "&quot1;";
        encodeMaps["\""] = "&quot2;";
        encodeMaps["<"] = "&lt;";
        encodeMaps[">"] = "&gt;";      
    }
    bool saveFlag = (option & TOption::Encode_CanQuot) || (option & TOption::Encode_SaveXml);
    bool readFlag = (option & TOption::Encode_DirectRead) || (option & TOption::Encode_ReadXml);
    ITER(encodeMaps) {
        if(saveFlag)
            result.replace(it->first, it->second);
        else if(readFlag)
            result.replace(it->second, it->first);
    }
    if(option & TOption::Encode_ReadXml)
        result.replace("&quot;", "\"");
    return result;
}
// 判断在str中，chars是否按顺序出现
bool THelper::String::HasSeq(QString str, QString chars, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Flag_Reverse);
    bool reverseFlag = option & TOption::Flag_Reverse;
    int secondPos = 0;
    if(chars.length()) {
        if(reverseFlag == false) {
            QString destStr = chars.left(1);
            int firstPos = str.indexOf(destStr);
            if(chars.length() > 1) {
                destStr = chars.mid(1, 1);
                secondPos = str.indexOf(destStr);
            }
            return (firstPos != TOption::StringPos_NotFound && (secondPos == TOption::StringPos_NotFound || firstPos < secondPos));
        } else {
            QString destStr = chars.left(1);
            int firstPos = str.lastIndexOf(destStr);
            if(chars.length() > 1) {
                destStr = chars.mid(1, 1);
                secondPos = str.lastIndexOf(destStr);
            }
            return (firstPos != TOption::StringPos_NotFound && (secondPos == TOption::StringPos_NotFound || secondPos < firstPos));
        }
    }
    return false;
}
// 检测value是否有满足pattern的内容
bool THelper::String::IsSatisfied(QString value, QString pattern, TOptions option) {
    CHECK_OPTION_RANGE(TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole);
    if(option & TOption::Match_CaseInsensitive)
        value = value.toLower();
    if(option & TOption::Match_Regex) { // 正则表达式方式过滤
        QRegularExpression re(pattern);
        if(option & TOption::Match_CaseInsensitive)
            re.setPatternOptions(QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatchIterator it = re.globalMatch(value);
        if(it.hasNext()) {// 有满足条件的内容
            if((option & TOption::Match_Whole) == 0)
                return true;
            QRegularExpressionMatch match = it.next();
            QString result = match.captured(0);
            return result == value;
        }
    } else {
        if(option & TOption::Match_CaseInsensitive)
            pattern = pattern.toLower();
        if( ((option & TOption::Match_Whole)     && value == pattern) || // 文本匹配全部
            ((option & TOption::Match_Whole)== 0 && value.indexOf(pattern) != TOption::StringPos_NotFound))
        return true;
    }
    return false;
}
// 取得正则表达式方式匹配个数
int THelper::String::GetRegMatchNumber(QString content, QString regExpression) {
    if(regExpression.length() == 0)
        return 0;
    QRegularExpression re(regExpression);
    int count = content.split(re).size() - 1;
    if(count <= 0)
        return 0;
    return count;
}
// 正则表达式方式匹配得到的第index个内容
QString THelper::String::GetRegMatchAt(QString content, QString regExpression, int index) {
    if(regExpression.length() == 0)
        return "";
    QRegularExpression re(regExpression);
    int count = content.split(re).size() - 1;
    if(count <= 0)
        return "";
    index = THelper::Util::Mod(index, count);

    QRegularExpressionMatchIterator it = re.globalMatch(content);
    while(it.hasNext()) {
        QRegularExpressionMatch match = it.next();

        if(index == 0) {
            QString result = match.captured(0);
            return result;
        }
        --index;
    }
    return "";
}
// 正则表达式方式匹配得到的第index个内容 - 整数形式
int THelper::String::GetRegMatchAt_Int(QString content, QString regExpression, int index, int defaultValue) {
    int result = defaultValue;
    if(regExpression.length() == 0)
        regExpression = "(-?)\\d+";
    QString value = GetRegMatchAt(content, regExpression, index).toLower();
    if(value.indexOf("0x") != TOption::StringPos_NotFound) {// 可能有相应的 regExpression
        value = value.mid(2); // 去掉 0x
        result = value.toInt(nullptr, 16);
    } else if(value.length())
        result = TTypeConvert::String2Int(value, SOURCE_POS);
    return result;
}
// 获取指定位置的分段字符串
QString THelper::String::GetStringAt(QString content, QString delimiter, int index) {
    QStringList list = content.split(delimiter);
    int count = list.size();
    if(count < 1)
        return content;
    index = THelper::Util::Mod(index, count);
    return list[index];
}
// 删除连续大写情况，保留最后一个大写字母
QString THelper::String::RemoveContinueCaps(QString content) {
    QString capStr = THelper::String::GetRegMatchAt(content, "[A-Z]{2}");
    while(capStr.length() > 0) {
        QString keepStr = capStr[1];
        content = content.replace(capStr, keepStr);
        capStr = THelper::String::GetRegMatchAt(content, "[A-Z]{2}");
    }
    return content;
}

#pragma endregion THelper::String}

#pragma region THelper::RTTI {
QString FindPropertyClassName(const QMetaObject * metaObj, const char * propertyName) {
    if(metaObj == nullptr || metaObj->indexOfProperty(propertyName) == -1)
        return "";
    QString result = FindPropertyClassName(metaObj->superClass(), propertyName);
    if(result.length() > 0)
        return result;
    return metaObj->className();
}
// 遍历输出object的所有Property
void THelper::RTTI::LogAllProperty(QObject * object) {
    const QMetaObject *mo = object->metaObject();
    int propertyCount = mo->propertyCount();
    QList propertyList = object->dynamicPropertyNames();
    drInfo(QString("%1 %2 共有 %3 个Property:").arg(mo->className(), object->objectName(), QString::number(propertyCount + propertyList.count())));
    int i = 0;
    for(i = 0; i < propertyCount; ++i) {
        QMetaProperty pe = mo->property(i);
        QVariant value = pe.read(object);
        drInfo(i + 1 << ". " << FindPropertyClassName(mo, pe.name()) << "::" << pe.typeName() << " " << pe.name() << " = " << value.toString());
    }
    if(propertyList.empty())
        return;
    drInfo(QString("以下为[%1个]动态属性:").arg(QString::number(propertyList.count())));
    for (const QByteArray &name : propertyList) {
        QVariant value = object->property(name);
        drInfo(i + 1 << ". " << FindPropertyClassName(mo, name) << "::" << name << " = " << value.toString());
    }
}
// 遍历输出object的所有Method
void THelper::RTTI::LogAllMethod(QObject *object) {
    const QMetaObject *mo = object->metaObject();
    int methodCount = mo->methodCount();
    drInfo(QString("%1 %2 共有 %3 个Method:").arg(mo->className(), object->objectName(), QString::number(methodCount)));
    for (int i = 0; i < methodCount; ++i) {
        QMetaMethod method = mo->method(i);
        // 获取方法的名称和参数类型等信息
        QByteArray methodSignature = method.methodSignature();
        QString strAll = QString(methodSignature);
        drInfo(i + 1 << ". " << strAll);
    }
}
/**
 * @brief PropertyAblity 属性能力枚举类型
 */
enum PropertyAbility {
    isReadable = 0x1,
    isWritable = 0x2,
    isResettable = 0x4,
    isDesignable = 0x8,
    isScriptable = 0x10,
    isStored = 0x20,
    isUser = 0x40,
    isConstant = 0x80,
    isFinal = 0x100,
    isRequired = 0x200,
    isBindable = 0x400,
    none = 0
};
#define CHECK_PROPERTY(METHOD) \
if( (checkType & PropertyAbility::is##METHOD) && (pe.is##METHOD() == false)) { \
        QString clName = THelper::String::GetStringAt(object->metaObject()->className(), "::", -1);  \
        drError(QString("目标对象[%1 %2]的 [%3] 属性不满足 [%4] 条件").arg(THelper::String::RemoveContinueCaps(clName), object->objectName(), propertyName, #METHOD)); \
        return false; }
// 检测对象 object 是否具有名为 propertyName 的属性
bool THelper::RTTI::ContainProperty(QObject *object, QString propertyName, unsigned int checkType) {
    QList propertyList = object->dynamicPropertyNames();
    bool result = false;
    foreach(QString str, propertyList) {
        if(propertyName.compare(str, Qt::CaseInsensitive) == 0) {
            result = true;
            propertyName = str;
        }
    }
    // bool result = (propertyList.indexOf(propertyName) != -1);
    if(!result) {   // 动态属性中不存在，则回到程序代码设计属性中检查
        const QMetaObject *p = object->metaObject();
        int propertyCount = p->propertyCount();
        for(int i = 0; i < propertyCount; ++i) {
            QMetaProperty pe = p->property(i);
            if(propertyName.compare(pe.name(), Qt::CaseInsensitive) != 0)
                continue;
            // if(pe.isWritable() == false)
            // drERROR()->Append("目标对象的 %1 属性不满足 %2 条件", {propertyName, #METHOD});
            CHECK_PROPERTY(Readable);
            CHECK_PROPERTY(Writable);
            CHECK_PROPERTY(Resettable);
            CHECK_PROPERTY(Designable);
            CHECK_PROPERTY(Scriptable);
            CHECK_PROPERTY(Stored);
            CHECK_PROPERTY(User);
            CHECK_PROPERTY(Constant);
            CHECK_PROPERTY(Final);
            CHECK_PROPERTY(Required);
            CHECK_PROPERTY(Bindable);
            propertyName = pe.name();
            return true;
        }
    }
    // QString clName = THelper::String::GetStringAt(object->metaObject()->className(), "::", -1);
    // drERROR()->Append("目标对象[%1 %2] 无 [%3] 属性，请检查...",
    //                   { THelper::String::RemoveContinueCaps(clName), object->objectName(), propertyName });
    return result;
}
// 检测对象 object 是否具有名为 functionName 的函数
bool THelper::RTTI::ContainMethod(QObject * object, QString functionName) {
    const QMetaObject *mo = object->metaObject();
    int methodCount = mo->methodCount();
    for (int i = 0; i < methodCount; ++i) {
        QMetaMethod method = mo->method(i);
        // 获取方法的名称和参数类型等信息
        QByteArray methodSignature = method.name();
        if(functionName == QString(methodSignature))
            return true;
    }
    return false;
}

template<typename T>
QList<T> Variant2List(const QVariant &variant) {
    QList<T> Ts = variant.value<QList<T>>();
    return Ts;
}

void setListValue(QVariant& variant, int index, QVariant value, QString typeName) {
#define LIST_VALUE(T) if(typeName.contains(#T)) { QList<T> ts = Variant2List<T>(variant); ts[index] = value.value<T>(); variant = QVariant::fromValue(ts); }
    LIST_VALUE(QPointF);
}

bool THelper::RTTI::SetProperty(QObject *object, QString property_name, QVariant value)
{
    QStringList list = property_name.split(".");
    drInfo(QString("设置 %1[%2] 的 %3 属性").arg(object->objectName(), object->metaObject()->className(), property_name));
    QObject * destObject = object;
    QVector<QObject *> objects;
    objects.push_back(object);
    QVariant lastValue = value;
    for(int i = 0; destObject && i < list.count() - 1; ++i) {
        QVariant destValue = THelper::RTTI::GetPropertyValue(destObject, list.at(i));
        QString typeName = destValue.typeName();
        if(typeName == "QTransform") {
            QTransform transform = destValue.value<QTransform>();
            QString subName = list.at(i + 1);
#define TRANSFORM_V(m)  qreal m = transform.m(); if(subName == #m) m = value.toReal()
            TRANSFORM_V(m11);
            TRANSFORM_V(m12);
            TRANSFORM_V(m13);
            TRANSFORM_V(m21);
            TRANSFORM_V(m22);
            TRANSFORM_V(m23);
            TRANSFORM_V(m31);
            TRANSFORM_V(m32);
            TRANSFORM_V(m33);
            transform.setMatrix(m11, m12, m13, m21, m22, m23, m31, m32, m33);
            destValue = QVariant::fromValue(transform);
            lastValue = destValue;
            list.erase(list.begin() + (i + 1), list.end());
            break;
        }
        if(typeName.startsWith("QList")) {
            uint index = list.at(i + 1).toUInt();
            QString propertyName = list.at(i);
            const QMetaObject *mo = destObject->metaObject();
            int propertyCount = mo->propertyCount();
            bool unknown = true;
            for(int j = 0; j < propertyCount; ++j) {
                QMetaProperty pe = mo->property(j);
                if(propertyName == pe.name()) {
                    QVariant listValue = pe.read(destObject);
                    setListValue(listValue, index, value, typeName);
                    destValue = listValue;
                    lastValue = destValue;
                    unknown = false;
                    break;
                }
            }
            if(unknown) {
                drError("未处理列表属性: " << typeName << "  请检查...");
            }
            list.erase(list.begin() + (i + 1), list.end());
            break;
        }
        if(destValue.canConvert<QObject *>()){
            destObject = destValue.value<QObject *>();
            objects.push_back(destObject);
        }
        else
            destObject = nullptr;
    }
    if(objects.count() == list.count()){
        for(int i = list.count() - 1; i >= 0; --i) {
            QString propertyName = list.at(i);
            objects[i]->setProperty(Q(propertyName), lastValue);
            // drINFO()->Format("设置 [%1] 对象的 [%2] 属性值为 %3, 结果为 %4",
            //                  {objects[i]->objectName(), propertyName, lastValue,
            //                   objects[i]->property(Q(propertyName))});
            if(i)
                lastValue = QVariant::fromValue(objects[i]);
        }
        return true;
    }
    else
        drError(QString("对象数目 %1 与属性数目 %2 不等，无法设置属性，请检查...").arg(objects.count(), list.count()));
    return false;
}
// 由 XmlNode 节点内容创建相应的 QObject 对象，并相应赋值
// QObject *THelper::RTTI::ObjectFromXmlNode(CbwXmlNode *xmlNode, QWidget * parent, QObjectList * list)
// {
//     QObject * result = NULL;
//     QString nodeName = xmlNode->getName().toLower();
//     if(nodeName == "action" || nodeName == "largebutton" || nodeName == "button") {
//         QAction * action = new QAction();        
//         result = action;
//     }
//     if(nodeName == "radiobutton") {
//         QRadioButton * radioButton = new QRadioButton();
//         result = radioButton;
//     }
//     if(nodeName == "buttongroup") { // 按钮组
//         QButtonGroup * group = new QButtonGroup(parent);
//         for(int i = 0; i < xmlNode->GetElementCount(); ++i) {
//             CbwXmlNode * subNode = xmlNode->GetNodeAt(i);
//             int id = -1;
//             QString ribbonStyle = subNode->AttributeValueByName("RibbonStyle", "", TOption::DeleteAfterRead);
//             // if(ribbonStyle.length() > 0) {
//             //     if(ribbonStyle.contains("RibbonStyle") == false)
//             //         ribbonStyle = "RibbonStyle" + ribbonStyle;
//             //     SARibbonBar::RibbonStyle style = StringToEnum<SARibbonBar::RibbonStyle>(ribbonStyle);
//             //     // TEnums_Filter::StringToEnum(ribbonStyle);
//             //     id = int(style);
//             // }
//             QObject * subObject = ObjectFromXmlNode(subNode, parent, list);
//             if(QRadioButton * radioButton = dynamic_cast<QRadioButton *>(subObject))
//                 group->addButton(radioButton, id);
//         }
//         result = group;
//     }
//     if(nodeName == "gallery") {
//         // if(SARibbonPannel * panel = dynamic_cast<SARibbonPannel *>(parent)) {
//         //     SARibbonGallery* gallery = panel->addGallery();
//         //     result = gallery;
//         //     gallery->setFixedWidth(500);
//         //     SARibbonGalleryGroup * firstGroup = NULL;
//         //     for(int i = 0; i < xmlNode->GetElementCount(); ++i) {
//         //         CbwXmlNode * subNode = xmlNode->GetNodeAt(i);
//         //         if(subNode->getName() == "Group") {
//         //             QList< QAction* > galleryActions1;
//         //             for(int j = 0; j < subNode->GetElementCount(); ++j) {
//         //                 QAction * action = new QAction();
//         //                 RefreshObject(subNode->GetNodeAt(j), action);
//         //                 galleryActions1.append(action);
//         //                 if(list)
//         //                     list->append(action);
//         //             }
//         //             SARibbonGalleryGroup* group1 = gallery->addCategoryActions(subNode->AttributeValueByName("text", "", TOption::DeleteAfterRead), galleryActions1);
//         //             RefreshObject(subNode, group1);
//         //             group1->setGalleryGroupStyle(SARibbonGalleryGroup::IconWithWordWrapText);
//         //             group1->setMaximumHeight(((galleryActions1.count() - 1) / 6 + 1) * 80);
//         //             group1->setGridMinimumWidth(80);
//         //             if(firstGroup == NULL)
//         //                 firstGroup = group1;
//         //         } else {
//         //             drError(QString("Gallery下一级节点应该为Group节点，目前类型不处理 > %1%2").arg(subNode->GetText(), Q(SOURCE_POS_LOG)));
//         //         }
//         //     }
//         //     if(firstGroup)
//         //         gallery->setCurrentViewGroup(firstGroup);
//         // }
//     }
//     // if(result && xmlNode->ContainAttribute("command"))
//         // result->setProperty(ID, xmlNode->AttributeValueByName("command", "", TOption::DeleteAfterRead));
//     RefreshObject(xmlNode, result);
//     if(!result)
//         drError("Can't build Object from xmlNode: " << xmlNode->GetText());
//     return result;
// }

void THelper::RTTI::RefreshObject(CbwXmlNode *xmlNode, QObject *object)
{
    if(!object)
        return;
    TNameValues attributes = xmlNode->getAttributes();
    ITER(attributes) {
        QString propertyName = it->first;
        QString propertyValue = it->second;
        if(propertyName == "name")
            propertyName = "objectName";

        if(ContainProperty(object, propertyName, PropertyAbility::isWritable)) {
            // ContainProperty确认后，propertyName会更新为正确大小写的属性名，以确保后续逻辑正确
            QString propertyType = GetPropertyType(object, propertyName);            
            QVariant value = ConvertValue(propertyValue, propertyType);
            object->setProperty(Q(propertyName), value);
         } else {    // 动态属性，均为字符串类型
            object->setProperty(Q(propertyName), it->second);
            if(propertyName == "tag")
                drInfo(QString("设置[%1]属性值为[%2]后，属性值为[%3]")
                    .arg(propertyName, propertyValue, THelper::RTTI::GetPropertyValue(object, propertyName).toString()));
        }
    }
}
// 获取对象 object 的名为 propertyName 的属性的类型名称
QString THelper::RTTI::GetPropertyType(QObject *object, QString propertyName) {
    if(object->dynamicPropertyNames().indexOf(propertyName) != -1)
        return "QString";
    const QMetaObject *p = object->metaObject();
    int propertyCount = p->propertyCount();
    for(int i = 0; i < propertyCount; ++i) {
        QMetaProperty pe = p->property(i);
        if(propertyName.compare(pe.name(), Qt::CaseInsensitive) == 0)
            return pe.typeName();
    }
    return "NULL";
}

QVariant THelper::RTTI::GetPropertyValue(QObject *object, QString propertyName)
{
    const QMetaObject *mo = object->metaObject();
    int propertyCount = mo->propertyCount();
    for(int i = 0; i < propertyCount; ++i) {
        QMetaProperty pe = mo->property(i);
        if(propertyName.compare(pe.name(), Qt::CaseInsensitive) == 0) {
            QVariant value = pe.read(object);
            return value;
        }
    }
    QList propertyList = object->dynamicPropertyNames();
    foreach(QString str, propertyList) {
        if(propertyName.compare(str, Qt::CaseInsensitive) == 0) {
            QVariant value = object->property(Q(str));
            return value;
        }
    }
    return "";
}
// 将字符串 value 转化为目标 type 类型
QVariant THelper::RTTI::ConvertValue(QString value, QString type) {
    QVariant result;
    try {
        if(type == "QString")
            result = value;
        else if(type == "bool")
            result = !(value.toLower() == "false" || value.length() == 0 || value.trimmed() == "0");
        else if(type == "int")
            result = int(TTypeConvert::String2Int(value, SOURCE_POS));
        else if(type == "QIcon") {
            if(value.startsWith(":"))
                result = QIcon(value);
            else {
                if(value.contains(":") == false)
                    value = THelper::File::GetPath_Application() + value;
                if(THelper::File::FileExists(value))
                    result = QIcon(value);
            }
        }
        else if(type == "QKeySequence")
            result = QKeySequence(QLatin1String(value.toLatin1()));
    } catch (QException & ex) {
        drError(QString("将字符串 [%1] 转化为 [%2] 类型时出现异常： ％3").arg(value, type, ex.what()));
    }
    if(result.isValid() == false)
        drError(QString("无法将字符串 [%1] 转化为 [%2] 类型，请检查或补充...").arg(value, type));
    return result;
}

#pragma endregion THelper::RTTI}

#pragma region THelper::Log {
// 保存日志信息
void THelper::Log::SaveInfo(QString msg, QColor color)
{
    // if(THelper::LogTextEdit) {
    //     THelper::LogTextEdit->setTextColor(color);
    //     THelper::LogTextEdit->append(msg);
    // }
    // qInfo() << msg;

    QString logFileName = THelper::File::GetFile_ApplicationLog();
    QFile file(logFileName);
    bool status = file.open((msg.length() == 0 ? QIODevice::WriteOnly : QIODevice::Append) | QIODevice::Text);
    if(status == false)
        return;
    if(msg.length()) {
        QTextStream txtOutput(&file);
        txtOutput << msg << "\n";
    }
    file.close();
}
// 重新载入显示所有日志，一般在设置输出日志控件时使用，因为这之前可能会有日志已经生成
void THelper::Log::ReloadLog() {
    // if(!THelper::LogTextEdit)
    //     return;
    // THelper::LogTextEdit->setReadOnly(true);
    // QString logFileName = THelper::File::GetFile_ApplicationLog();
    // QFile file(logFileName);
    // bool status = file.open(QIODevice::ReadOnly | QIODevice::Text);
    // if(status == false)
    //     return;
    // QByteArray array = file.readAll();
    // file.close();
    // QString strAll = QString(array);
    // QStringList destination = strAll.split("\n");
    // foreach(QString str, destination) {
    //     QColor color = Qt::black;
    //     if(str.contains("> Error:"))
    //         color = Qt::red;
    //     if(str.contains("> Warning: "))
    //         color = Qt::magenta;
    //     THelper::LogTextEdit->setTextColor(color);
    //     THelper::LogTextEdit->append(str);
    // }
}
#pragma endregion THelper::Log }
#pragma endregion THelper}

#pragma region 全局应用 {
bool TApp::EnableAutoChangeValue = true;
bool TApp::LogWithoutTimeElapse = false;
QString TApp::Language = "Chinese";
QElapsedTimer TApp::Timer;
QPointF TApp::DefaultPoint = QPointF(-1234.5, -2345.6);
QPen * TApp::LastPen = nullptr;
QBrush * TApp::LastBrush = nullptr;
TCbwFont * TApp::LastFont = nullptr;
#pragma endregion 全局应用 }

#pragma region 级联操作类 TCascade {
// 构造函数
TCascade::TCascade(QString statusItem, bool warningWhenNoStatusItem) {
    mStatusItem = statusItem;
    mWarningWhenNoStatusItem = warningWhenNoStatusItem;
}
// 添加一条状态项
TCascade *TCascade::AddStatus(QString name, QString value) {
    if(mStatusItem.length())
        THelper::Util::AddWorkingStatus(mStatusItem, name, value);
    else if(mWarningWhenNoStatusItem) {
        drWarning(QString("本类型[%1]未指定StatusItem，无法写入相应状态项 (%2 = %3)， 请检查...%4")
                      .arg(get_class_name(*this))
            .arg(name)
            .arg(value)
            .arg(SOURCE_POS_LOG));
    }
    return this;
}
// 获取状态项值
QString TCascade::GetStatus(QString name, QString defaultValue) {
    QString result = defaultValue;

    if(mStatusItem.length())
        result = THelper::Util::GetWorkingStatus(mStatusItem, name, defaultValue);
    else
        drError(QString("本类型[%1]未指定StatusItem，无法读出 [%2] 状态项， 请检查...").arg(get_class_name(*this), name));
    return result;
}

TCascade *TCascade::set(QString name, QVariant value) {
    if(name.compare("statusItem", Qt::CaseInsensitive))
        mStatusItem = value.toString();
    else if(name.compare("enableLog", Qt::CaseInsensitive))
        setEnableLog(value.toBool());
    return this;
}
#pragma endregion 级联操作类 TCascade }

void ObjectHintToXmlNode(QObject * object, CbwXmlNode * xmlNode, TOptions option) {
    if(object == nullptr)
        return;
    xmlNode->setName(object->metaObject()->className());
    xmlNode->AddAttribute("name", object->objectName());
    // // if(CAST_Q(Widget, object)) {
    // //     QRect rect = Widget->geometry();
    // //     xmlNode->AddAttribute_Rect("rect", rect);
    // //     if(option & TOption::DoInSub) {
    // //         ITER(Widget->children()) {
    // //             CbwXmlNode * subNode = xmlNode->AddNode("subNode");
    // //             ObjectHintToXmlNode(*it, subNode, TOption::DoInSub);
    // //         }
    // //     }
    // // }
    // // if(CAST_Q(Layout, object)) {
    //     QRect rect = Layout->geometry();
    //     xmlNode->AddAttribute_Rect("rect", rect);
    //     if(option & TOption::DoInSub) {
    //         int num = Layout->count();
    //         for(int i = 0; i < num; ++i) {
    //             auto item = Layout->itemAt(i);
    //             if (QWidget *widget = item->widget()) {
    //                 CbwXmlNode * subNode = xmlNode->AddNode("subNode");
    //                 ObjectHintToXmlNode(widget, subNode, TOption::DoInSub);
    //             }
    //             else if (QLayout *childLayout = item->layout()) {
    //                 CbwXmlNode * subNode = xmlNode->AddNode("subNode");
    //                 ObjectHintToXmlNode(childLayout, subNode, TOption::DoInSub);
    //             }
    //         }
    //     }
    // }
}
// 取得对象的调试信息
QString THelper::Debug::GetHint_Object(QObject *object, TOptions option) {
    CHECK_OPTION_RANGE(TOption::OnlyMe | TOption::DoInSub);
    CbwXmlNode * xmlNode = new CbwXmlNode("hint");
    ObjectHintToXmlNode(object, xmlNode, option);
    QString result = QString(xmlNode->GetHint());
    delete xmlNode;
    return result;
}

CbwXML * THelper::Resource::XmlFile = nullptr;
QString THelper::Resource::GetResourceString(QString attributePath) {
    if(!THelper::Resource::XmlFile) {
        QString fileName = THelper::File::GetPath_Language() + TApp::Language + "/Resources.xml";
        THelper::Resource::XmlFile = new CbwXML(fileName);
        if(THelper::File::FileExists(fileName))
            THelper::Resource::XmlFile->Read();
    }
    QStringList list = attributePath.split(".");
    if(list.count() == 1)
        list.insert(0, "default");
    CbwXmlNode * destNode = THelper::Resource::XmlFile->getRootNode();
    for(int i = 0; i < list.count() - 1; ++i)
        if(destNode)
            destNode = destNode->NodeByName(list.at(i));
    QString attributeName = list.at(list.count() - 1);
    if(destNode)
        attributeName = destNode->AttributeValueByName(attributeName, attributeName);
    return attributeName;
}

// TDialog::TDialog(TOption dialogType, QString statusItem) : TCascade(statusItem) {
//     FParent = nullptr;
//     FResult = "";
//     FDefaultFileName = "";
//     if(statusItem.length() == 0)
//         this->SetWarningWhenNoStatusItem(false);
//     SetDialogType(dialogType);
// }

// TDialog * TDialog::SetDialogType(TOption value)
// {
//     FDialogType = value;
//     if(FDialogType == TOption::Dialog_FileOpen) {
//         FTitle = "打开文件";
//         FFilter = "*.*";
//     }
//     if(FDialogType == TOption::Dialog_FileSave) {
//         FTitle = "保存文件";
//         FFilter = "*.*";
//     }
//     if(FDialogType == TOption::Dialog_Color) {
//         FTitle = "选择颜色";
//     }
//     return this;
// }

// QVariant TDialog::Choose() {
//     if(FDialogType == TOption::Dialog_FileOpen || FDialogType == TOption::Dialog_FileSave) {
//         QFileDialog dialog(FParent);
//         dialog.setAcceptMode(FDialogType == TOption::Dialog_FileOpen ? QFileDialog::AcceptOpen : QFileDialog::AcceptSave);
//         dialog.setWindowTitle(FTitle);
//         dialog.setNameFilter(FFilter);

//         QString statusName = FDialogType == TOption::Dialog_FileOpen ? "lastOpen" : "lastSave";
//         QString lastFileName = GetStatus(statusName);
//         if(lastFileName.length() > 0)
//             FDefaultFileName = THelper::String::GetStringAt(lastFileName, ";", 0);
//         dialog.setDirectory(THelper::File::ExtractFilePath(FDefaultFileName));
//         if(FDefaultFileName.length())
//             dialog.selectFile(FDefaultFileName);
//         dialog.setOptions(FFileOptions);
//         if(dialog.exec())
//             return dialog.selectedFiles().join(";");
//     }
//     if(FDialogType == TOption::Dialog_Color) {
//         QColorDialog dialog(FParent);
//         dialog.setWindowTitle(FTitle);
//         dialog.setCurrentColor(FDefaultColor);
//         dialog.setOptions(FColorOptions);
//         if(dialog.exec())
//             return dialog.selectedColor();
//     }
//     return "";
// }

