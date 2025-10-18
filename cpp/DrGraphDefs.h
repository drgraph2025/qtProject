#ifndef DRGRAPH_DEFS_H
#define DRGRAPH_DEFS_H

#include <QPoint>
#include <map>
#include <stdlib.h>
#include <QString>

// #if !defined(BUILD_HUSKARUI_STATIC_LIBRARY)
// #  if defined(BUILD_HUSKARUI_LIB)
// #    define DR_EXPORT Q_DECL_EXPORT
// #  else
// #    define DR_EXPORT Q_DECL_IMPORT
// #  endif
// #else
// #  define DR_EXPORT
// #endif

#define DR_EXPORT

#define ERROR_MACRO(msg) qDebug() << msg;

#define CASCADE_SET(T, M)               \
protected:  T m##M;                     \
    public:     T get##M() { return m##M; } \
    auto set##M(T value) { m##M = value; return this; }

#define CASCADE_SET_CODE(T, M, CODE)    \
protected:  T m##M;                     \
    public:     T get##M() { return m##M; } \
    auto set##M(T value) { m##M = value; CODE; return this; }

#pragma region{ 无成员的属性相关宏定义，无信号 ------------------------------------
#define PROPERTY_r(type, varName) ERROR_MACRO("PROPERTY_r > 无成员，无法直读")
#define PROPERTY_w(type, varName) ERROR_MACRO("PROPERTY_w > 无成员，无法直写")
#define PROPERTY_rw(type, varName) ERROR_MACRO("PROPERTY_rw > 无成员，无法直读直写")
#define PROPERTY_Rw(type, varName) ERROR_MACRO("PROPERTY_Rw > 无成员，无法直写")
#define PROPERTY_rW(type, varName) ERROR_MACRO("PROPERTY_rW > 无成员，无法直读")

#define PROPERTY_R(type, varName)         \
public:                                   \
    Q_PROPERTY(type varName READ get##varName) \
    virtual type get##varName() const;

#define PROPERTY_W(type, varName)               \
public:                                         \
    Q_PROPERTY(type varName WRITE set##varName) \
    virtual void set##varName(type value);

#define PROPERTY_RW(type, varName)                           \
public:                                                      \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName) \
    virtual type get##varName() const;                            \
    virtual void set##varName(type value);
#pragma endregion 无成员的属性相关宏定义，无信号 }

#pragma region{ 有成员的属性相关宏定义，无信号 ------------------------------------
#define PROPERTY_M_r(type, varName)                      \
public:                                                  \
    Q_PROPERTY(type varName READ get##varName)                \
    virtual type get##varName() const { return m##varName; }         \
protected:                                               \
    type m##varName;

#define PROPERTY_M_w(type, varName)                                \
public:                                                            \
    Q_PROPERTY(type varName WRITE set##varName)                    \
    virtual void set##varName(type value) { m##varName = value;  } \
protected:                                                         \
    type m##varName;

#define PROPERTY_M_rw(type, varName)                               \
public:                                                            \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName)  \
    virtual type get##varName() const { return m##varName; }       \
    virtual void set##varName(type value) { m##varName = value;  }  \
protected:                                                         \
    type m##varName;

#define PROPERTY_M_Rw(type, varName)                               \
public:                                                            \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName)       \
    virtual type get##varName() const;                                  \
    virtual void set##varName(type value) { m##varName = value; }  \
protected:                                                         \
    type m##varName;

#define PROPERTY_M_rW(type, varName)                         \
public:                                                      \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName) \
    virtual type get##varName() const { return m##varName; }     \
    virtual void set##varName(type value);                   \
protected:                                                   \
    type m##varName;

#define PROPERTY_M_R(type, varName)       \
public:                                   \
    Q_PROPERTY(type varName READ get##varName) \
    virtual type get##varName() const;         \
protected:                                \
    type m##varName;

#define PROPERTY_M_W(type, varName)             \
public:                                         \
    Q_PROPERTY(type varName WRITE set##varName) \
    virtual void set##varName(type value);      \
protected:                                      \
    type m##varName;

#define PROPERTY_M_RW(type, varName)                         \
public:                                                      \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName) \
    virtual type get##varName() const;                            \
    virtual void set##varName(type value);                   \
protected:                                                   \
    type m##varName;
#pragma endregion 有成员的属性相关宏定义，无信号 }

#pragma region{ 有成员的属性相关宏定义，带信号 ------------------------------------
#define PROPERTY_MS_r(type, varName)                              \
private:                                                          \
    Q_PROPERTY(type varName READ get##varName NOTIFY varName##Changed) \
public:                                                           \
    type get##varName() const { return m##varName; }                  \
    Q_SIGNAL void varName##Changed();                             \
protected:                                                   \
    type m##varName;

#define PROPERTY_MS_w(type, varName)                                    \
public:                                                                 \
    Q_PROPERTY(type varName WRITE set##varName NOTIFY varName##Changed) \
    virtual void set##varName(type value)                               \
    {                                                                   \
        m##varName = value;                                            \
        emit varName##Changed();                                        \
    }                                                                   \
protected:                                                   \
    type m##varName;                                                   \
signals:                                                                \
    void varName##Changed();                                                

#define PROPERTY_MS_rw(type, varName)                                                \
public:                                                                              \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName NOTIFY varName##Changed) \
    virtual type get##varName() const { return m##varName; }                             \
    virtual void set##varName(type value)                                            \
    {                                                                                \
        m##varName = value;                                                         \
        emit varName##Changed();                                                     \
    }                                                                                \
signals:                                                                             \
    void varName##Changed();                                                         \
                                                                                     \
private:                                                                             \
    type m##varName;

#define PROPERTY_MS_Rw(type, varName)                                                \
public:                                                                              \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName NOTIFY varName##Changed) \
    virtual type get##varName() const;                                                    \
    virtual void set##varName(type value)                                            \
    {                                                                                \
        m##varName = value;                                                         \
        emit varName##Changed();                                                     \
    }                                                                                \
signals:                                                                             \
    void varName##Changed();                                                         \
protected:                                                                           \
    type m##varName;

#define PROPERTY_MS_rW(type, varName)                                                \
public:                                                                              \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName NOTIFY varName##Changed) \
    virtual type get##varName() const { return m##varName; }                             \
    virtual void set##varName(type value);                                           \
signals:                                                                             \
    void varName##Changed();                                                         \
protected:                                                                           \
    type m##varName;

#define PROPERTY_MS_R(type, varName)                                \
public:                                                             \
    Q_PROPERTY(type varName READ get##varName NOTIFY varName##Changed)   \
    virtual type get##varName() const signals : void varName##Changed(); \
protected:                                                          \
    type m##varName;

#define PROPERTY_MS_W(type, varName)                                    \
public:                                                                 \
    Q_PROPERTY(type varName WRITE set##varName NOTIFY varName##Changed) \
    virtual void set##varName(type value);                              \
signals:                                                                \
    void varName##Changed();                                            \
protected:                                                              \
    type m##varName;

#define PROPERTY_MS_RW(type, varName)                                                \
public:                                                                              \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName NOTIFY varName##Changed) \
    virtual type get##varName() const;                                                    \
    virtual void set##varName(type value);                                           \
signals:                                                                             \
    void varName##Changed();                                                         \
protected:                                                                           \
    type m##varName;
#pragma endregion 有成员的属性相关宏定义，带信号 }

#pragma region 一般属性相关宏定义，带信号 { 
/*! 声明一般属性 */
#define DR_PROPERTY(type, get, set)                             \
private:                                                        \
    Q_PROPERTY(type get READ get WRITE set NOTIFY get##Changed) \
public:                                                         \
    type get() const { return m_##get; }                        \
    void set(const type &t)                                     \
    {                                                           \
        if (t != m_##get)                                       \
        {                                                       \
            m_##get = t;                                        \
            emit get##Changed();                                \
        }                                                       \
    }                                                           \
    Q_SIGNAL void get##Changed();                               \
                                                                \
private:                                                        \
    type m_##get;

/*! 声明指针属性 */
#define DR_PROPERTY_P(type, get, set)                           \
private:                                                        \
    Q_PROPERTY(type get READ get WRITE set NOTIFY get##Changed) \
public:                                                         \
    type get() const { return m_##get; }                        \
    void set(type t)                                            \
    {                                                           \
        if (t != m_##get)                                       \
        {                                                       \
            m_##get = t;                                        \
            emit get##Changed();                                \
        }                                                       \
    }                                                           \
    Q_SIGNAL void get##Changed();                               \
                                                                \
private:                                                        \
    type m_##get;

/*! 声明一般属性并初始化 */
#define DR_PROPERTY_INIT(type, get, set, init_value)            \
private:                                                        \
    Q_PROPERTY(type get READ get WRITE set NOTIFY get##Changed) \
public:                                                         \
    type get() const { return m_##get; }                        \
    void set(const type &t)                                     \
    {                                                           \
        if (t != m_##get)                                       \
        {                                                       \
            m_##get = t;                                        \
            emit get##Changed();                                \
        }                                                       \
    }                                                           \
    Q_SIGNAL void get##Changed();                               \
                                                                \
private:                                                        \
    type m_##get{init_value};

/*! 声明指针属性并初始化 */
#define DR_PROPERTY_P_INIT(type, get, set, init_value)          \
private:                                                        \
    Q_PROPERTY(type get READ get WRITE set NOTIFY get##Changed) \
public:                                                         \
    type get() const { return m_##get; }                        \
    void set(const type &t)                                     \
    {                                                           \
        if (t != m_##get)                                       \
        {                                                       \
            m_##get = t;                                        \
            emit get##Changed();                                \
        }                                                       \
    }                                                           \
    Q_SIGNAL void get##Changed();                               \
                                                                \
private:                                                        \
    type m_##get{init_value};

/*! 声明只读属性 */
// DR_PROPERTY_READONLY = PROPERTY_MS_r
#define DR_PROPERTY_READONLY PROPERTY_MS_r
// (type, varName)                       \
// private:                                                          \
//     Q_PROPERTY(type varName READ get##varName NOTIFY varName##Changed) \
// public:                                                           \
//     type get##varName() const { return m##varName; }                  \
//     Q_SIGNAL void varName##Changed();                             \
//                                                                   \
// private:                                                          \
//     type m##varName;
#pragma endregion 一般属性相关宏定义，带信号 }

#define ITER(items) for(auto it = items.begin(); it != items.end(); it++)
#define ITER_C(items) for(auto it = items.constBegin(); it != items.constEnd(); it++)
#define ITER_R(items) for(auto it = items.rbegin(); it != items.rend(); it++)

#pragma region 常用定义 {
typedef QPoint QRange;
typedef std::map<QString, QString> TNameValues;
typedef unsigned char BYTE;

#define PI (atan(1.0) * 4)
#define MIN(a,b)  ((a) > (b) ? (b) : (a))
#define MAX(a,b)  ((a) < (b) ? (b) : (a))
#define MAX3(a, b, c) MAX(a, MAX(b, c))
#define MIN3(a, b, c) MIN(a, MIN(b, c))
#define SIGN(x) ((x) > 0 ? 1 : (x) == 0 ? 0 : -1)

#define ID      "DrGraphID"         // 动态属性 - ID
#define BIND    "DrGraphBind"       // 动态属性 - BIND
#define COMMAND "DrGraphCommand"    // 动态属性 - COMMAND
#define TAG     "DrGraphTag"        // 动态属性 - TAG

#define DRGRAPH_CATCH_EXCEPTION catch(QException& ex) {}
#define CBW_DELETE(object) { try { if(object) delete object; } DRGRAPH_CATCH_EXCEPTION;	 object = NULL; }
// 简化 dynamic_cast, 主要用于if/while等局部判断中，类型名由变量名加Q生成           eg: if(CAST_Q(ListView, sender))
#define CAST_Q(destVar, srcVar) Q##destVar * destVar = dynamic_cast<Q##destVar *>(srcVar)
// 简化 dynamic_cast, 主要用于if/while等局部判断中，类型名由变量名加T生成           eg: if(CAST_T(Line, object))
#define CAST_T(destVar, srcVar) T##destVar * destVar = dynamic_cast<T##destVar *>(srcVar)
// 简化 dynamic_cast，主要用于将对象转化为简单整形类型值，即 类型 >>> 值            eg: CAST_Tv(long, sender)
#define CAST_Tv(T, object) static_cast<T>(reinterpret_cast<uintptr_t>(object))
// 简化 dynamic_cast，主要用于将简单整形类型值转化为对象，即 值 >>> 对象            eg: QObject * object = CAST_vT(QObject, value)
#define CAST_vT(T, value) reinterpret_cast<T *>(static_cast<uintptr_t>(value))

#define RANGE_CAST(value, min, max)  ( (value) > (max) ? (max) : (((value) < (min)) ? (min) : (value)) )
// 要特别注意：IS_IN_RANGE中三个数据的类型，尤其是当value为unsigned类型，min<0时，会出现非期望结果
#define IS_IN_RANGE(value, min, max)  ( ((value) <= (max)) && ((value) >= (min)) )

 /**
 * @brief The TOption enum - 基本选项 与 功能选项， 在使用时，不同功能之间最好不要混用
 */
enum TOption {
    KeyDown = 0x1,
    KeyUp = 0x2,
    KeyShift = 0x1,
    KeyAlt = 0x2,
    KeyControl = 0x4,

    AniFromCenter = 0x0,
    AniFromLeftTop,
    AniFromRightTop,
    AniFromRightBottom,
    AniFromLeftBottom,

    // 基本选项 － 可扩展到0x8000, 即16种基本选项
    DoInSub = 0x1,              // 操作包括子对象
    ContainMe = 0x2,            // 操作包括自己
    InIsOut = 0x2,              // 输入也是输出
    OnlyMe = 0x4,               // 只有自己 ＝＝ 清空其余对象
    ClearOther = OnlyMe,        // 清空其余对象 ＝＝ 只有自己
    AllowNull = 0x8,            // 结果中允许为空
    AutoIdent = 0x10,           // 自动缩进
    CreateWhenNoexisted = 0x20, // 不存在时创建
    Descend = 0x40,             // 倒序排序 － 若不指定，则为升序排序
    DeleteAfterRead = 0x80,     // 阅后销毁

    Warning_NoExisted = 0x10000,

    Dialog_FileNew = 0x10000,
    Dialog_FileOpen = 0x20000,
    Dialog_FileSave = 0x40000,
    Dialog_FilePrint = 0x80000,
    Dialog_Color = 0x100000,
    Dialog_Font = 0x200000,
    Dialog_Input = 0x400000,
    Dialog_MessageBox = 0x800000,

    Mask_PassColor = 0x10000,   // 色通，即基准彩色的偏差范围内通过，范围外不过
    Mask_PassGray = 0x20000,    // 灰通，即基准灰度的偏差范围内通过，范围外不过
    Mask_DiffColor = 0x40000,   // 色差，即颜色分量在偏差范围内通过，范围外不过
    Mask_DiffGray = 0x80000,    // 灰差，即灰度偏差范围内通过，范围外不过
    // Mask_ChannelRed = 0x100000, // 红色通道，即红色分量在

    Filter_InfluenceUI = 0x10000,      // 参数将影响界面
    Filter_NoLogic = 0x20000,          // 参数不会影响逻辑
    Filter_ContinueUI = 0x40000,       // 继续在上一行
    Filter_GroupBox = 0x80000,         // 强制使用GroupBox控件

    Dir_Forward  = 0x10000,     // 正向
    Dir_Backward = 0x20000,     // 反向
    Dir_BiDir    = 0x40000,     // 双向
    // 功能选项，以 功能名_选项名 进行命名，在使用时，不同功能之间最好不要混用
    Keep_Name = 0x10000,        // 替换时，保持名称不变

    First_Depth =   0x10000,    // 深度优先 － 若不指定，则为宽度优先
    First_Child =   0x20000,    // 孩子优先

    Match_Whole = 0x10000,      // 全词匹配
    Match_CaseInsensitive = 0x20000, // 大小写不敏感
    Match_Regex = 0x40000,      // 正则表达式匹配, 未指定则以文本内容方式匹配

    File_InsertPrefix = 0x10000,        // 在开头插入 file:///
    File_AutoBackup =   0x20000,        // 读后自动保存备份

    Encode_CanQuot =    0x10000,        // 文本转化为可在括号内使用的内容，如 \n -> &1;
    Encode_DirectRead = 0x20000,        // 文本转化为兼容特殊字符的内容，直读，如 &1; -> \n
    Encode_SaveXml =    0x40000,
    Encode_ReadXml =    0x80000,

    Convert_Std = 0x001,           // QString转char * - 通过std::string 进行转换
    Convert_UTF8 = 0x002,          // QString转char * - 通过 Utf8 进行转换
    Convert_Latin1 = 0x04,         // QString转char * - 通过 Latin1 进行转换

    Flag_Reverse = 0x1,
    // 转义选项
    ESCAPE_LessThan = 0x10000,          // <
    ESCAPE_GreaterThan = 0x20000,       // >
    ESCAPE_Quot = 0x40000,              // "
    ESCAPE_Quot2 = 0x40000,             // "
    ESCAPE_Quot1 = 0x80000,             // '
    ESCAPE_NewLine = 0x100000,          // \n
    ESCAPE_Tab = 0x200000,              // \t

    RECT_RightBottom = 0x10000,     // Rect以left/top/right/bottom方式表述
    RECT_WidthHeight = 0x20000,     // Rect以left/top/Width/Height方式表述

    MAT_EnsurePaint = 0x10000,      // 确保Mat图像能够正常画出，即宽为4的倍数
    MAT_SameDim = 0x20000,          // 相同维度
    MAT_SameSize = 0x40000,         // 相同尺寸
    // 字符串查找位置定义 － QT为－1、0， C＋＋ Builder 为 0、1
    StringPos_NotFound = -1,            // QString 未找到子字符串
    StringPos_First = 0,                // QString 找到子字符串在起始位置
    // 缺省无选项选择
    NoOption = 0
};
typedef unsigned int TOptions;

#define DRGRAPH_FLAG_ENABLE_LOG true    // 允许进行日志记录
#define DRGRAPH_FLAG_BI_DIR true    // 双向
#define FORMAT THelper::Format
#define FORMATn THelper::FormatN
#define Q qPrintable
// 源码位置信息
#define SOURCE_POS FORMAT("%s:%d > %s", Q(THelper::File::GetAbbrFileName(__FILE__, 1)), __LINE__, __PRETTY_FUNCTION__)
#define SOURCE_POS_LOG FORMAT("\n\t源码位置信息： %s", Q(SOURCE_POS))
// #define SOURCE_POS "File:" + __FILE__ + ", Line:" + __LINE__ + ", Function:" + Q_FUNC_INFO

// 检查选项(option)是否在期望的范围内
#define CHECK_OPTION_RANGE(value) \
int checkOptionValueInMacro = option & ~(value); \
    if(checkOptionValueInMacro != 0) \
        drWarning("传入非期望选项值" << THelper::Util::GetOptionHint(checkOptionValueInMacro));

#define DRGRAPH_FORMAT_STRING \
QString result; \
    va_list ap; \
    va_start(ap, format); \
    result = QString::vasprintf(Q(format), ap); \
    va_end(ap)
#pragma endregion 常用定义 }

#endif // DrGraphDefs.h_H
