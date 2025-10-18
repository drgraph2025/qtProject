#include "BaseGraphForm.h"
#include "DrLog.h"
#include "CbwObjects/MetaUnit.h"
#include <QImage>

TBaseGraphForm::TBaseGraphForm(QObject *parent) : QObject()
{
    mIndex = -1;
    mCurrentObject = nullptr;
    QString mp4FileName = "D:/1.mp4";
    mVideoCapture = new VideoCapture(mp4FileName.toStdString());
    if(!mVideoCapture->isOpened()) {
        drError("无法打开视频文件: " << mp4FileName);
        return;
    }
}

TBaseGraphForm::~TBaseGraphForm()
{
    if(mVideoCapture) {
        mVideoCapture->release();
        delete mVideoCapture;
        mVideoCapture = nullptr;
    }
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
    cv::Mat mFrame;
    if(!mVideoCapture->read(mFrame)) {
        drError("无法读取视频帧");
        return;
    }

    // 将 OpenCV 帧转换为 QImage 并绘制到 painter
    cv::Mat rgbFrame;
    QImage::Format qformat = QImage::Format_Invalid;
    if (mFrame.channels() == 3) {
        cv::cvtColor(mFrame, rgbFrame, cv::COLOR_BGR2RGB);
        qformat = QImage::Format_RGB888;
    } else if (mFrame.channels() == 4) {
        cv::cvtColor(mFrame, rgbFrame, cv::COLOR_BGRA2RGBA);
        qformat = QImage::Format_RGBA8888;
    } else {
        rgbFrame = mFrame;
        qformat = QImage::Format_Grayscale8;
    }

    QImage image(rgbFrame.data, rgbFrame.cols, rgbFrame.rows, rgbFrame.step, qformat);
    QImage imageCopy = image.copy(); // 复制确保内存生命周期安全

    int w = painter->device()->width();
    int h = painter->device()->height();
    QImage scaled = imageCopy.scaled(w, h, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    int x = (w - scaled.width()) / 2;
    int y = (h - scaled.height()) / 2;
    painter->drawImage(QPoint(x, y), scaled);

    for(TCbwObject *object : mObjects) {
        object->Paint(painter);
    }
}

void TBaseGraphForm::onPaintBoxMouseDown(QMouseEvent *event) {
    if(event->button() == Qt::LeftButton) {
        if(!mCurrentObject)
            mCurrentObject = new TLine();
        mCurrentObject->addPoint(event->pos());
        if(mCurrentObject->isCompleted()) {
            mObjects.append(mCurrentObject);
            mCurrentObject = nullptr;
            // drInfo("添加对象成功，共有 " << mObjects.size() << " 个对象");
        }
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
