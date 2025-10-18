#ifndef THEMESWITCHITEM_H
#define THEMESWITCHITEM_H

#include <QImage>
#include <QQuickPaintedItem>

#include "DrGraphDefs.h"

QT_FORWARD_DECLARE_CLASS(QPropertyAnimation)

class ThemeSwitchItem : public QQuickPaintedItem
{
    Q_OBJECT
    QML_NAMED_ELEMENT(ThemeSwitchItem) // Qt 的元对象系统能识别这个类，并使其在 QML 中可用

    DR_PROPERTY(int, radius, setRadius)
    DR_PROPERTY(int, duration, setDuration)
    DR_PROPERTY(QColor, colorBg, setColorBg)
    DR_PROPERTY(bool, isDark, setIsDark)
    DR_PROPERTY_P(QQuickItem*, target, setTarget)

public:
    explicit ThemeSwitchItem(QQuickItem *parent = nullptr);

    Q_INVOKABLE void start(int width, int height, const QPoint &center, int radius);

signals:
    void switchStarted();
    void animationFinished();

protected:
    void paint(QPainter *painter) override;

private:
    QImage m_source;
    QPoint m_center;
    QSharedPointer<QQuickItemGrabResult> m_grabResult;
    QPropertyAnimation *m_animation { nullptr };
};

#endif // THEMESWITCHITEM_H
