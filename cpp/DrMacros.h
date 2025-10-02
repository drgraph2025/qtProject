#ifndef DRMACROS_H
#define DRMACROS_H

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

#define SOURCE_POS \
    "File:" + __FILE__ + ", Line:" + __LINE__ + ", Function:" + Q_FUNC_INFO
#define ERROR_MACRO(msg) qDebug() << msg;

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
    virtual void set##varName(type value) { m##varName = value; } \
protected:                                                         \
    type m##varName;

#define PROPERTY_M_rw(type, varName)                               \
public:                                                            \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName)  \
    virtual type get##varName() const { return m##varName; }       \
    virtual void set##varName(type value) { m##varName = value; }  \
protected:                                                         \
    type m##varName;

#define PROPERTY_M_Rw(type, varName)                               \
public:                                                            \
    Q_PROPERTY(type varName READ get##varName WRITE set##varName)       \
    virtual type get##varName() const;                                  \
    virtual void set##varName(type value) { m##varName = value; } \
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

#define ITER(items) for(auto it = items.begin(); it != items.end(); it++)
#define ITER_C(items) for(auto it = items.constBegin(); it != items.constEnd(); it++)
#define ITER_R(items) for(auto it = items.rbegin(); it != items.rend(); it++)
#endif // DRMACROS_H
