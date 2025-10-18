#include "App/Cpp/CbwObjects/MetaUnit.h"

TTwoPointMeta::TTwoPointMeta() : TCbwObject()
{
    setPointNumber(2);
}

TTwoPointMeta::~TTwoPointMeta()
{
}

TLine::TLine() : TTwoPointMeta()
{
}

TLine::~TLine()
{
}

void TLine::DoPaint(QPainter *painter)
{
    painter->setPen(Qt::black);
    painter->setBrush(Qt::white);
    painter->drawLine(mPoints[0], mPoints[1]);
}
