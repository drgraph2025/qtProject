#ifndef DRGRAPH_MAINFORM_H
#define DRGRAPH_MAINFORM_H
#include <QObject>
#include <QTimer>
#include <QQmlApplicationEngine>
#include <QWindow>
#include "DrApp.h"
#include <QVector>

#include "BaseGraphForm.h"

class WebSocketClient;
class TMainForm : public TForm
{
    Q_OBJECT
#ifdef DRGRAPH_WEBSOCKET
    WebSocketClient *mWssClient;
#endif
    QQmlApplicationEngine * mEngine;
    QWindow *mMainWindow;

    QVector<TBaseGraphForm *> mGraphForms;
public:
    TMainForm(QQmlApplicationEngine& engine);
    ~TMainForm();

    virtual QString onUIClick(const int tag, const QString message);
    
    // 由QML调用的方法，用于通知对象已加载
    Q_INVOKABLE virtual void notifyObjectLoaded(int index, const QString &objectName, QObject *object = nullptr);
};

#endif
