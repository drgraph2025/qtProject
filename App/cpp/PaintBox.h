#ifndef CANVAS_H
#define CANVAS_H

#include <QQuickPaintedItem>
#include <QColor>
#include <QPainter>
#include <QPointF>
#include <QQmlEngine>
#include <QMouseEvent>
#include <QVector>
#include <functional>
#include "DrGraphDefs.h"

// 定义绘制命令结构体
enum DrawCommandType {
    DrawLineCommand,
    ClearCanvasCommand
};

struct DrawCommand {
    DrawCommandType type;
    QPointF startPoint;
    QPointF endPoint;
    QColor color;
    int lineWidth;
};
// 使用std::function替代简单函数指针，支持lambda表达式和实例方法
using TEvent_Paint = std::function<void(QPainter*)>;
using TEvent_Mouse = std::function<void(QMouseEvent*)>;
using TEvent_Hover = std::function<void(QHoverEvent*)>;
class PaintBox : public QQuickPaintedItem
{
private:
    static int registerMyPainterType() {
        qmlRegisterType<PaintBox>("DrUI.Custom", 1, 0, "PaintBox");
        return 0;
    }
    static const int m_registration;

    Q_OBJECT    
    PROPERTY_M_rw(bool, IsPressed);
    PROPERTY_M_rw(TEvent_Paint, OnPaint);
    PROPERTY_M_rw(TEvent_Mouse, OnMouseDown);
    PROPERTY_M_rw(TEvent_Mouse, OnMouseMove);
    PROPERTY_M_rw(TEvent_Mouse, OnMouseUp);
    PROPERTY_M_rw(TEvent_Hover, OnMouseEnter);
    PROPERTY_M_rw(TEvent_Hover, OnMouseLeave);
public:
    explicit PaintBox(QQuickItem *parent = nullptr);        
    ~PaintBox() override {} // 析构函数    
protected:
    void paint(QPainter *painter) override ;
    // 重写鼠标事件处理函数
    void mousePressEvent(QMouseEvent *event) override;    
    void mouseReleaseEvent(QMouseEvent *event) override;    
    void mouseMoveEvent(QMouseEvent *event) override;    
    // 简化悬停事件处理，移除事件信号
    void hoverEnterEvent(QHoverEvent *event) override;    
    void hoverLeaveEvent(QHoverEvent *event) override;    
};

#endif
