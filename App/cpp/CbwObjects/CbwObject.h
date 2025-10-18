#ifndef CBW_OBJECT_H
#define CBW_OBJECT_H
#include <QObject>
#include <QVector>
#include <QPointF>
#include <QPainter>
#include "cpp/DrGraphDefs.h"

class TCbwObject : public QObject { 
    Q_OBJECT
protected:
    QVector<QPointF> mPoints;
    PROPERTY_M_rw(int, PointNumber);
    int mCurrentIndex = 0;
public:
    TCbwObject();
    ~TCbwObject();

    void addPoint(QPointF point);
    bool isCompleted() { return mCurrentIndex >= mPointNumber; }

    void Paint(QPainter *painter);
    bool PreDraw(QPainter *painter);

    virtual void DoPaint(QPainter *painter) {}
};

#endif