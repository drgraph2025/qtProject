#ifndef CANVAS_H
#define CANVAS_H

#include <QQuickPaintedItem>
#include <QColor>
#include <QPainter>
#include <QPointF>
#include <QQmlEngine>
#include <QMouseEvent>
#include <QVector>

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

class PaintBox : public QQuickPaintedItem
{
    Q_OBJECT
    
    // 添加属性来存储鼠标位置
    Q_PROPERTY(QPointF mousePosition READ mousePosition NOTIFY mousePositionChanged)
    Q_PROPERTY(bool isPressed READ isPressed NOTIFY isPressedChanged)
    
private:
    static int registerMyPainterType();
    static const int m_registration;
    
    // 私有成员变量
    QPointF m_mousePosition;
    bool m_isPressed;
    
    // 绘制命令队列
    QVector<DrawCommand> m_drawCommands;
    
    // 是否需要清空画布的标志
    bool m_needClearCanvas;
    
public:
    // 构造函数直接在头文件中实现
    explicit PaintBox(QQuickItem *parent = nullptr);    
    // 析构函数
    ~PaintBox() override {}
    
    // 重写paint函数来绘制线段
    void paint(QPainter *painter) override ;
    
    // 公共方法获取鼠标位置和按下状态
    QPointF mousePosition() const { return m_mousePosition; }
    bool isPressed() const { return m_isPressed; }
    
    // 使用Q_INVOKABLE宏标记的公共函数，可以从QML中调用
    Q_INVOKABLE void drawLine(const QPointF &startPoint, const QPointF &endPoint, const QColor &color = Qt::black, int lineWidth = 2);
    
    // 另一个示例函数：清空画布
    Q_INVOKABLE void clearCanvas();
    
protected:
    // 重写鼠标事件处理函数
    void mousePressEvent(QMouseEvent *event) override;    
    void mouseReleaseEvent(QMouseEvent *event) override;    
    void mouseMoveEvent(QMouseEvent *event) override;    
    // 简化悬停事件处理，移除事件信号
    void hoverEnterEvent(QHoverEvent *event) override;    
    void hoverLeaveEvent(QHoverEvent *event) override;    
    void hoverMoveEvent(QHoverEvent *event) override;    
signals:
    // 只保留必要的属性变化信号
    void mousePositionChanged(const QPointF &position);
    void isPressedChanged(bool pressed);
};

#endif
