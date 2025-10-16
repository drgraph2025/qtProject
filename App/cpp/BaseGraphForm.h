#ifndef BASE_GRAPH_FORM_H
#define BASE_GRAPH_FORM_H
#include <QObject>
#include "DrMacros.h"
#include "PaintBox.h"
#include <QPainter>

class TBaseGraphForm : public QObject
{
    Q_OBJECT

    PROPERTY_M_rw(QObject *, TabButton);
    PROPERTY_M_rW(PaintBox *, Paintbox);
    PROPERTY_M_rw(int, Index);

    void onPaintBoxPaint(QPainter *painter);
    void onPaintBoxMouseDown(QMouseEvent *event);
    void onPaintBoxMouseMove(QMouseEvent *event);
    void onPaintBoxMouseUp(QMouseEvent *event);
    void onPaintBoxMouseEnter(QHoverEvent *event);
    void onPaintBoxMouseLeave(QHoverEvent *event);
public:
    TBaseGraphForm(QObject *parent = nullptr);
    ~TBaseGraphForm();
};

#endif
