#include "BaseGraphForm.h"
#include "DrLog.h"
TBaseGraphForm::TBaseGraphForm(QObject *parent) : QObject()
{
    mIndex = -1;
}

TBaseGraphForm::~TBaseGraphForm()
{
}

void TBaseGraphForm::setPaintbox(PaintBox *paintbox)
{
    mPaintbox = paintbox;
    if(mPaintbox)
    {   // 使用lambda表达式作为回调函数，通过[=]捕获当前实例
        mPaintbox->setOnPaint([=](QPainter *painter) { this->onPaintBoxPaint(painter); });
        mPaintbox->setOnMouseDown([=](QMouseEvent *event) { this->onPaintBoxMouseDown(event); });
        mPaintbox->setOnMouseMove([=](QMouseEvent *event) { this->onPaintBoxMouseMove(event); });
        mPaintbox->setOnMouseUp([=](QMouseEvent *event) { this->onPaintBoxMouseUp(event); });
        mPaintbox->setOnMouseEnter([=](QHoverEvent *event) { this->onPaintBoxMouseEnter(event); });
        mPaintbox->setOnMouseLeave([=](QHoverEvent *event) { this->onPaintBoxMouseLeave(event); });
    }
}

void TBaseGraphForm::onPaintBoxPaint(QPainter *painter) {
    if(mIndex == 0) {
        painter->drawLine(QPointF(0, 0), QPointF(100, 100));
    } else if(mIndex == 1) {
        painter->drawLine(QPointF(100, 100), QPointF(200, 0));
    }
}

void TBaseGraphForm::onPaintBoxMouseDown(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        mPaintbox->setIsPressed(true);
    }
}

void TBaseGraphForm::onPaintBoxMouseMove(QMouseEvent *event) {
    if(mPaintbox->getIsPressed()) {
    }
}

void TBaseGraphForm::onPaintBoxMouseUp(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        mPaintbox->setIsPressed(false);
    }
}
void TBaseGraphForm::onPaintBoxMouseEnter(QHoverEvent *event) {
}
void TBaseGraphForm::onPaintBoxMouseLeave(QHoverEvent *event) {
}