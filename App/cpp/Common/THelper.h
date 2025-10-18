#ifndef THELPER_H
#define THELPER_H
#include <QString>
#include <QGuiApplication>
#include <QException>
#include <QColor>
#include <qmetaobject.h>
// #include <QFileDialog>
#include "DrLog.h"
#include "cpp/DrGraphDefs.h"

class CbwXML;
class CbwXmlNode;
class THelper
{
#pragma region 常用功能函数 {
public:
    static unsigned int AppStatus;  ///< 程序运行的状态
    static unsigned int EscapeMode; ///< 转义模式
    static QGuiApplication * Application;   ///< 全局Application

    static void InitApp(QGuiApplication* app);  // 程序初始化工作
    static QString Format(const QString format, ...);
    static QString FormatN(const QString &format, const QVariantList &args);
#pragma endregion 常用功能函数 }

    class Util {
    public:
        static qint64 GetTickCount();   // TApp::Timer启动后的毫秒数
        static QString GetOptionHint(int optionValue);  // 获取选项值对应信息
        static int Mod(int x, int base);    // 计算x % base 在[0, base)之间的结果
        static int Random(int highest);     // 取得 0 - highest之间的随机数
        static QIcon LoadIcon(const QString& iconFileName); // 读入图标
        static void AddWorkingStatus(QString itemName, QString name, QString value);    // 添加一个工作状态单项
        static void AddWorkingStatus(QString itemName, QString nameValues); // 添加多个工作状态单项
        static QString GetWorkingStatus(QString itemName, QString attributeName, QString defaultValue = "");    // 获取工作状态单项
        static void BindObject(QObject * object1, QObject * object2, TOptions option = TOption::Dir_BiDir);     // 绑定两对象
        static QObject * GetBindObject(QObject * object);   // 取得目标对象所绑定的对象
        static void BindValue(QObject * object, QVariant value);    // 目标对象绑定值
        static QVariant GetBindValue(QObject * object);    // 取得目标对象所绑定的值
        static bool IsIntersectAreas(QPoint area1, QPoint area2);   // 判断两个范围是否相交
        static bool IsIntersectAreas(QPoint area, std::vector<QPoint> areas); // 判断目标范围与多个范围间是否相交
        static int GetTag(QObject* object); // 获取对象的Tag属性值
    };

    /** @brief 文件相关功能函数
     * @note 所有路径以/结尾，文件名不以/结尾
     */
    class File {
    public:
        /** @brief 取得程序文件名称
         * @param option - 选项范围 [TOption::File_InsertPrefix]
         * - File_InsertPrefix: 在开头插入 file:///
         * @return 程序文件名称
         */
        static QString GetFile_Application(TOptions option = TOption::NoOption);
        /** @brief 取得程序输出日志文件名称 - 程序文件后缀名为_Debug.log
         * @param option - 选项范围 [TOption::File_AutoBackup]
         * - File_AutoBackup: 打开文件后自动备份
         * @return 程序输出日志文件名称
         */
        static QString GetFile_ApplicationLog(TOptions option = TOption::NoOption);
        /** @brief 取得程序配置选项文件名称 - 程序文件后缀名为_Option.xml
         * @param option - 选项范围 [TOption::File_AutoBackup]
         * - File_AutoBackup: 打开文件后自动备份
         * @return 程序配置选项文件名称
         */
        static QString GetFile_ApplicationOption(TOptions option = TOption::NoOption);
        /** @brief 取得程序工作状态文件名称 - 程序文件后缀名为_WorkingStatus.xml
         * @param option - 选项范围 [TOption::File_AutoBackup]
         * - File_AutoBackup: 打开文件后自动备份
         * @return 程序输出日志文件名称
         */
        static QString GetFile_WorkingStatus(TOptions option = TOption::NoOption);
        /** @brief 取得程序所在目录   {APP}/
         * @param option - 选项范围 [TOption::File_InsertPrefix | TOption::CreateWhenNoexisted]
         * - File_InsertPrefix: 在开头插入 file:///
         * - CreateWhenNoexisted: 若目录不存在，则自动创建 [本函数中无用，为调用兼容处理]
         * @return 程序所在目录   {APP}/
         */
        static QString GetPath_Application(TOptions option = TOption::NoOption);
        /** @brief 取得程序资源目录   {APP}/res/
         * @param option - 选项范围 [TOption::File_InsertPrefix | TOption::CreateWhenNoexisted]
         * - File_InsertPrefix: 在开头插入 file:///
         * - CreateWhenNoexisted: 若目录不存在，则自动创建
         * @return 程序资源目录   {APP}/res/
         */
        static QString GetPath_Resource(TOptions option = TOption::CreateWhenNoexisted);
        /** @brief 取得程序调试目录   {APP}/debug/
         * @param option - 选项范围 [TOption::File_InsertPrefix | TOption::CreateWhenNoexisted]
         * - File_InsertPrefix: 在开头插入 file:///
         * - CreateWhenNoexisted: 若目录不存在，则自动创建
         * @return 程序调试目录   {APP}/debug/
         */
        static QString GetPath_Debug(TOptions option = TOption::CreateWhenNoexisted);
        /** @brief 取得程序备份目录   {APP}/backup/
         * @param option - 选项范围 [TOption::File_InsertPrefix | TOption::CreateWhenNoexisted]
         * - File_InsertPrefix: 在开头插入 file:///
         * - CreateWhenNoexisted: 若目录不存在，则自动创建
         * @return 程序备份目录   {APP}/backup/
         */
        static QString GetPath_Backup(TOptions option = TOption::CreateWhenNoexisted);
        /** @brief 取得程序语言包目录  {APP}/lang/
         * @param option - 选项范围 [TOption::File_InsertPrefix | TOption::CreateWhenNoexisted]
         * - File_InsertPrefix: 在开头插入 file:///
         * - CreateWhenNoexisted: 若目录不存在，则自动创建
         * @return 程序语言包目录   {APP}/lang/
         */
        static QString GetPath_Language(TOptions option = TOption::CreateWhenNoexisted);
        /** @brief 判断文件是否存在
         * @param fileName - 待判断的文件名
         * @return 文件存在的标志
         */
        static bool FileExists(QString fileName);
        /** @brief 判断目录是否存在
         * @param dirName - 待判断的路径名
         * @return dirName为已存在路径的标志
         */
        static bool DirExists(QString dirName);
        /** @brief 备份fileName文件
         * @param fileName - 待备份的文件名
         * @note 在备份目录下，各fileName会单独对应一个目录，根据内容的MD5值计算出备份文件名称
         * @return 备份成功/失败标志 － fileName不存在时会失败
         */
        static bool FileBackup(QString fileName);
        /** @brief 获取文件后缀名
         * @param fileName - 文件名
         * @return 文件后缀名
         */
        static QString ExtractFileExt(QString fileName);
        /** @brief 获取文件名 - 不包括路径名
         * @param fileName - 文件名称 - 包括路径名
         * @return 不包括路径名的文件名
         */
        static QString ExtractFileName(QString fileName);
        /** @brief 获取文件路径名
         * @param fileName - 文件名称 - 包括路径名
         * @param option - 选项范围 [TOption::File_InsertPrefix]
         * - File_InsertPrefix: 在开头插入 file:///
         * @return 文件路径名
         */
        static QString ExtractFilePath(QString fileName, TOptions option = TOption::NoOption);
        /** @brief 获取纯文件名 － 无后缀名
         * @param fileName - 文件名称
         * @return 纯文件名 － 无后缀名
         */
        static QString ExtractPureFileName(QString fileName);
        /** @brief 改变文件后缀名
         * @param fileName - 文件名称
         * @param newExt - 目标后缀名，可带. 也可不带.
         * @return 后缀名为newExt的新文件名
         */
        static QString ChangeFileExt(QString fileName, QString newExt);
        /** @brief 取得文件缩略名
         * @param fileName - 文件名称
         * @param pathLevel - 结果中，含目录的最多级数，超过的以..表示
         * @note /home/drgraph/qt/teaching/1.cpp & 1 -> ../teaching/1.cpp
         * @return 文件缩略名
         */
        static QString GetAbbrFileName(QString fileName, int pathLevel);
        /** @brief 创建目标目录
         * @param dir - 待创建的目录名称
         * @note 将逐级创建，确保最终dir能创建
         * @return 成功创建 dir 的标志
         */
        static bool CreateDirectory(QString dir);
        /** @brief 确保文件所在路径存在
         * @param fileName - 目标文件名称
         * @note 取得fileName的路径名称，调用CreateDirectory确保该路径存在
         */
        static void EnsurePath(QString fileName);
        /** @brief 取得父路径名称
         * @param path - 目标路径名称
         * @return 父路径名称
         */
        static QString GetParentPath(QString path);
        /** @brief 获取指定目录[path]下指定条件[filters]的文件名列表
         * @param[out] fileNames - 满足条件的所有文件名构成的列表
         * @param[in] path - 起始目录
         * @param[in] filters - 过滤条件，一般为某种通配符，如 *.*, *.png
         * @param[in] option - 选项范围 [TOption::DoInSub]
         * - TOption::DoInSub: 查找子文件夹
         */
        static void BrowseDir(QStringList& fileNames, QString path, QString filters = "*.*", TOptions option = TOption::NoOption);
        static void LocateFileInExplorer(QString fileName, QString operation = "explorer");
    };

    /** @brief 字符串相关功能函数
     */
    class String {
    public:
        static QString Identation(int count, QString blankStr = "\t");
        /**
         * @brief 生成密钥哈希值
         *
         * @param key - 密钥
         * @param salt - 盐值
         * @return QString - 密钥哈希值
         */
        static QString GenerateKeyHash(const QString& key, const QString& salt );
        /** @brief 确保str以tok结尾
         * @param str - 待检测处理字符串
         * @param tok - 期望结尾
         */
        static void EnsureWithEnd(QString& str, QString tok);
        /** @brief 确保str以tok开始
         * @param str - 待检测处理字符串
         * @param tok - 期望开始
         */
        static void EnsureWithStart(QString& str, QString tok);
        /** @brief 确保path为目录形式，即以/结束
         * @param[in/out] path - 待检测处理目录名称
         */
        static void EnsureExpectPath(QString& path);
        static int  PositionOfStringOutOfChar(QString str, QString subStr, QString quotChar, bool outQuotFlag = true); //
        /** @brief 字符串编码处理 － 主要用于XML文件IO、引号内正确表示，以及原始可读状态
         * @param str - 待编码处理字符串
         * @param option - 选项范围 [TOption::Encode_CanQuot | TOption::Encode_DirectRead | TOption::Encode_SaveXml | TOption::Encode_ReadXml]
         * - TOption::Encode_CanQuot 与 TOption::Encode_DirectRead：进行QUOT引用内外处理
         * - TOption::Encode_SaveXml | TOption::Encode_ReadXml: 进行XML文件IO处理
         * @return 编码后的字符串
         */
        static QString EncodeText(QString str, TOptions option);    // 字符串内容转化
        /** @brief 判断在str中，chars是否按顺序出现
         * @param str - 待检测字符串
         * @param chars - 期望按顺序出现的字符串，2字符，如)(, ()
         * @param optoin - 选项范围[TOption::Flag_Reverse]
         * - TOption::Flag_Reverse: 逆序检查
         * @return 在str中，chars按顺序出现的标志
         */
        static bool HasSeq(QString str, QString chars, TOptions optoin = TOption::NoOption);
        /** @brief 检测value中是否有满足pattern的内容
         * @param value - 待检测字符串内容
         * @param pattern - 目标条件，与option组合确定最终条件
         * @param option - 选项范围[TOption::Match_CaseInsensitive | TOption::Match_Regex | TOption::Match_Whole]
         * - TOption::Match_CaseInsensitive: 大小写不敏感
         * - TOption::Match_Whole: 全词匹配
         * - TOption::Match_Regex: 正则表达式匹配
         * @return value中有满足pattern的内容的标志
         */
        static bool IsSatisfied(QString value, QString pattern, TOptions option = TOption::Match_Whole);
        /** @brief 取得正则表达式方式匹配个数
         * @param content - 待检测字符串内容
         * @param regExpression- 正则表达式
         * @return 匹配个数
         */
        static int GetRegMatchNumber(QString content, QString regExpression);
        /** @brief 正则表达式方式匹配得到的第index个内容
         * @param content - 待检测字符串内容
         * @param regExpression - 正则表达式
         * @param index - 期望下标
         * @return 目标匹配结果
         */
        static QString GetRegMatchAt(QString content, QString regExpression, int index = 0);
        /** @brief 正则表达式方式匹配得到的第index个内容 - 整数形式
         * @param content - 待检测字符串内容
         * @param regExpression - 正则表达式，用于匹配得到整数形式的字符串
         * @param index - 期望下标
         * @param defaultValue - 如果指定下标处无整数，则取得缺省值
         * @return 目标匹配结果
         */
        static int GetRegMatchAt_Int(QString content, QString regExpression = "(-?)\\d+", int index = 0, int defaultValue = 0);
        /** @brief 获取指定位置的分段字符串
         * @param content - 整体字符串
         * @param delimiter - 分隔字符串
         * @param index - 目标位次
         * @return 指定位置的分段字符串
         */
        static QString GetStringAt(QString content, QString delimiter, int index = 0);
        /** @brief 删除连续大写情况，保留最后一个大写字母
         * @param content - 待处理字符串
         * @return 处理后的字符串
         */
        static QString RemoveContinueCaps(QString content);
    };

    /** @brief RTTI相关功能函数
     */
    class RTTI {
    public:
        /** @brief 遍历输出object的所有Method
         * @param object - 目标对象
         */
        static void LogAllMethod(QObject * object);
        /** @brief 遍历输出object的所有Property
         * @param object - 目标对象
         */
        static void LogAllProperty(QObject * object);
        /** @brief 由 XmlNode 节点内容创建相应的 QObject 对象，并相应赋值
         * @param xmlNode - XmlNode 节点
         * @return 所创建的 QObject 对象
         */
        // static QObject * ObjectFromXmlNode(CbwXmlNode * xmlNode, QWidget * parent = nullptr, QObjectList * list = nullptr);
        /** @brief 用 xmlNode 节点中的属性值，更新 QObject 对象的属性值
         * @param xmlNode - XmlNode 节点
         * @param object - 待更新属性的 QObject 对象
         */
        static void RefreshObject(CbwXmlNode * xmlNode, QObject * object);
        /** @brief 检测对象 object 是否具有名为 propertyName 的属性
         * @param object - 目标对象
         * @param propertyName - 目标属性
         * @return 对象 object 具有名为 propertyName 的属性的标志
         */
        static bool ContainProperty(QObject * object, QString propertyName, unsigned int checkType = 0);
        /** @brief 获取对象 object 的名为 propertyName 的属性的类型名称
         * @param object - 目标对象
         * @param propertyName - 目标属性
         * @return 对象 object 的名为 propertyName 的属性的类型名称
         */
        static QString GetPropertyType(QObject * object, QString propertyName);
        static QVariant GetPropertyValue(QObject * object, QString propertyName);
        /** @brief 将字符串 value 转化为目标 type 类型
         * @param value - 待转化的字符串
         * @param type - 目标类型
         * @return 转换结果
         */
        static QVariant ConvertValue(QString value, QString type);
        static bool ContainMethod(QObject * object, QString functionName);
        static bool SetProperty(QObject * object, QString propertyName, QVariant propertyValue);
    };

    /** @brief 日志输出相关函数
     */
    class Log {
    public:
        /** @brief 保存日志信息
         * @param msg - 待保存内容
         * @param type - 信息类型
         */
        static void SaveInfo(QString msg, QColor color = Qt::black);
        /** @brief 重新载入显示所有日志，一般在设置输出日志控件时使用，因为这之前可能会有日志已经生成
         */
        static void ReloadLog();
    };

    class Debug {
    public:
        /** @brief 取得对象的调试信息
         * @param object - 待调试对象
         * @return
         */
        static QString GetHint_Object(QObject * object, TOptions option = TOption::OnlyMe) ;
    };

    class Resource {
    public:
        static CbwXML * XmlFile;
        static QString GetResourceString(QString attributePath);
    };
};

#define RES(A) THelper::Resource::GetResourceString(A)
#define RES_PROP(name) CbwXML::PropertyTransNode ? CbwXML::PropertyTransNode->AttributeValueByName(name, name) : name
#pragma region 模板函数 {
/** @brief 清除向量, 并视cDeleteItemFlag标志确定是否进行内部元素的删除处理
 * @param v - 目标向量
 * @param cDeleteItemFlag - 删除内部元素的标志
 * @return
 */
template<class T>
bool FlushVector(std::vector<T*>&v, bool cDeleteItemFlag = false) {
    int size = v.size();
    bool result = true;
    if (cDeleteItemFlag)
        for (int i = size - 1; i >= 0; --i) {   // 倒序的原因在于，可能有些类型在析构时，会自动从父对象的子对象列表（即本v）中移出
            T * subV = v[i];
            try {
                delete subV;
            }
            catch(QException& ex) {
                result = false;
                drError(QString("在FlushVector函数中捕获到出错信息\n\n%1\n\n请DrGraph到TemplateHeader.h中进行断点调试工作!").arg(ex.what()));
            }
        }
    v.erase(v.begin(), v.end());
    return result;
}
/** @brief 将字符串转化为指定枚举类型Tenum的值
 * @note 枚举类型Tenum需要用Q_ENUM将枚举类型注册到元对象系统中
 * @param string - 待转化的表述值的字符串内容
 * @return 指定枚举类型Tenum的值
 */
template <class Tenum>
Tenum StringToEnum(QString string) {
    QMetaEnum metaEnum = QMetaEnum::fromType<Tenum>();
    Tenum result = static_cast<Tenum>(metaEnum.keyToValue(string.toUtf8()));
    return result;
}
/** @brief 将指定枚举类型Tenum的值转化为字符串
 * @note 枚举类型Tenum需要用Q_ENUM将枚举类型注册到元对象系统中
 * @param value - 待转化的指定枚举类型Tenum的值
 * @return 指定枚举类型Tenum的值所对应的字符串
 */
template <class Tenum>
QString EnumToString(Tenum value) {
    QMetaEnum metaEnum = QMetaEnum::fromType<Tenum>();
    QString result = metaEnum.valueToKey(value);
    return result;
}
template <class T>
QString get_type_name() {
    QString name = __PRETTY_FUNCTION__;
    int pos1 = name.indexOf("T = ") + 4;
    int pos2 = name.indexOf("]");
    if(pos2 == TOption::StringPos_NotFound)
        pos2 = name.indexOf(";");
    name = name.mid(pos1, pos2 - pos1);
    return name;
}
#define TYPE_NAME(v) \
QString valueType = "UnknownType"; {\
        QString type = typeid(v).name();\
        int n = THelper::String::GetRegMatchAt_Int(type);\
        int nDigital = int(log10(n)) + 1;\
        valueType = type.mid(nDigital, n); \
}
template <class T>
QString get_class_name(T value) {
    TYPE_NAME(value);
    return valueType;
}
#pragma endregion 模板函数 }

/** @brief 级联处理类型
 */
class TCascade {
protected:
    CASCADE_SET(bool, WarningWhenNoStatusItem);
    CASCADE_SET(QString, StatusItem);
    CASCADE_SET_CODE(bool, EnableLog, if(mEnableLog) StartLog());
public:
    /** @brief 构造函数
     * @param statusItem - 工作状态项
     */
    TCascade(QString statusItem = "", bool warningWhenNoStatusItem = true);
    /** @brief 添加一条状态项
     * @param name - 状态名
     * @param value - 状态值
     * @return 本身对象，以便级联操作
     */
    TCascade *AddStatus(QString name, QString value);
    /** @brief 获取状态项值
     * @param name - 状态名
     * @param defaultValue - 缺省值
     * @return 状态项值
     */
    QString GetStatus(QString name, QString defaultValue = "");
    /** @brief 级联方式进行某项属性设置
     * @param name - 属性名
     * @param value - 属性值
     * @return 本身对象，以便级联操作
     */
    virtual TCascade *set(QString name, QVariant value);
    /** @brief 开始进行本项相关的日志记录
     */
    virtual void StartLog() {}
};
/** @brief 对话框类别
 */
// class TDialog : public TCascade {
// protected:
//     TOption FDialogType;
//     TDialog * SetDialogType(TOption value);
//     CASCADE_SET(QString, Title);            // 窗口标题
//     // CASCADE_SET(QWidget *, Parent);         // 父窗口控件

//     // CASCADE_SET(QString, Filter);                       // 文件对话框 － 过滤条件
//     // CASCADE_SET(QString, DefaultFileName);              // 文件对话框 － 缺省文件名称
//     // CASCADE_SET(QFileDialog::Options, FileOptions);     // 文件对话框 － 文件选项

//     // CASCADE_SET(QColor, DefaultColor);                          // 颜色对话框 － 缺省颜色
//     // CASCADE_SET(QColorDialog::ColorDialogOptions, ColorOptions);// 颜色对话框 － 颜色选项

//     PROPERTY_M_r(QString, Result);
// public:
//     TDialog(TOption dialogType, QString statusItem = "");
//     QVariant Choose();
// };

/** @brief 自动处理逻辑类
 */
template <class T>
class TRestore : public TCascade {
    typedef TCascade inherited;
    QString mDesc;  ///< 描述说明
    T * mAddr;
    T mOldValue;
    T mNewValue;
public:
    /**
     * @brief 枚举类型 － 自动还原处理类型
     */
    enum Type {
        Int,
        Uint,
        String,
        Bool,
        Double,
        Property,
        StringStack,		// 字符串堆栈
        Interval,
        Progress,
        RunItem,
        Moment,
        LastCall,
        TimeInspect,
        WaitResult,
        DebugTime,
        ThreshodTime,
        Canvas
    };
    TRestore(T & addr, T destValue, bool enabledLog = !DRGRAPH_FLAG_ENABLE_LOG, QString desc = "") :
        TCascade() {
        mAddr = &addr;
        mOldValue = addr;
        mAddr = destValue;
        mDesc = desc;
        addr = destValue;
        setEnableLog(enabledLog);
    }

    ~TRestore() {
        *mAddr= mOldValue;
        if(mEnableLog && mDesc.length() > 0)
            drInfo(QString("结束 %1, 恢复原值").arg(mDesc));
    }
    /** @brief 级联方式进行某项属性设置
     * @param name - 属性名
     * @param value - 属性值
     * @return 本身对象，以便级联操作
     */
    virtual TCascade *set(QString name, QVariant value) {
        inherited::set(name, value);
        return this;
    }
    virtual void StartLog() {
        QVariant value = QVariant::fromValue(mOldValue);
        QString typeName = get_type_name<T>();
        mDesc = QString("设置 [%1] 变量的值 %2 -> %3").arg(typeName)
                       .arg(QVariant::fromValue(mOldValue).toString())
                       .arg(QVariant::fromValue(mNewValue).toString());
        drInfo(QString("开始 %1").arg(mDesc));
    }
};

#define CBW_PREVENT_CHANGE_LOOP \
    if (!TApp::EnableAutoChangeValue)	\
        return;                                      \
    TRestore restoreVariableOfEnableAutoChangeValue(TApp::EnableAutoChangeValue, false);
#pragma region 全局应用 {
class TCbwFont;
class TApp {
public:
    ///< 全局变量：允许自动修改值，主要用途：避免多个控件属性修改时，导致关联控件属性事件触发，出现死循环
    static bool EnableAutoChangeValue;
    ///< 全局变量：SaveInfo时，不增加时间间隔信息，即直接输出的标志
    static bool LogWithoutTimeElapse;
    ///< 全局变量：语言
    static QString Language;
    ///< 全局变量：时钟
    static QElapsedTimer Timer;
    static QPointF DefaultPoint;
    static QPen * LastPen;
    static QBrush * LastBrush;
    static TCbwFont * LastFont;
};

#pragma endregion 全局应用 }

#endif // THELPER_H

