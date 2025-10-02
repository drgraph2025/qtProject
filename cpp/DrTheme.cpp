#include <QtCore/QFile>
#include <QtCore/QJsonArray>
#include <QtGui/QFont>
#include <QtGui/QFontDatabase>
#include <QSettings>
#include <QWindow>

#include "DrLog.h"
#include "DrTheme.h"

static const auto g_hueStep = 2;            // 色相阶梯，用于根据基础颜色的色相值计算调整后的色相值
static const auto g_saturationStep = 0.16;  // 饱和度阶梯，浅色部分，用于根据HSV颜色和索引计算饱和度值
static const auto g_saturationStep2 = 0.05; // 饱和度阶梯，深色部分，用于根据HSV颜色和索引计算饱和度值
static const auto g_brightnessStep1 = 0.05; // 亮度阶梯，浅色部分，用于根据HSV颜色值和索引计算调整后的明度值
static const auto g_brightnessStep2 = 0.15; // 亮度阶梯，深色部分，用于根据HSV颜色值和索引计算调整后的明度值
static const auto g_lightColorCount = 5;    // 浅色数量，主色上，用于基于输入的原始颜色，生成一组在色调、饱和度和明度上变化的颜色
static const auto g_darkColorCount = 4;     // 深色数量，主色下，用于基于输入的原始颜色，生成一组在色调、饱和度和明度上变化的颜色

#ifdef QT_WIDGETS_LIB
#include <QtWidgets/QWidget>
#endif // QT_WIDGETS_LIB

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
#include <QtGui/QGuiApplication>
#include <QtGui/QStyleHints>
#endif

#ifdef Q_OS_WIN
#include <Windows.h>
using DwmSetWindowAttributeFunc = HRESULT(WINAPI *)(HWND hwnd, DWORD dwAttribute, LPCVOID pvAttribute, DWORD cbAttribute);
static DwmSetWindowAttributeFunc pDwmSetWindowAttribute = nullptr;
static inline bool initializeFunctionPointers()
{
    static bool initialized = false;
    if (!initialized)
    {
        HMODULE module = LoadLibraryW(L"dwmapi.dll");
        if (module)
        {
            if (!pDwmSetWindowAttribute)
            {
                pDwmSetWindowAttribute = reinterpret_cast<DwmSetWindowAttributeFunc>(
                    GetProcAddress(module, "DwmSetWindowAttribute"));
                if (!pDwmSetWindowAttribute)
                {
                    return false;
                }
            }
            initialized = true;
        }
    }
    return initialized;
}
#else // Q_OS_LINUX
#include <QPalette>
#endif // Q_OS_WIN

#pragma region{ DrSystemThemeHelperPrivate ---------------------------------
class DrSystemThemeHelperPrivate
{ // Pimpl（Pointer to Implementation，指向实现的指针）惯用法或Opaque Pointer（不透明指针）模式
public:
    DrSystemThemeHelperPrivate(DrSystemThemeHelper *q) : q_ptr(q) {}

    Q_DECLARE_PUBLIC(DrSystemThemeHelper);

    void _updateThemeColor()
    {
        Q_Q(DrSystemThemeHelper);

        auto nowThemeColor = q->getThemeColor();
        if (nowThemeColor != m_themeColor)
        {
            m_themeColor = nowThemeColor;
            emit q->themeColorChanged(nowThemeColor);
        }
    }

    void _updateColorScheme()
    {
        Q_Q(DrSystemThemeHelper); // Q_Q(Class) Class * const q = q_func() = static_cast<Class *>(q_ptr);

        auto nowColorScheme = q->getColorScheme();
        if (nowColorScheme != m_colorScheme)
        {
            m_colorScheme = nowColorScheme;
            emit q->colorSchemeChanged(nowColorScheme);
        }
    }

    DrSystemThemeHelper *q_ptr; // qt Object/qualified class，即Qt对象或限定类
    QColor m_themeColor;
    DrSystemThemeHelper::ColorScheme m_colorScheme = DrSystemThemeHelper::ColorScheme::None; // 只有None、Dark、Light三种模式

    QBasicTimer m_timer; // 需要显式的创建和初始化工作，但需要启动（start）才能工作
#ifdef Q_OS_WIN
    QSettings m_themeColorSettings{QSettings::UserScope, "Microsoft", "Windows\\DWM"};
    QSettings m_colorSchemeSettings{QSettings::UserScope, "Microsoft", "Windows\\CurrentVersion\\Themes\\Personalize"};
#endif
};

DrSystemThemeHelper::DrSystemThemeHelper(QObject *parent)
    : QObject{parent}, d_ptr(new DrSystemThemeHelperPrivate(this))
{
    Q_D(DrSystemThemeHelper);

    d->m_themeColor = getThemeColor();
    d->m_colorScheme = getColorScheme();

    d->m_timer.start(200, this); // 将计时器与 this关联，当计时器超时时，Qt会自动调用该对象的 timerEvent() 方法

#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    // Qt 6.5及以上版本中用于监听系统主题颜色变化的连接代码，但只能检测系统深色/浅色模式切换
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, [this](Qt::ColorScheme scheme)
            { emit colorSchemeChanged(scheme == Qt::ColorScheme::Dark ? ColorScheme::Dark : ColorScheme::Light); });
#endif

#ifdef Q_OS_WIN
    initializeFunctionPointers();
#endif
}

DrSystemThemeHelper::~DrSystemThemeHelper()
{
}

QColor DrSystemThemeHelper::themeColor()
{
    Q_D(DrSystemThemeHelper);
    d->_updateThemeColor();
    return d->m_themeColor;
}

QColor DrSystemThemeHelper::getThemeColor() const
{
    Q_D(const DrSystemThemeHelper);

#ifdef Q_OS_WIN
    return QColor::fromRgb(d->m_themeColorSettings.value("ColorizationColor").toUInt());
#else
    return QPalette().color(QPalette::Highlight);
#endif
}

DrSystemThemeHelper::ColorScheme DrSystemThemeHelper::getColorScheme() const
{
    Q_D(const DrSystemThemeHelper);
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0)
    const auto scheme = QGuiApplication::styleHints()->colorScheme();
    return scheme == Qt::ColorScheme::Dark ? ColorScheme::Dark : ColorScheme::Light;
#else
#ifdef Q_OS_WIN
    /*! 0：深色 - 1：浅色 */
    return !d->m_colorSchemeSettings.value("AppsUseLightTheme").toBool() ? ColorScheme::Dark : ColorScheme::Light;
#else  // linux
    const QPalette defaultPalette;
    const auto text = defaultPalette.color(QPalette::WindowText);
    const auto window = defaultPalette.color(QPalette::Window);
    return text.lightness() > window.lightness() ? ColorScheme::Dark : ColorScheme::Light;
#endif // Q_OS_WIN
#endif // QT_VERSION
}

DrSystemThemeHelper::ColorScheme DrSystemThemeHelper::colorScheme()
{
    Q_D(DrSystemThemeHelper);
    d->_updateColorScheme();
    return d->m_colorScheme;
}

bool DrSystemThemeHelper::setWindowTitleBarMode(QWindow *window, bool isDark)
{
#ifdef Q_OS_WIN
    return bool(pDwmSetWindowAttribute ? !pDwmSetWindowAttribute(HWND(window->winId()), 20, &isDark, sizeof(BOOL)) : false);
#else
    return false;
#endif // Q_OS_WIN
}

#ifdef QT_WIDGETS_LIB
bool DrSystemThemeHelper::setWindowTitleBarMode(QWidget *window, bool isDark)
{
#ifdef Q_OS_WIN
    return bool(pDwmSetWindowAttribute ? !pDwmSetWindowAttribute(HWND(window->winId()), 20, &isDark, sizeof(BOOL)) : false);
#else
    return false;
#endif // Q_OS_WIN
}
#endif // QT_WIDGETS_LIB

void DrSystemThemeHelper::timerEvent(QTimerEvent *)
{ // 检测主题颜色（accent color）变化
    Q_D(DrSystemThemeHelper);
    d->_updateThemeColor();
#if QT_VERSION < QT_VERSION_CHECK(6, 5, 0)
    d->_updateColorScheme();
#endif
}
#pragma endregion DrSystemThemeHelper }

#pragma region{ DrSizeGenerator ---------------------------------
DrSizeGenerator::DrSizeGenerator(QObject *parent)
    : QObject{parent}
{
}

DrSizeGenerator::~DrSizeGenerator()
{
}

QList<qreal> DrSizeGenerator::generateFontSize(qreal fontSizeBase)
{ // 根据基础字体大小生成一套完整的字体尺寸体系
  // 算法为UI系统提供了一套数学上合理且实用的字体尺寸体系，确保在不同场景下都有合适的字体大小可选
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QList<qreal> fontSizes(10);
    for (int index = 0; index < 10; index++)
    {
        const auto i = index - 1;
        const auto baseSize = fontSizeBase * std::pow(M_E, i / 5.0); // 基于自然对数的指数增长公式
        const auto intSize = (i + 1) > 1 ? std::floor(baseSize) : std::ceil(baseSize);
        // Convert to even
        fontSizes[index] = std::floor(intSize / 2) * 2;
    }
    fontSizes[1] = fontSizeBase;

    return fontSizes;
#else
    QVector<qreal> fontSizes(10);

    for (int index = 0; index < 10; index++)
    {
        const auto i = index - 1;
        const auto baseSize = fontSizeBase * std::pow(M_E, i / 5.0);
        const auto intSize = (i + 1) > 1 ? std::floor(baseSize) : std::ceil(baseSize);
        // Convert to even
        fontSizes[index] = std::floor(intSize / 2) * 2;
    }
    fontSizes[1] = fontSizeBase;

    return fontSizes.toList();
#endif
}

QList<qreal> DrSizeGenerator::generateFontLineHeight(qreal fontSizeBase)
{
    QList<qreal> fontLineHeights = generateFontSize(fontSizeBase);
    for (int index = 0; index < 10; index++)
    {
        auto fontSize = fontLineHeights[index];
        fontLineHeights[index] = (fontSize + 8) / fontSize;
    }

    return fontLineHeights;
}
#pragma endregion DrSizeGenerator }

#pragma region{ DrRadiusGenerator ---------------------------------
DrRadiusGenerator::DrRadiusGenerator(QObject *parent)
    : QObject{parent}
{
}

DrRadiusGenerator::~DrRadiusGenerator()
{
}

QList<int> DrRadiusGenerator::generateRadius(int radiusBase)
{ // 根据一个基础圆角半径值 (radiusBase)，生成5种不同用途的圆角半径值，形成一个完整的圆角体系
    // radiusBase - 基础圆角半径
    // radiusLG - 大尺寸圆角半径
    // radiusSM - 小尺寸圆角半径
    // radiusXS - 超小尺寸圆角半径
    // radiusOuter - 外层圆角半径
    auto radiusLG = radiusBase;
    auto radiusSM = radiusBase;
    auto radiusXS = radiusBase;
    auto radiusOuter = radiusBase;

    // radiusLG
    if (radiusBase < 6 && radiusBase >= 5)
    {
        radiusLG = radiusBase + 1;
    }
    else if (radiusBase < 16 && radiusBase >= 6)
    {
        radiusLG = radiusBase + 2;
    }
    else if (radiusBase >= 16)
    {
        radiusLG = 16;
    }

    // radiusSM
    if (radiusBase < 7 && radiusBase >= 5)
    {
        radiusSM = 4;
    }
    else if (radiusBase < 8 && radiusBase >= 7)
    {
        radiusSM = 5;
    }
    else if (radiusBase < 14 && radiusBase >= 8)
    {
        radiusSM = 6;
    }
    else if (radiusBase < 16 && radiusBase >= 14)
    {
        radiusSM = 7;
    }
    else if (radiusBase >= 16)
    {
        radiusSM = 8;
    }

    // radiusXS
    if (radiusBase < 6 && radiusBase >= 2)
    {
        radiusXS = 1;
    }
    else if (radiusBase >= 6)
    {
        radiusXS = 2;
    }

    // radiusOuter
    if (radiusBase > 4 && radiusBase < 8)
    {
        radiusOuter = 4;
    }
    else if (radiusBase >= 8)
    {
        radiusOuter = 6;
    }

    return {
        radiusBase,
        radiusLG,
        radiusSM,
        radiusXS,
        radiusOuter};
}
#pragma endregion DrRadiusGenerator }

#pragma region{ DrColorGenerator ---------------------------------

/**
 * @brief 根据指定比例混合两种颜色
 *
 * 该函数通过线性插值的方式将两个RGB颜色按照指定比例进行混合。
 * 混合比例为amount:100-amout，其中amount表示第二个颜色所占的百分比。
 *
 * @param rgb1 第一个颜色，作为混合的起始颜色
 * @param rgb2 第二个颜色，作为混合的目标颜色
 * @param amount 混合比例，取值范围0-100，表示rgb2在混合颜色中所占的百分比
 * @return QColor 混合后的颜色结果
 */
static QColor mix(const QColor &rgb1, const QColor &rgb2, int amount)
{ // 根据指定比例混合两种颜色
    qreal p = qreal(amount) / 100.0;
    const QColor rgb = QColor::fromRgbF(
        (rgb2.redF() - rgb1.redF()) * p + rgb1.redF(),
        (rgb2.greenF() - rgb1.greenF()) * p + rgb1.greenF(),
        (rgb2.blueF() - rgb1.blueF()) * p + rgb1.blueF());
    return rgb;
}
/**
 * @brief 根据基础颜色的色相值计算调整后的色相值
 *
 * 该函数根据给定的HSV颜色和索引值，计算出调整后的色相值。
 * 调整规则根据色相范围不同而不同：对于色相在60-240度范围内的颜色，
 * 向一个方向调整；对于其他色相范围的颜色，向相反方向调整。
 *
 * @param hsv 基础的HSV颜色对象，用于获取原始色相值
 * @param i 调整索引，影响调整幅度的倍数
 * @param light 是否为浅色模式，默认为false
 * @return qreal 调整后的色相值，范围在[0, 360)之间
 */
static qreal getHue(const QColor &hsv, int i, bool light = false)
{
    qreal hue;
    // 根据色相不同，色相转向不同
    if (std::round(hsv.hsvHue()) >= 60 && std::round(hsv.hsvHue()) <= 240)
    {
        hue = light ? hsv.hsvHue() - g_hueStep * i : hsv.hsvHue() + g_hueStep * i;
    }
    else
    {
        hue = light ? hsv.hsvHue() + g_hueStep * i : hsv.hsvHue() - g_hueStep * i;
    }

    // 确保色相值在有效范围内[0, 360)
    if (hue < 0)
    {
        hue += 360;
    }
    else if (hue >= 360)
    {
        hue -= 360;
    }

    return hue;
}
/**
 * @brief 根据HSV颜色和索引计算饱和度值
 *
 * 该函数用于计算颜色系列中某个特定位置的饱和度值。对于灰色颜色保持不变，
 * 对于其他颜色根据是否为浅色模式以及索引位置来调整饱和度。
 *
 * @param hsv 输入的HSV颜色对象
 * @param i 索引值，用于计算饱和度调整的步长
 * @param light 是否为浅色模式，默认为false
 * @return qreal 计算得到的饱和度值，范围在0.06到1之间
 */
static qreal getSaturation(const QColor &hsv, int i, bool light = false)
{
    // 灰色颜色不改变饱和度
    if (hsv.hsvHue() == 0 && hsv.hsvSaturation() == 0)
    {
        return hsv.hsvSaturation();
    }

    qreal saturation;
    if (light)
    {
        // 浅色模式下，饱和度随着索引增加而递减
        saturation = hsv.hsvSaturationF() - g_saturationStep * i;
    }
    else if (i == g_darkColorCount)
    {
        // 深色模式下，当索引等于深色计数时，饱和度增加一个步长
        saturation = hsv.hsvSaturationF() + g_saturationStep;
    }
    else
    {
        // 深色模式下，饱和度随着索引增加而递增
        saturation = hsv.hsvSaturationF() + g_saturationStep2 * i;
    }
    // 饱和度边界值修正，确保不超过有效范围
    if (saturation > 1)
    {
        saturation = 1;
    }
    // 第一格的饱和度限制在0.06-0.1之间，避免过高的饱和度
    if (light && i == g_lightColorCount && saturation > 0.1)
    {
        saturation = 0.1;
    }
    if (saturation < 0.06)
    {
        saturation = 0.06;
    }

    return saturation;
}
/**
 * @brief 根据HSV颜色值和索引计算调整后的明度值
 *
 * 该函数根据给定的HSV颜色值，通过索引值调整明度，
 * 可以选择增加或减少明度值来生成不同亮度的颜色变体
 *
 * @param hsv 原始HSV颜色值，用于获取基础明度
 * @param i 索引值，用于计算明度调整的幅度
 * @param light 是否为亮色模式，true时增加明度，false时减少明度
 * @return 调整后的明度值，范围在0到1之间
 */
static qreal getValue(const QColor &hsv, int i, bool light = false)
{
    qreal value;
    // 根据light参数选择明度调整方向
    if (light)
    {
        value = hsv.valueF() + g_brightnessStep1 * i;
    }
    else
    {
        value = hsv.valueF() - g_brightnessStep2 * i;
    }
    // 确保明度值不超过最大值1
    if (value > 1)
    {
        value = 1;
    }

    return value;
}

DrColorGenerator::DrColorGenerator(QObject *parent)
    : QObject{parent}
{
}

DrColorGenerator::~DrColorGenerator()
{
}

QColor DrColorGenerator::reverseColor(const QColor &color)
{
    return QColor(255 - color.red(), 255 - color.green(), 255 - color.blue(), color.alpha());
}

QColor DrColorGenerator::presetToColor(const QString &color)
{
    using PresetTableType = QHash<QString, QColor>;
    static PresetTableType g_presetTable{
        {QString("Preset_Red"), QColor(0xF5222D)},
        {QString("Preset_Volcano"), QColor(0xFA541C)},
        {QString("Preset_Orange"), QColor(0xFA8C16)},
        {QString("Preset_Gold"), QColor(0xFAAD14)},
        {QString("Preset_Yellow"), QColor(0xFADB14)},
        {QString("Preset_Lime"), QColor(0xA0D911)},
        {QString("Preset_Green"), QColor(0x52C41A)},
        {QString("Preset_Cyan"), QColor(0x13C2C2)},
        {QString("Preset_Blue"), QColor(0x1677FF)},
        {QString("Preset_Geekblue"), QColor(0x2F54EB)},
        {QString("Preset_Purple"), QColor(0x722ED1)},
        {QString("Preset_Magenta"), QColor(0xEB2F96)},
        {QString("Preset_Grey"), QColor(0x666666)}};

    if (g_presetTable.contains(color))
        return g_presetTable[color];
    else
        return QColor(QColor::Invalid);
}

QColor DrColorGenerator::presetToColor(DrColorGenerator::Preset color)
{ // 将预设颜色枚举转换为对应的QColor对象
    using PresetTableType = QHash<DrColorGenerator::Preset, QColor>;
    static PresetTableType g_presetTable{
        {DrColorGenerator::Preset::Preset_Red, QColor(0xF5222D)},
        {DrColorGenerator::Preset::Preset_Volcano, QColor(0xFA541C)},
        {DrColorGenerator::Preset::Preset_Orange, QColor(0xFA8C16)},
        {DrColorGenerator::Preset::Preset_Gold, QColor(0xFAAD14)},
        {DrColorGenerator::Preset::Preset_Yellow, QColor(0xFADB14)},
        {DrColorGenerator::Preset::Preset_Lime, QColor(0xA0D911)},
        {DrColorGenerator::Preset::Preset_Green, QColor(0x52C41A)},
        {DrColorGenerator::Preset::Preset_Cyan, QColor(0x13C2C2)},
        {DrColorGenerator::Preset::Preset_Blue, QColor(0x1677FF)},
        {DrColorGenerator::Preset::Preset_Geekblue, QColor(0x2F54EB)},
        {DrColorGenerator::Preset::Preset_Purple, QColor(0x722ED1)},
        {DrColorGenerator::Preset::Preset_Magenta, QColor(0xEB2F96)},
        {DrColorGenerator::Preset::Preset_Grey, QColor(0x666666)}};

    if (g_presetTable.contains(color))
        return g_presetTable[color];
    else
        return QColor(QColor::Invalid);
}

QList<QColor> DrColorGenerator::generate(DrColorGenerator::Preset color, bool light, const QColor &background)
{
    return generate(presetToColor(color), light, background);
}
/**
 * @brief 根据给定的颜色生成一系列相关颜色，用于亮色或暗色主题。
 *
 * 该函数会基于输入的原始颜色，生成一组在色调、饱和度和明度上变化的颜色。
 * 首先生成较亮的颜色（light colors），然后是原始颜色，最后是较暗的颜色（dark colors）。
 * 如果指定为暗色主题，则会对这些颜色进行进一步处理以适配暗色背景。
 *
 * @param color 原始颜色，作为生成其他颜色的基础。
 * @param light 指示是否为亮色主题。若为 false，则会使用背景色混合生成适合暗色主题的颜色。
 * @param background 背景色，在暗色主题中用于混合生成最终颜色。如果无效，则使用默认暗色 (0x141414)。
 * @return 返回生成的颜色列表，顺序根据主题类型可能不同。
 */
QList<QColor> DrColorGenerator::generate(const QColor &color, bool light, const QColor &background)
{
    QList<QColor> patterns;
    const auto hsv = color.toHsv();
    // 生成较亮的一组颜色
    for (auto i = g_lightColorCount; i > 0; i -= 1)
    {
        const auto colorString = QColor::fromHsvF(getHue(hsv, i, true) / 360.0,
                                                  getSaturation(hsv, i, true),
                                                  std::max(getValue(hsv, i, true), 0.))
                                     .name();
        patterns.append(colorString);
    }
    // 添加原始颜色
    patterns.append(color.name());

    // 生成较暗的一组颜色
    for (auto i = 1; i <= g_darkColorCount; i += 1)
    {
        const auto colorString = QColor::fromHsvF(getHue(hsv, i) / 360.0,
                                                  getSaturation(hsv, i),
                                                  std::max(getValue(hsv, i), 0.))
                                     .name();
        patterns.append(colorString);
    }

    // 处理暗色主题情况：使用预定义索引与混合比例生成适配暗色背景的颜色
    if (!light)
    {
        static const std::list<std::tuple<int, int>> g_darkColorMap = {
            std::make_tuple(7, 15),
            std::make_tuple(6, 25),
            std::make_tuple(5, 30),
            std::make_tuple(5, 45),
            std::make_tuple(5, 65),
            std::make_tuple(5, 85),
            std::make_tuple(4, 90),
            std::make_tuple(3, 95),
            std::make_tuple(2, 97),
            std::make_tuple(1, 98)};
        QList<QColor> darkColorString;
        std::for_each(g_darkColorMap.begin(), g_darkColorMap.end(), [&patterns, &darkColorString, background](const std::tuple<int, qreal> &value)
                      {
            const auto [index, amount] = value;
            darkColorString.append(mix(background.isValid() ? background : QColor(0x141414), patterns[index], amount)); });
        return darkColorString;
    }

    return patterns;
}
#pragma endregion DrColorGenerator }

#pragma region{ DrThemeFunctions ---------------------------------------
DrThemeFunctions::DrThemeFunctions(QObject *parent)
    : QObject{parent}
{
}

DrThemeFunctions *DrThemeFunctions::instance()
{
    static DrThemeFunctions *ins = new DrThemeFunctions;
    return ins;
}

DrThemeFunctions *DrThemeFunctions::create(QQmlEngine *, QJSEngine *)
{
    return instance();
}

QList<QColor> DrThemeFunctions::genColor(int preset, bool light, const QColor &background)
{
    return DrColorGenerator::generate(DrColorGenerator::Preset(preset), light, background);
}

QList<QColor> DrThemeFunctions::genColor(const QColor &color, bool light, const QColor &background)
{
    return DrColorGenerator::generate(color, light, background);
}

QList<QString> DrThemeFunctions::genColorString(const QColor &color, bool light, const QColor &background)
{
    QList<QString> result;
    const auto listColor = DrColorGenerator::generate(color, light, background);
    for (const auto &color : listColor)
        result.append(color.name());

    return result;
}

QList<qreal> DrThemeFunctions::genFontSize(qreal fontSizeBase)
{
    return DrSizeGenerator::generateFontSize(fontSizeBase);
}

QList<qreal> DrThemeFunctions::genFontLineHeight(qreal fontSizeBase)
{
    return DrSizeGenerator::generateFontLineHeight(fontSizeBase);
}

QList<int> DrThemeFunctions::genRadius(int radiusBase)
{
    return DrRadiusGenerator::generateRadius(radiusBase);
}

QString DrThemeFunctions::genFontFamily(const QString &familyBase)
{
    const auto families = familyBase.split(',');
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    const auto database = QFontDatabase::families();
#else
    const auto database = QFontDatabase().families();
#endif
    for (auto family : families)
    {
        auto normalize = family.remove('\'').remove('\"').trimmed();
        if (database.contains(normalize))
        {
            return normalize.trimmed();
        }
    }
    return database.first();
}

QColor DrThemeFunctions::darker(const QColor &color, int factor)
{
    return color.darker(factor);
}

QColor DrThemeFunctions::lighter(const QColor &color, int factor)
{
    return color.lighter(factor);
}

QColor DrThemeFunctions::alpha(const QColor &color, qreal alpha)
{
    return QColor(color.red(), color.green(), color.blue(), alpha * 255);
}

QColor DrThemeFunctions::onBackground(const QColor &color, const QColor &background)
{
    const auto fg = color.toRgb();
    const auto bg = background.toRgb();
    const auto alpha = fg.alphaF() + bg.alphaF() * (1 - fg.alphaF());

    return QColor::fromRgbF(
        fg.redF() * fg.alphaF() + bg.redF() * bg.alphaF() * (1 - fg.alphaF()) / alpha,
        fg.greenF() * fg.alphaF() + bg.greenF() * bg.alphaF() * (1 - fg.alphaF()) / alpha,
        fg.blueF() * fg.alphaF() + bg.blueF() * bg.alphaF() * (1 - fg.alphaF()) / alpha,
        alpha);
}

qreal DrThemeFunctions::multiply(qreal num1, qreal num2)
{
    return num1 * num2;
}
#pragma endregion DrThemeFunctions }

#pragma region{ DrTheme -------------------------------------------------
/*!
 * \brief 解析表达式字符串，根据函数名调用对应的处理逻辑，并将结果存入输出映射中
 *
 * 该函数用于解析形如 "$funcName(args)" 的表达式，根据函数名查找对应的处理函数，
 * 并将处理结果以键值对的形式存入 \a out 映射中。支持多种主题相关的函数，如颜色、字体、半径等生成函数。
 *
 * \param out 用于存储解析结果的键值对映射，键为生成的 token 名称，值为对应的 QVariant 数据
 * \param tokenName 当前处理的 token 名称，用于生成输出键名
 * \param expr 待解析的表达式字符串，格式应为 "$funcName(args)"
 */
void DrThemePrivate::parse$(QMap<QString, QVariant> &out, const QString &tokenName, const QString &expr)
{
    Q_Q(DrTheme);
    // 全局函数名到枚举值的映射表
    static QHash<QString, Function> g_funcTable{
        {"genColor", Function::GenColor},
        {"genFontFamily", Function::GenFontFamily},
        {"genFontSize", Function::GenFontSize},
        {"genFontLineHeight", Function::GenFontLineHeight},
        {"genRadius", Function::GenRadius},
        {"darker", Function::Darker},
        {"lighter", Function::Lighter},
        {"alpha", Function::Alpha},
        {"onBackground", Function::OnBackground},
        {"multiply", Function::Multiply}};
    // 匹配函数名的正则表达式：捕获 $ 后面的函数名部分
    static QRegularExpression g_funcRegex("\\$([^)]+)\\(");
    // 匹配参数部分的正则表达式：捕获括号内的参数内容
    static QRegularExpression g_argsRegex("\\(([^)]+)\\)");
    // 提取函数名和参数
    QRegularExpressionMatch funcMatch = g_funcRegex.match(expr);
    QRegularExpressionMatch argsMatch = g_argsRegex.match(expr);
    if (funcMatch.hasMatch())
    {
        QString func = funcMatch.captured(1);
        QString args = argsMatch.captured(1);
        // 检查函数名是否存在于函数表中
        if (g_funcTable.contains(func))
        {
            // 根据函数名对应的枚举值执行不同的处理逻辑
            switch (g_funcTable[func])
            {
            case Function::GenColor:
            {
                QColor color = colorFromIndexTable(args);
                if (color.isValid())
                { // 生成颜色序列：根据输入颜色生成一系列颜色值
                    auto colorBgBase = m_indexTokenTable["colorBgBase"].value<QColor>();
                    auto colors = DrThemeFunctions::genColor(color, !q->isDark(), colorBgBase);
                    if (q->isDark())
                    {
                        /*! 暗黑模式需要后移并翻转色表 */
                        colors.append(colors[0]);
                        std::reverse(colors.begin(), colors.end());
                    }
                    for (int i = 0; i < colors.length(); i++)
                    {
                        auto genColor = colors.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genColor;
                    }
                }
                else
                {
                    qDebug() << QString("func genColor() invalid color:(%1)").arg(args);
                }
            }
            break;
            case Function::GenFontFamily:
            { // 设置基础字体族
                out["fontFamilyBase"] = DrThemeFunctions::genFontFamily(args.trimmed());
            }
            break;
            case Function::GenFontSize:
            {
                // 生成字体大小序列：基于基础字体大小生成多个等级的字体大小
                bool ok = false;
                auto base = args.toDouble(&ok);
                if (ok)
                {
                    const auto fontSizes = DrThemeFunctions::genFontSize(base);
                    for (int i = 0; i < fontSizes.length(); i++)
                    {
                        auto genFontSize = fontSizes.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genFontSize;
                    }
                }
                else
                {
                    qDebug() << QString("func genFontSize() invalid size:(%1)").arg(args);
                }
            }
            break;
            case Function::GenFontLineHeight:
            {
                // 生成行高序列：基于基础行高生成多个等级的行高值
                bool ok = false;
                auto base = args.toDouble(&ok);
                if (ok)
                {
                    const auto fontLineHeights = DrThemeFunctions::genFontLineHeight(base);
                    for (int i = 0; i < fontLineHeights.length(); i++)
                    {
                        auto genFontLineHeight = fontLineHeights.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genFontLineHeight;
                    }
                }
                else
                {
                    qDebug() << QString("func genFontLineHeight() invalid size:(%1)").arg(args);
                }
            }
            break;
            case Function::GenRadius:
            {
                // 生成圆角半径序列：基于基础半径生成多个等级的圆角值
                bool ok = false;
                auto base = args.toInt(&ok);
                if (ok)
                {
                    const auto radius = DrThemeFunctions::genRadius(base);
                    for (int i = 0; i < radius.length(); i++)
                    {
                        auto genRadius = radius.at(i);
                        auto key = tokenName + "-" + QString::number(i + 1);
                        out[key] = genRadius;
                    }
                }
                else
                {
                    qDebug() << QString("func genRadius() invalid size:(%1)").arg(args);
                }
            }
            break;
            case Function::Darker:
            {
                // 颜色加深处理：支持 1 个或 2 个参数
                auto argList = args.split(',');
                if (argList.length() == 1)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = DrThemeFunctions::darker(arg1);
                }
                else if (argList.length() == 2)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = DrThemeFunctions::darker(arg1, arg2);
                }
                else
                {
                    qDebug() << QString("func darker() only accepts 1/2 parameters:(%1)").arg(args);
                }
            }
            break;
            case Function::Lighter:
            {
                // 颜色变浅处理：支持 1 个或 2 个参数
                auto argList = args.split(',');
                if (argList.length() == 1)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = DrThemeFunctions::lighter(arg1);
                }
                else if (argList.length() == 2)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = DrThemeFunctions::lighter(arg1, arg2);
                }
                else
                {
                    qDebug() << QString("func lighter() only accepts 1/2 parameters:(%1)").arg(args);
                }
            }
            break;
            case Function::Alpha:
            {
                // 设置颜色透明度：支持 1 个或 2 个参数
                auto argList = args.split(',');
                if (argList.length() == 1)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    out[tokenName] = DrThemeFunctions::alpha(arg1);
                }
                else if (argList.length() == 2)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0));
                    auto arg2 = numberFromIndexTable(argList.at(1));
                    out[tokenName] = DrThemeFunctions::alpha(arg1, arg2);
                }
                else
                {
                    qDebug() << QString("func alpha() only accepts 1/2 parameters:(%1)").arg(args);
                }
            }
            break;
            case Function::OnBackground:
            {
                // 计算前景色在背景色上的显示效果：需要两个颜色参数
                auto argList = args.split(',');
                if (argList.length() == 2)
                {
                    auto arg1 = colorFromIndexTable(argList.at(0).trimmed());
                    auto arg2 = colorFromIndexTable(argList.at(1).trimmed());
                    out[tokenName] = DrThemeFunctions::onBackground(arg1, arg2);
                }
                else
                {
                    qDebug() << QString("func onBackground() only accepts 2 parameters:(%1)").arg(args);
                }
            }
            break;
            case Function::Multiply:
            {
                // 数值相乘：需要两个数值参数
                auto argList = args.split(',');
                if (argList.length() == 2)
                {
                    auto arg1 = numberFromIndexTable(argList.at(0).trimmed());
                    auto arg2 = numberFromIndexTable(argList.at(1).trimmed());
                    out[tokenName] = DrThemeFunctions::multiply(arg1, arg2);
                }
                else
                {
                    qDebug() << QString("func multiply() only accepts 2 parameters:(%1)").arg(args);
                }
            }
            break;
            default:
                break;
            }
        }
        else
        {
            qDebug() << "Unknown func name:" << func;
        }
    }
    else
    {
        qDebug() << "Unknown expr:" << expr;
    }
}
/**
 * @brief 从索引表中获取颜色值
 * @param tokenName 颜色令牌名称，可以是直接颜色值、索引引用(@开头)或预设颜色(#Preset_开头)
 * @return 返回对应的颜色值，如果获取失败则返回无效颜色
 */
QColor DrThemePrivate::colorFromIndexTable(const QString &tokenName)
{
    QColor color;
    auto refTokenName = tokenName;

    // 处理索引引用类型的颜色令牌(@开头)
    if (refTokenName.startsWith('@'))
    {
        refTokenName = tokenName.mid(1);
        if (m_indexTokenTable.contains(refTokenName))
        {
            auto v = m_indexTokenTable[refTokenName];
            color = v.value<QColor>();
            if (!color.isValid())
            {
                qDebug() << QString("Token toColor faild:(%1)").arg(tokenName);
            }
        }
        else
        {
            qDebug() << QString("Index Token(%1) not found!").arg(refTokenName);
        }
    }
    else
    {
        // 按颜色处理
        color = QColor(tokenName);
        // 从预置颜色中获取
        if (tokenName.startsWith("#Preset_"))
            color = DrColorGenerator::presetToColor(tokenName.mid(1));
        if (!color.isValid())
        {
            qDebug() << QString("Token toColor faild:(%1)").arg(tokenName);
        }
    }

    return color;
}
/**
 * @brief 从索引表中获取数值
 *
 * 该函数根据传入的token名称，从索引表中查找对应的数值。
 * 如果token名称以'@'开头，则去掉'@'后在索引表中查找；
 * 否则直接将token名称转换为数值。
 *
 * @param tokenName token名称，可能以'@'开头表示索引表中的引用
 * @return 返回找到的数值，如果转换失败或未找到则返回0
 */
qreal DrThemePrivate::numberFromIndexTable(const QString &tokenName)
{
    qreal number = 0;
    auto refTokenName = tokenName;
    // 处理以@开头的索引表引用
    if (refTokenName.startsWith('@'))
    {
        refTokenName = tokenName.mid(1);
        if (m_indexTokenTable.contains(refTokenName))
        {
            auto value = m_indexTokenTable[refTokenName];
            auto ok = false;
            number = value.toDouble(&ok);
            if (!ok)
            {
                qDebug() << QString("Token toDouble faild:(%1)").arg(refTokenName);
            }
        }
        else
        {
            qDebug() << QString("Index Token(%1) not found!").arg(refTokenName);
        }
    }
    else
    {
        // 直接将token名称转换为数值
        auto ok = false;
        number = tokenName.toDouble(&ok);
        if (!ok)
        {
            qDebug() << QString("Token toDouble faild:(%1)").arg(tokenName);
        }
    }

    return number;
}
/**
 * @brief 解析索引表达式，根据表达式前缀进行不同处理
 * @param tokenName 令牌名称，用于在索引令牌表中存储解析结果
 * @param expr 表达式字符串，根据前缀字符进行不同解析处理
 *
 * 该函数根据表达式前缀字符进行不同处理：
 * - '@'前缀：引用其他令牌的值
 * - '$'前缀：调用parse$函数进行特殊处理
 * - '#'前缀：按颜色值处理，支持预置颜色
 * - 其他情况：按普通字符串处理
 */
void DrThemePrivate::parseIndexExpr(const QString &tokenName, const QString &expr)
{
    if (expr.startsWith('@'))
    { // 处理引用类型的表达式，复制被引用令牌的值
        auto refTokenName = expr.mid(1);
        if (m_indexTokenTable.contains(refTokenName))
            m_indexTokenTable[tokenName] = QVariant(m_indexTokenTable[refTokenName]);
        else
        {
            qDebug() << QString("Token(%1):Ref(%2) not found!").arg(expr, refTokenName);
        }
    }
    else if (expr.startsWith('$'))
    { // 处理$开头的特殊表达式
        parse$(m_indexTokenTable, tokenName, expr);
    }
    else if (expr.startsWith('#'))
    {
        // 按颜色处理
        auto color = QColor(expr);
        // 从预置颜色中获取
        if (expr.startsWith("Preset_"))
            color = DrColorGenerator::presetToColor(expr.mid(1));
        if (!color.isValid())
            qDebug() << "Unknown color:" << expr;
        m_indexTokenTable[tokenName] = color;
    }
    else
    {
        // 按字符串处理
        m_indexTokenTable[tokenName] = expr;
    }
}
/**
 * @brief 解析组件表达式，根据表达式前缀进行不同处理
 * @param tokenMapPtr 指向存储解析结果的QVariantMap的指针
 * @param tokenName 当前处理的token名称
 * @param expr 需要解析的表达式字符串
 *
 * 该函数根据表达式的前缀字符进行不同的解析处理：
 * - '@'前缀：引用其他token的值
 * - '$'前缀：调用parse$函数进行特殊处理
 * - '#'前缀：解析为颜色值
 * - 其他：作为普通字符串处理
 */
void DrThemePrivate::parseComponentExpr(QVariantMap *tokenMapPtr, const QString &tokenName, const QString &expr)
{
    if (expr.startsWith('@'))
    { // 处理引用类型的表达式，获取被引用的token值
        auto refTokenName = expr.mid(1);
        if (m_indexTokenTable.contains(refTokenName))
        {
            tokenMapPtr->insert(tokenName, m_indexTokenTable[refTokenName]);
        }
        else
        {
            qDebug() << QString("Component: Token(%1):Ref(%2) not found!").arg(tokenName, refTokenName);
        }
    }
    else if (expr.startsWith('$'))
    { // 处理特殊函数调用类型的表达式
        parse$(*tokenMapPtr, tokenName, expr);
    }
    else if (expr.startsWith('#'))
    {
        // 解析颜色表达式
        auto color = QColor(expr);
        // 处理预置颜色名称
        if (expr.startsWith("Preset_"))
            color = DrColorGenerator::presetToColor(expr.mid(1));
        if (!color.isValid())
            qDebug() << QString("Component [%1]: Unknown color:") << expr;
        tokenMapPtr->insert(tokenName, color);
    }
    else
    { // 普通字符串表达式处理
        tokenMapPtr->insert(tokenName, expr);
    }
}
void DrThemePrivate::reloadSkin()
{
    Q_Q(DrTheme);
    q->mColor.clear();
    q->mFont.clear();
    q->mAnimation.clear();

    // m_indexTokenTable[tokenName] = color;
    auto __color__ = m_skinObject["color"].toObject();
    auto __font__ = m_skinObject["font"].toObject();
    auto __animation__ = m_skinObject["animation"].toObject();

    ITER_C(__color__)
    {
        QString str = it.value().toString();
        if (str.contains("//"))
            str = str.split("//")[0].trimmed();
        q->mColor[it.key()] = QColor(str);
    }
    ITER_C(__font__)
        q->mFont[it.key()] = it.value().toVariant();    
}
/*!
 * \brief 重新加载索引主题配置，解析并应用颜色和样式设置。
 *
 * 该函数用于重新加载当前主题的索引配置文件（index.json）中的各项设置，
 * 包括基础颜色、变量表达式、样式规则以及组件默认主题等，并根据当前是否为暗黑模式
 * 应用对应的颜色配置。完成后会发出 PrimaryChanged 信号通知更新。
 *
 * \note 该函数不接受参数，也不返回值。
 */
void DrThemePrivate::reloadIndexTheme()
{
    reloadSkin();
    Q_Q(DrTheme);

    // 清空旧的主题表和主颜色表
    m_indexTokenTable.clear();
    q->mPrimary.clear();
    // 获取 __init__ 配置项及其子项 __base__
    auto __init__ = m_indexObject["__init__"].toObject();
    auto __base__ = __init__["__base__"].toObject();
    // 提取基础文本颜色和背景色配置字符串，并按 "|" 分割
    auto colorTextBase = __base__["colorTextBase"].toString();
    auto colorBgBase = __base__["colorBgBase"].toString();
    auto colorTextBaseList = colorTextBase.split("|");
    auto colorBgBaseList = colorBgBase.split("|");
    // 断言检查颜色格式是否正确（必须是 light:color|dark:color 格式）
    Q_ASSERT_X(colorTextBaseList.size() == 2, "DrThemePrivate::reloadIndexTheme",
               QString("colorTextBase(%1) Must be in light:color|dark:color format").arg(colorTextBase).toStdString().c_str());
    Q_ASSERT_X(colorBgBaseList.size() == 2, "DrThemePrivate::reloadIndexTheme ",
               QString("colorBgBase(%1) Must be in light:color|dark:color format").arg(colorBgBase).toStdString().c_str());

    // 根据当前是否为暗黑模式选择对应的颜色值存入索引表
    m_indexTokenTable["colorTextBase"] = q->isDark() ? colorTextBaseList.at(1) : colorTextBaseList.at(0);
    m_indexTokenTable["colorBgBase"] = q->isDark() ? colorBgBaseList.at(1) : colorBgBaseList.at(0);

    // 解析 __vars__ 中定义的变量表达式
    auto __vars__ = __init__["__vars__"].toObject();
    for (auto it = __vars__.constBegin(); it != __vars__.constEnd(); it++)
    {
        auto expr = it.value().toString().simplified();
        parseIndexExpr(it.key(), expr);
    }

    /*! Index.json<__style__> => Primary */
    // 解析 __style__ 中定义的样式表达式
    auto __style__ = m_indexObject["__style__"].toObject();
    for (auto it = __style__.constBegin(); it != __style__.constEnd(); it++)
    {
        auto expr = it.value().toString().simplified();
        parseIndexExpr(it.key(), expr);
    }
    // 将解析后的索引表内容复制到主颜色表中
    for (auto it = m_indexTokenTable.constBegin(); it != m_indexTokenTable.constEnd(); it++)
        q->mPrimary[it.key()] = it.value();

    // for (auto it = m_indexTokenTable.constBegin(); it != m_indexTokenTable.constEnd(); it++)
    // {
    //     q->m_SkinColor[it.key()] = QColor(255, 0, 0);
    // }
    // drInfo(m_indexTokenTable);
    // qDebug() << "DrTheme reloaded....";
    // 发出 PrimaryChanged 信号表示主颜色表已更新
    emit q->PrimaryChanged();
    // 注册组件默认主题
    auto __component__ = m_indexObject["__component__"].toObject();
    for (auto it = __component__.constBegin(); it != __component__.constEnd(); it++)
    {
        registerDefaultComponentTheme(it.key(), it.value().toString());
    }
}
/**
 * @brief 重新加载组件主题
 *
 * 该函数遍历传入的主题数据映射表，为每个主题对象中的组件重新加载对应的样式文件。
 *
 * @param dataMap 主题数据映射表，键为QObject指针，值为ThemeData结构体，
 *                包含了主题对象和组件样式映射关系
 */
void DrThemePrivate::reloadComponentTheme(const QMap<QObject *, ThemeData> &dataMap)
{
    for (auto &themeData : dataMap)
    { // 遍历所有主题数据
        for (auto it = themeData.componentMap.constBegin(); it != themeData.componentMap.constEnd(); it++)
        { // 遍历当前主题中的所有组件样式映射
            auto componentName = it.key();
            auto componentTheme = it.value();
            // 重新加载单个组件的主题文件
            reloadComponentThemeFile(themeData.themeObject, componentName, componentTheme);
        }
    }
}
/*!
 * \brief 重新加载组件的导入样式，并将其合并到当前主题样式中
 *
 * 该函数根据组件名称查找对应的样式文件路径，解析该文件并递归处理其中的依赖导入（__import__），
 * 最终将解析出的样式变量更新到传入的 style 对象中。
 *
 * \param style 用于存储最终合并后的样式变量的 JSON 对象，作为输入输出参数
 * \param componentName 需要重新加载样式的组件名称
 * \return 如果成功加载并处理了组件样式则返回 true，否则返回 false
 */
bool DrThemePrivate::reloadComponentImport(QJsonObject &style, const QString &componentName)
{
    Q_Q(DrTheme);
    // 获取所有组件的索引信息
    const auto __component__ = m_indexObject["__component__"].toObject();
    if (__component__.contains(componentName))
    {                                                                   // 检查是否存在指定组件的配置
        const auto themePath = __component__[componentName].toString(); // 获取组件对应的主题文件路径
        if (QFile theme(themePath); theme.open(QIODevice::ReadOnly))    // 尝试打开主题文件
        {
            QJsonParseError error;
            // 解析主题文件内容为 JSON 文档
            QJsonDocument themeDoc = QJsonDocument::fromJson(theme.readAll(), &error);
            if (error.error == QJsonParseError::NoError)
            {
                const auto object = themeDoc.object();
                const auto componentObject = themeDoc.object();
                const auto __init__ = object["__init__"].toObject();
                // 如果存在 __import__ 字段，则递归加载依赖的组件样式
                if (__init__.contains("__import__"))
                {
                    const auto __import__ = __init__["__import__"].toArray();
                    for (const auto &v : __import__)
                    {
                        reloadComponentImport(style, v.toString());
                    }
                }
                /*QVariantMap tokenMap;
                if (__init__.contains("__vars__")) {
                    auto __vars__ = __init__["__vars__"].toObject();
                    for (auto it = __vars__.constBegin(); it != __vars__.constEnd(); it++) {
                        parseComponentExpr(&tokenMap, it.key(), it.value().toString().simplified());
                    }
                }
                for (auto it = tokenMap.constBegin(); it != tokenMap.constEnd(); it++) {
                    style[it.key()] = it.value().toString();
                }*/
                // 读取 <Component>.json<__style__> 中的变量
                const auto __style__ = componentObject["__style__"].toObject();
                for (auto it = __style__.constBegin(); it != __style__.constEnd(); it++)
                {
                    style[it.key()] = it.value();
                }
            }
            else
            {
                qDebug() << QString("Parse import component theme [%1] faild:").arg(themePath) << error.errorString();
            }
        }
        else
        {
            qDebug() << "Open import component theme faild:" << theme.errorString() << themePath;
        }
        return true;
    }
    else
    {
        return false;
    }
}
/*!
 * \brief 重新加载组件主题文件
 * \param themeObject 主题对象指针
 * \param componentName 组件名称
 * \param componentTheme 组件主题数据
 *
 * 该函数用于重新加载指定组件的主题文件，解析样式表达式并更新组件的主题变量。
 * 加载完成后会触发对应的组件变更信号。
 */
void DrThemePrivate::reloadComponentThemeFile(QObject *themeObject, const QString &componentName,
                                              const ThemeData::Component &componentTheme)
{
    Q_Q(DrTheme);

    auto tokenMapPtr = componentTheme.tokenMap;
    auto installTokenMap = componentTheme.installTokenMap;

    auto style = QJsonObject();
    if (reloadComponentImport(style, componentName))
    { // 尝试重新加载组件导入的样式数据
        for (auto it = style.constBegin(); it != style.constEnd(); it++)
        { // 解析样式中的表达式并更新主题变量映射表
            parseComponentExpr(tokenMapPtr, it.key(), it.value().toString().simplified());
        }

        // 读取通过 @link installComponentToken() 安装的变量, 存在则覆盖, 否则添加
        for (auto it = installTokenMap.constBegin(); it != installTokenMap.constEnd(); it++)
        {
            parseComponentExpr(tokenMapPtr, it.key(), it.value());
        }
        // 触发组件主题变更信号通知界面更新
        auto signalName = componentName + "Changed";
        QMetaObject::invokeMethod(themeObject, signalName.toStdString().c_str());
    }
}

void DrThemePrivate::reloadDefaultComponentTheme()
{
    Q_Q(DrTheme);

    reloadComponentTheme(m_defaultTheme);
}

void DrThemePrivate::reloadCustomComponentTheme()
{
    Q_Q(DrTheme);

    reloadComponentTheme(m_customTheme);
}
/**
 * @brief 注册默认组件主题
 *
 * 该函数根据传入的组件名称和主题路径，为指定的组件注册默认主题。
 * 它通过查找全局组件表来确定组件类型，并调用相应的主题注册函数。
 *
 * @param componentName 组件名称，用于标识需要注册主题的组件类型
 * @param themePath 主题文件路径，指定组件主题资源的位置
 */
void DrThemePrivate::registerDefaultComponentTheme(const QString &componentName, const QString &themePath)
{
    Q_Q(DrTheme);

#define ADD_COMPONENT_CASE(ComponentName)                                                           \
    case Component::ComponentName:                                                                  \
        registerComponentTheme(q, componentName, &q->m##ComponentName, themePath, m_defaultTheme); \
        break;
    // 检查组件名称是否存在于全局组件表中
    if (g_componentTable.contains(componentName))
    { // 根据组件类型执行对应的注册逻辑
        switch (auto key = g_componentTable[componentName]; key)
        {
            ADD_COMPONENT_CASE(HusButton)
            ADD_COMPONENT_CASE(HusIconText)
            ADD_COMPONENT_CASE(HusCopyableText)
            ADD_COMPONENT_CASE(HusCaptionButton)
            ADD_COMPONENT_CASE(HusTour)
            ADD_COMPONENT_CASE(HusMenu)
            ADD_COMPONENT_CASE(HusDivider)
            ADD_COMPONENT_CASE(HusSwitch)
            ADD_COMPONENT_CASE(HusScrollBar)
            ADD_COMPONENT_CASE(HusSlider)
            ADD_COMPONENT_CASE(HusTabView)
            ADD_COMPONENT_CASE(HusToolTip)
            ADD_COMPONENT_CASE(HusSelect)
            ADD_COMPONENT_CASE(HusInput)
            ADD_COMPONENT_CASE(HusRate)
            ADD_COMPONENT_CASE(HusRadio)
            ADD_COMPONENT_CASE(HusCheckBox)
            ADD_COMPONENT_CASE(HusDrawer)
            ADD_COMPONENT_CASE(HusCollapse)
            ADD_COMPONENT_CASE(HusCard)
            ADD_COMPONENT_CASE(HusPagination)
            ADD_COMPONENT_CASE(HusPopup)
            ADD_COMPONENT_CASE(HusTimeline)
            ADD_COMPONENT_CASE(HusTag)
            ADD_COMPONENT_CASE(HusTableView)
            ADD_COMPONENT_CASE(HusMessage)
            ADD_COMPONENT_CASE(HusAutoComplete)
            ADD_COMPONENT_CASE(HusProgress)
            ADD_COMPONENT_CASE(HusCarousel)
            ADD_COMPONENT_CASE(HusBreadcrumb)
            ADD_COMPONENT_CASE(HusImage)
            ADD_COMPONENT_CASE(HusMultiSelect)
            ADD_COMPONENT_CASE(HusDateTimePicker)
        default:
            break;
        }
    }
}
/**
 * @brief 注册组件主题配置
 *
 * 该函数用于将指定的主题对象与组件关联，并存储相应的主题配置信息。
 * 如果主题对象或主题映射为空，则直接返回。
 * 如果数据映射中不存在该主题对象，则创建新的主题数据条目。
 * 最后将组件的主题路径和主题映射存储到对应的数据结构中。
 *
 * @param themeObject 主题对象指针，用于标识特定的主题实例
 * @param component 组件名称，标识要应用主题的具体组件
 * @param themeMap 主题配置映射表，包含组件的具体样式配置
 * @param themePath 主题文件路径，指向主题资源的位置
 * @param dataMap 主题数据映射表，用于存储所有主题对象及其关联的组件主题信息
 */
void DrThemePrivate::registerComponentTheme(QObject *themeObject, const QString &component, QVariantMap *themeMap,
                                            const QString &themePath, QMap<QObject *, ThemeData> &dataMap)
{ // 检查必要参数是否有效
    if (!themeObject || !themeMap)
        return;

    if (!dataMap.contains(themeObject))
        dataMap[themeObject] = {};

    if (dataMap.contains(themeObject))
    {
        dataMap[themeObject].themeObject = themeObject;
        dataMap[themeObject].componentMap[component].path = themePath;
        dataMap[themeObject].componentMap[component].tokenMap = themeMap;
    }
}

DrTheme *DrTheme::instance()
{
    static DrTheme *theme = new DrTheme;

    return theme;
}

DrTheme *DrTheme::create(QQmlEngine *, QJSEngine *)
{
    instance()->reloadTheme();

    return instance();
}

bool DrTheme::isDark() const
{
    Q_D(const DrTheme);

    if (d->m_darkMode == DarkMode::System)
    {
        return d->m_helper->getColorScheme() == DrSystemThemeHelper::ColorScheme::Dark;
    }
    else
    {
        return d->m_darkMode == DarkMode::Dark;
    }
}

DrTheme::DarkMode DrTheme::darkMode() const
{
    Q_D(const DrTheme);

    return d->m_darkMode;
}
/**
 * @brief 设置主题的暗黑模式
 *
 * 当暗黑模式发生变化时，会重新加载主题相关的配置，并发射相应的信号通知界面更新。
 * 如果暗黑模式状态实际发生变化，还会触发isDarkChanged信号。
 *
 * @param mode 要设置的暗黑模式枚举值
 */
void DrTheme::setDarkMode(DarkMode mode)
{
    Q_D(DrTheme);

    if (d->m_darkMode != mode)
    {
        auto oldIsDark = isDark();
        d->m_darkMode = mode;
        if (oldIsDark != isDark())
        {
            d->reloadIndexTheme();
            d->reloadDefaultComponentTheme();
            d->reloadCustomComponentTheme();
            emit isDarkChanged();
        }
        emit darkModeChanged();
    }
}

DrTheme::TextRenderType DrTheme::textRenderType() const
{
    Q_D(const DrTheme);

    return d->m_textRenderType;
}

void DrTheme::setTextRenderType(TextRenderType renderType)
{
    Q_D(DrTheme);

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    if (renderType == TextRenderType::CurveRendering)
    {
        renderType = TextRenderType::QtRendering;
        qWarning() << "Qt5 is not supported TextRenderType::CurveRendering!";
    }
#endif
    if (d->m_textRenderType != renderType)
    {
        d->m_textRenderType = renderType;
        emit textRenderTypeChanged();
    }
}

void DrTheme::registerCustomComponentTheme(QObject *themeObject, const QString &component, QVariantMap *themeMap, const QString &themePath)
{
    Q_D(DrTheme);

    d->registerComponentTheme(themeObject, component, themeMap, themePath, d->m_customTheme);
}

void DrTheme::setSkinName(QString value)
{
    mSkinName = value;
    reloadTheme();
}
/**
 * @brief 重新加载主题配置
 *
 * 该函数负责重新加载主题索引文件(index.json)，并解析其中的主题配置信息。
 * 加载成功后会依次重新加载索引主题、默认组件主题和自定义组件主题。
 *
 * @note 该函数不接受任何参数，无返回值
 */
void DrTheme::reloadTheme()
{
    Q_D(DrTheme);
    // 尝试打开并读取主题索引文件

    if (QFile index(d->m_themeConfigFile); index.open(QIODevice::ReadOnly))
    {
        QJsonParseError error;
        QJsonDocument indexDoc = QJsonDocument::fromJson(index.readAll(), &error);
        // 检查JSON解析是否成功
        if (error.error == QJsonParseError::NoError)
        { // 解析成功，保存索引对象并重新加载各类主题配置
            drInfo("Reload theme: @qrc" << d->m_themeConfigFile);
            d->m_skinObject = indexDoc.object();
            if (d->m_skinObject.contains(mSkinName))
            {
                d->m_skinObject = d->m_skinObject[mSkinName].toObject();
                // drInfo("Reload skin: " << QString::fromUtf8(QJsonDocument(d->m_skinObject).toJson(QJsonDocument::Indented)));
                // d->reloadSkin();
            }
        }
        else
        {
            drError("Index.json parse error:" << error.errorString());
        }
    }
    else
    {
        drError("Index.json open faild:" << index.errorString());
    }

    drInfo("Reload theme: @qrc" << d->m_themeIndexPath);
    if (QFile index(d->m_themeIndexPath); index.open(QIODevice::ReadOnly))
    {
        QJsonParseError error;
        QJsonDocument indexDoc = QJsonDocument::fromJson(index.readAll(), &error);
        // 检查JSON解析是否成功
        if (error.error == QJsonParseError::NoError)
        { // 解析成功，保存索引对象并重新加载各类主题配置

            d->m_indexObject = indexDoc.object();
            d->reloadIndexTheme();
            d->reloadDefaultComponentTheme();
            d->reloadCustomComponentTheme();
        }
        else
        {
            qDebug() << "Index.json parse error:" << error.errorString();
        }
    }
    else
    {
        qDebug() << "Index.json open faild:" << index.errorString();
    }
}
/*!
 * \brief 安装主题颜色文本基础配置
 * \param lightAndDark 包含浅色和深色主题颜色配置的字符串
 *
 * 该函数用于设置主题的颜色文本基础配置，会更新索引对象中的颜色配置，
 * 并重新加载索引主题、默认组件主题和自定义组件主题。
 */
void DrTheme::installThemeColorTextBase(const QString &lightAndDark)
{
    Q_D(DrTheme);
    // 更新索引对象中的颜色文本基础配置
    d->m_indexObject["colorTextBase"] = lightAndDark.simplified();
    // 重新加载相关主题配置
    d->reloadIndexTheme();
    d->reloadDefaultComponentTheme();
    d->reloadCustomComponentTheme();
}
/**
 * @brief 安装主题背景基础颜色
 *
 * 该函数用于设置主题的背景基础颜色，并重新加载相关的主题配置。
 *
 * @param lightAndDark 包含浅色和深色主题背景基础颜色的字符串
 */
void DrTheme::installThemeColorBgBase(const QString &lightAndDark)
{
    Q_D(DrTheme);
    // 保存背景基础颜色配置到索引对象中
    d->m_indexObject["colorBgBase"] = lightAndDark.simplified();
    // 重新加载索引主题配置
    d->reloadIndexTheme();
    // 重新加载默认组件主题配置
    d->reloadDefaultComponentTheme();
    // 重新加载自定义组件主题配置
    d->reloadCustomComponentTheme();
}

void DrTheme::installThemePrimaryColorBase(const QColor &colorBase)
{
    Q_D(DrTheme);

    installIndexToken("colorPrimaryBase", QString("$genColor(%1)").arg(colorBase.name()));
}

void DrTheme::installThemePrimaryFontSizeBase(int fontSizeBase)
{
    Q_D(DrTheme);

    installIndexToken("fontSizeBase", QString("$genFontSize(%1)").arg(fontSizeBase));
}

void DrTheme::installThemePrimaryFontFamiliesBase(const QString &familiesBase)
{
    Q_D(DrTheme);

    installIndexToken("fontFamilyBase", QString("$genFontFamily(%1)").arg(familiesBase));
}

void DrTheme::installThemePrimaryRadiusBase(int radiusBase)
{
    Q_D(DrTheme);

    installIndexToken("radiusBase", QString("$genRadius(%1)").arg(radiusBase));
}

void DrTheme::installThemePrimaryAnimationBase(int durationFast, int durationMid, int durationSlow)
{
    Q_D(DrTheme);

    auto __style__ = d->m_indexObject["__style__"].toObject();
    __style__["durationFast"] = QString::number(durationFast);
    __style__["durationMid"] = QString::number(durationMid);
    __style__["durationSlow"] = QString::number(durationSlow);
    d->m_indexObject["__style__"] = __style__;
    d->reloadIndexTheme();
    d->reloadDefaultComponentTheme();
    d->reloadCustomComponentTheme();
}

void DrTheme::installIndexTheme(const QString &themePath)
{
    Q_D(DrTheme);

    d->m_themeIndexPath = themePath;

    reloadTheme();
}

void DrTheme::installIndexToken(const QString &token, const QString &value)
{
    Q_D(DrTheme);

    auto __init__ = d->m_indexObject["__init__"].toObject();
    auto __vars__ = __init__["__vars__"].toObject();
    __vars__[token] = value.simplified();
    __init__["__vars__"] = __vars__;
    d->m_indexObject["__init__"] = __init__;
    d->reloadIndexTheme();
    d->reloadDefaultComponentTheme();
    d->reloadCustomComponentTheme();
}

void DrTheme::installComponentTheme(const QString &component, const QString &themePath)
{
    Q_D(DrTheme);

    auto __component__ = d->m_indexObject["__component__"].toObject();
    if (__component__.contains(component))
    {
        __component__[component] = themePath;
        d->m_indexObject["__component__"] = __component__;
        d->reloadDefaultComponentTheme();
    }
    else
    {
        qWarning() << QString("Component [%1] not found!").arg(component);
    }
}

void DrTheme::installComponentToken(const QString &component, const QString &token, const QString &value)
{
    Q_D(DrTheme);

    for (auto &theme : d->m_defaultTheme)
    {
        if (theme.componentMap.contains(component))
        {
            theme.componentMap[component].installTokenMap.insert(token, value);
            d->reloadComponentThemeFile(theme.themeObject, component, theme.componentMap[component]);
            return;
        }
    }

    for (auto &theme : d->m_customTheme)
    {
        if (theme.componentMap.contains(component))
        {
            theme.componentMap[component].installTokenMap.insert(token, value);
            d->reloadComponentThemeFile(theme.themeObject, component, theme.componentMap[component]);
            return;
        }
    }

    qWarning() << QString("Component [%1] not found!").arg(component);
}

DrTheme::DrTheme(QObject *parent)
    : QObject{parent}, d_ptr(new DrThemePrivate(this))
{
    Q_D(DrTheme);

    mSkinName = "Office2016Color";
    d->m_helper = new DrSystemThemeHelper(this);

    connect(d->m_helper, &DrSystemThemeHelper::colorSchemeChanged, this, [this]
            {
        Q_D(DrTheme);
        if (d->m_darkMode == DarkMode::System) {
            d->reloadIndexTheme();
            d->reloadDefaultComponentTheme();
            d->reloadCustomComponentTheme();
            emit isDarkChanged();
        } });
}

DrTheme::~DrTheme()
{
}

void DrTheme::registerAll()
{
    // DrTheme::instance()->registerCustomComponentTheme(this, "MyControl", &m_MyControl, ":/Gallery/theme/MyControl.json");
    // DrTheme::instance()->reloadTheme();
}
#pragma endregion DrTheme }

#pragma region DrTextIcon {
DrTextIcon::DrTextIcon(QObject *parent)
    : QObject{parent}
{
}

DrTextIcon::~DrTextIcon()
{
}

DrTextIcon *DrTextIcon::instance()
{
    static DrTextIcon *ins = new DrTextIcon;

    return ins;
}

DrTextIcon *DrTextIcon::create(QQmlEngine *, QJSEngine *)
{
    return instance();
}

QVariantMap DrTextIcon::allIconNames()
{
    QVariantMap iconMap;
    QMetaEnum me = QMetaEnum::fromType<DrTextIcon::Type>();
    for (int i = 0; i < me.keyCount(); i++)
    {
        iconMap[QString::fromLatin1(me.key(i))] = me.value(i);
        // qDebug() << 'allIconNames' << i + 1 << me.key(i) << me.value(i);
    }

    return iconMap;
}
#pragma endregion DrTextIcon }
