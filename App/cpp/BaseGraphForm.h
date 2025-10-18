#ifndef BASE_GRAPH_FORM_H
#define BASE_GRAPH_FORM_H
#include <QObject>
#include "DrGraphDefs.h"
#include "PaintBox.h"
#include <QPainter>
#include "CbwObjects/CbwObject.h"
#include <QVector>

#if defined(DRGRAPH_OPENCV)
    #include <opencv2/core/core.hpp>
    #include <opencv2/highgui/highgui.hpp>
    #include <opencv2/imgproc/imgproc.hpp>
    using namespace cv;
#endif

class TBaseGraphForm : public QObject
{
    Q_OBJECT

    PROPERTY_M_rw(QObject *, TabButton);    // 对应的页面标签按钮
    PROPERTY_M_rW(PaintBox *, Paintbox);    // 对应的PaintBox
    PROPERTY_M_rw(int, Index);              // 对应的下标索引

    void onPaintBoxPaint(QPainter *painter);
    void onPaintBoxMouseDown(QMouseEvent *event);
    void onPaintBoxMouseMove(QMouseEvent *event);
    void onPaintBoxMouseUp(QMouseEvent *event);
    void onPaintBoxMouseEnter(QHoverEvent *event);
    void onPaintBoxMouseLeave(QHoverEvent *event);

    QVector<TCbwObject *> mObjects;
    VideoCapture * mVideoCapture;

    TCbwObject *mCurrentObject;
public:
    TBaseGraphForm(QObject *parent = nullptr);
    ~TBaseGraphForm();
};

#endif
