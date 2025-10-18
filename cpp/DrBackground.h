#ifndef DRBACKGROUND_H
#define DRBACKGROUND_H

#include <QtQuick/QQuickPaintedItem>

#include "DrGraphDefs.h"

QT_FORWARD_DECLARE_CLASS(DrRectanglePrivate)

class DR_EXPORT DrPen : public QObject
{
    Q_OBJECT

    DR_PROPERTY_INIT(qreal, width, setWidth, 1)
    DR_PROPERTY_INIT(QColor, color, setColor, Qt::transparent)
    DR_PROPERTY_INIT(int, style, setStyle, Qt::SolidLine)

    QML_NAMED_ELEMENT(DrPen)

public:
    DrPen(QObject *parent = nullptr) : QObject{parent} {}

    bool isValid() const
    {
        return m_width > 0 && m_color.isValid() && m_color.alpha() > 0;
    }
};

class DR_EXPORT DrRectangle : public QQuickPaintedItem
{
    Q_OBJECT

    Q_PROPERTY(qreal radius READ radius WRITE setRadius NOTIFY radiusChanged FINAL)
    Q_PROPERTY(qreal topLeftRadius READ topLeftRadius WRITE setTopLeftRadius NOTIFY topLeftRadiusChanged FINAL)
    Q_PROPERTY(qreal topRightRadius READ topRightRadius WRITE setTopRightRadius NOTIFY topRightRadiusChanged FINAL)
    Q_PROPERTY(qreal bottomLeftRadius READ bottomLeftRadius WRITE setBottomLeftRadius NOTIFY bottomLeftRadiusChanged FINAL)
    Q_PROPERTY(qreal bottomRightRadius READ bottomRightRadius WRITE setBottomRightRadius NOTIFY bottomRightRadiusChanged FINAL)

    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged FINAL)
    Q_PROPERTY(DrPen *border READ border CONSTANT)

    QML_NAMED_ELEMENT(DrRectangle)

public:
    explicit DrRectangle(QQuickItem *parent = nullptr);
    ~DrRectangle();

    qreal radius() const;
    void setRadius(qreal radius);

    qreal topLeftRadius() const;
    void setTopLeftRadius(qreal radius);

    qreal topRightRadius() const;
    void setTopRightRadius(qreal radius);

    qreal bottomLeftRadius() const;
    void setBottomLeftRadius(qreal radius);

    qreal bottomRightRadius() const;
    void setBottomRightRadius(qreal radius);

    QColor color() const;
    void setColor(QColor color);

    DrPen *border();

    void paint(QPainter *painter) override;

signals:
    void radiusChanged();
    void topLeftRadiusChanged();
    void topRightRadiusChanged();
    void bottomLeftRadiusChanged();
    void bottomRightRadiusChanged();
    void colorChanged();

private:
    Q_DECLARE_PRIVATE(DrRectangle);
    QSharedPointer<DrRectanglePrivate> d_ptr;
};

#endif // HUSRECTANGLE_H
