#include "themeswitchitem.h"

#include <QGuiApplication>
#include <QPropertyAnimation>
#include <QPainter>
#include <QPainterPath>
#include <QQuickItemGrabResult>
/**
 * @brief ThemeSwitchItem类的构造函数
 * @param parent 父级QQuickItem对象，默认为nullptr
 * 
 * 初始化ThemeSwitchItem的各项属性和动画设置，包括：
 * - 初始化成员变量默认值
 * - 设置动画属性和缓动曲线
 * - 建立信号槽连接处理动画完成和属性变化事件
 */
ThemeSwitchItem::ThemeSwitchItem(QQuickItem *parent)
    : QQuickPaintedItem{parent}
    , m_isDark{false}
    , m_target{nullptr}
    , m_radius{0}
    , m_duration{300}
{
    // 创建属性动画对象，用于控制半径变化的动画效果
    m_animation = new QPropertyAnimation(this, "radius", this);
    m_animation->setDuration(m_duration);
    m_animation->setEasingCurve(QEasingCurve::OutCubic);

    // 初始状态下隐藏该item
    setVisible(false);

    // 连接动画完成信号，处理动画结束后的更新和状态重置
    connect(m_animation, &QPropertyAnimation::finished, this, [this] {
        update();
        setVisible(false);
        emit animationFinished();
    });
    // 连接半径变化信号，当半径改变时触发重绘
    connect(this, &ThemeSwitchItem::radiusChanged, this, &QQuickItem::update);
    // 连接持续时间变化信号，当持续时间改变时更新动画持续时间
    connect(this, &ThemeSwitchItem::durationChanged, this, [this] { m_animation->setDuration(m_duration); });
}
/**
 * @brief 绘制主题切换项
 * @param painter 绘图设备指针，用于执行具体的绘制操作
 */
void ThemeSwitchItem::paint(QPainter *painter)
{
    painter->save();
    painter->setRenderHint(QPainter::Antialiasing);
    // 绘制背景图片
    painter->drawImage(QRect(0, 0, width(), height()), m_source);
    // 创建圆形路径
    QPainterPath path;
    path.moveTo(m_center.x(), m_center.y());
    path.addEllipse(QPointF(m_center.x(), m_center.y()), m_radius, m_radius);

    painter->setCompositionMode(QPainter::CompositionMode_Xor);
    if (m_isDark) { // 深色主题：填充圆形区域
        painter->fillPath(path, m_colorBg);
    } else {    // 浅色主题：填充圆形以外的区域
        QPainterPath outerRect;
        outerRect.addRect(0, 0, width(), height());
        outerRect = outerRect.subtracted(path);
        painter->fillPath(outerRect, m_colorBg);
    }

    painter->restore();
}
/**
 * @brief 开始主题切换动画
 * @param width 截图的宽度
 * @param height 截图的高度
 * @param center 动画中心点坐标
 * @param radius 动画半径
 * 
 * 该函数用于启动主题切换的动画效果，通过截图目标对象并执行半径变化的动画来实现主题切换的视觉效果
 */
void ThemeSwitchItem::start(int width, int height, const QPoint &center, int radius)
{
    if (!m_target) return;

    if (m_animation->state() == QAbstractAnimation::Running)
    { // 如果动画正在运行，则停止动画 - 这个条件基本上满足不了
        m_animation->stop();
        int currentRadius = m_radius;
        m_animation->setStartValue(currentRadius);
        m_animation->setEndValue(m_isDark ? 0 : radius);
    }
    else
    {   // 根据当前主题状态设置动画的起始和结束值
        if (m_isDark) {
            m_animation->setStartValue(radius);
            m_animation->setEndValue(0);
        } else {
            m_animation->setStartValue(0);
            m_animation->setEndValue(radius);
        }
    }

    m_center = center;
    m_grabResult = m_target->grabToImage(QSize(width, height));               // 将m_target进行截图
    connect(m_grabResult.data(), &QQuickItemGrabResult::ready, this, [this] { // 截图完成后，开始动画
        m_source = m_grabResult.data()->image();                              // 获取图片，保存到m_source中
        update();
        setVisible(true);
        emit switchStarted();
        m_animation->start();
    });
}
