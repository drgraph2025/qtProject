#include "App/Cpp/CbwObjects/CbwObject.h"

TCbwObject::TCbwObject()
{
}

TCbwObject::~TCbwObject()
{
}

void TCbwObject::addPoint(QPointF point)
{
    mPoints.append(point);
    mCurrentIndex++;
    // if(mCurrentIndex >= mPointNumber)
    //     mCurrentIndex = 0;
}

void TCbwObject::Paint(QPainter *painter)
{
    if (!PreDraw(painter))
        return;
    DoPaint(painter);
}

bool TCbwObject::PreDraw(QPainter *painter)
{
    if (mPoints.size() < getPointNumber())
        return false;
    painter->setPen(QPen(Qt::black, 2));
    return true;
}
