#include "PaintBox.h"
#include <QPainter>
#include "DrLog.h"

// 静态成员变量初始化，实现自动注册
const int PaintBox::m_registration = PaintBox::registerMyPainterType();
PaintBox::PaintBox(QQuickItem *parent) :
        QQuickPaintedItem(parent)
{
    mOnPaint = nullptr;
    mOnMouseDown = nullptr;
    mOnMouseMove = nullptr;
    mOnMouseUp = nullptr;    
    mOnMouseEnter = nullptr;
    mOnMouseLeave = nullptr;
    mIsPressed = false;
    
    setRenderTarget(QQuickPaintedItem::FramebufferObject);      // 设置默认的渲染目标      
    setAcceptHoverEvents(true); // 启用鼠标事件接收
    setAcceptedMouseButtons(Qt::AllButtons);
}

void PaintBox::paint(QPainter *painter)  {
    painter->setRenderHint(QPainter::Antialiasing);
    if (mOnPaint) 
        mOnPaint(painter);
}

void PaintBox::mousePressEvent(QMouseEvent *event) {
    mIsPressed = true;
    if (mOnMouseDown)
        mOnMouseDown(event);
    event->accept();
}

void PaintBox::mouseReleaseEvent(QMouseEvent *event) {
    mIsPressed = false;
    if (mOnMouseUp)
        mOnMouseUp(event);
    event->accept();
}

void PaintBox::mouseMoveEvent(QMouseEvent *event) {  
    if (mOnMouseMove)
        mOnMouseMove(event);
    event->accept();
}

void PaintBox::hoverEnterEvent(QHoverEvent *event) {
    if (mOnMouseEnter)
        mOnMouseEnter(event);
    event->accept();
}

void PaintBox::hoverLeaveEvent(QHoverEvent *event) {
    if (mOnMouseLeave)
        mOnMouseLeave(event);
    event->accept();
}
