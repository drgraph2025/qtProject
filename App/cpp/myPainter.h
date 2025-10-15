#ifndef MY_PAINTER_H
#define MY_PAINTER_H

#include <QQuickPaintedItem>
#include <QColor>
#include <QPainter>
#include <QPointF>
#include <QQmlEngine>

class MyPainter : public QQuickPaintedItem
{
    Q_OBJECT
    
private:
    static int registerMyPainterType() {
        qmlRegisterType<MyPainter>("DrUI.Custom", 1, 0, "MyPainter");
        return 0;
    }
    static const int m_registration;
    
public:
    // 构造函数直接在头文件中实现
    explicit MyPainter(QQuickItem *parent = nullptr) : 
        QQuickPaintedItem(parent) 
    {
        // 设置默认的渲染目标
        setRenderTarget(QQuickPaintedItem::FramebufferObject);
    }
    
    // 析构函数
    ~MyPainter() override {}
    
    // 重写paint函数来绘制线段
    void paint(QPainter *painter) override 
    {
        // 设置画笔属性
        painter->setPen(QPen(Qt::black, 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        
        // 绘制一条简单的线段，从(0,0)到(100,100)
        painter->drawLine(0, 0, 100, 100);
    }
};

#endif