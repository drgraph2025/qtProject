#include "PaintBox.h"
#include <QPainter>
#include "DrLog.h"

// 静态成员变量初始化，实现自动注册
const int PaintBox::m_registration = PaintBox::registerMyPainterType();
int PaintBox::registerMyPainterType() {
    qmlRegisterType<PaintBox>("DrUI.Custom", 1, 0, "PaintBox");
    return 0;
}

PaintBox::PaintBox(QQuickItem *parent) :
        QQuickPaintedItem(parent),
        m_isPressed(false),
        m_needClearCanvas(false)
{
    // 设置默认的渲染目标
    setRenderTarget(QQuickPaintedItem::FramebufferObject);
    
    // 启用鼠标事件接收
    setAcceptHoverEvents(true);
    setAcceptedMouseButtons(Qt::AllButtons);
}

void PaintBox::paint(QPainter *painter) 
{    
    // 先检查是否需要清空画布
    if (m_needClearCanvas) {
        painter->fillRect(boundingRect(), Qt::white);
        m_needClearCanvas = false;
    }
    
    // 执行所有的绘制命令
    for (const DrawCommand &cmd : m_drawCommands) {
        if (cmd.type == DrawLineCommand) {
            painter->setPen(QPen(cmd.color, cmd.lineWidth, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter->drawLine(cmd.startPoint, cmd.endPoint);
        }
    }
    
    // 清空命令队列，避免重复绘制
    m_drawCommands.clear();
}

void PaintBox::mousePressEvent(QMouseEvent *event) {
    m_mousePosition = event->position();
    m_isPressed = true;
    emit mousePositionChanged(m_mousePosition);
    emit isPressedChanged(true);
    drInfo("PaintBox中鼠标按下位置: " << m_mousePosition.x() << ", " << m_mousePosition.y());
    
    // 在C++中直接绘制一个点（使用短线段表示）
    drawLine(m_mousePosition, m_mousePosition, Qt::black, 2);
    
    event->accept();
}

void PaintBox::mouseReleaseEvent(QMouseEvent *event) {
    m_mousePosition = event->position();
    m_isPressed = false;
    emit mousePositionChanged(m_mousePosition);
    emit isPressedChanged(false);
    
    event->accept();
}

void PaintBox::mouseMoveEvent(QMouseEvent *event) {    
    QPointF newPosition = event->position();
    
    // 如果鼠标按下，则在C++中直接绘制线段
    if (m_isPressed) {
        // 从之前的位置到新位置绘制线段
        drawLine(m_mousePosition, newPosition, Qt::black, 2);
    }
    
    m_mousePosition = newPosition;
    emit mousePositionChanged(m_mousePosition);
    
    event->accept();
}

// 简化悬停事件处理，移除事件信号
void PaintBox::hoverEnterEvent(QHoverEvent *event) {
    m_mousePosition = event->position();
    emit mousePositionChanged(m_mousePosition);
    event->accept();
}

void PaintBox::hoverLeaveEvent(QHoverEvent *event) {
    event->accept();
}

void PaintBox::hoverMoveEvent(QHoverEvent *event) {
    m_mousePosition = event->position();
    emit mousePositionChanged(m_mousePosition);
    event->accept();
}
void PaintBox::drawLine(const QPointF &startPoint, const QPointF &endPoint, const QColor &color, int lineWidth)
{
    // 创建并添加绘制线段命令到命令队列
    DrawCommand cmd;
    cmd.type = DrawLineCommand;
    cmd.startPoint = startPoint;
    cmd.endPoint = endPoint;
    cmd.color = color;
    cmd.lineWidth = lineWidth;
    
    m_drawCommands.append(cmd);
    
    // 更新画布，触发paint()函数
    update();
}

// 实现清空画布函数
void PaintBox::clearCanvas()
{
    // 设置清空画布标志
    m_needClearCanvas = true;
    
    // 更新画布，触发paint()函数
    update();
}

