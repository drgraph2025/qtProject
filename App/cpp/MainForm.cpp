#include "MainForm.h"
#include "DrLog.h"
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickView>
#ifdef DRGRAPH_WEBSOCKET
    #include "WebSocket.h"
#endif  

TMainForm::TMainForm(QQmlApplicationEngine& engine) : TForm()
{
    mEngine = &engine;
#ifdef DRGRAPH_WEBSOCKET
    mWssClient = new WebSocketClient(this);
#endif
    drInfo("TMainForm初始化成功");
    mMainWindow = nullptr;
    // 延迟获取QML对象，确保QML已经完全加载
    QTimer::singleShot(1000, this, [this]() {
        auto rootObjects = mEngine->rootObjects();
        if (rootObjects.isEmpty()) {
            drError("未找到QML根对象");
            return;
        }
        mMainWindow = dynamic_cast<QWindow *>(rootObjects.first());
        if(mMainWindow)
            drInfo("找到QML根对象");
        else
            drError("QML根对象不是QWindow类型");
    });
}

TMainForm::~TMainForm()
{
#ifdef DRGRAPH_WEBSOCKET
    delete mWssClient;
#endif
}

void TMainForm::notifyObjectLoaded(int index, const QString &objectName, QObject *object)
{
    if (object) {
        TBaseGraphForm * destForm = nullptr;
        ITER(mGraphForms) {
            if((*it)->getIndex() == index) {
                destForm = *it;
                break;
            }
        }
        if(!destForm) {
            destForm = new TBaseGraphForm(nullptr);
            destForm->setIndex(index);
            mGraphForms.push_back(destForm);
        }
        if (objectName.startsWith("PaintBox_"))
            destForm->setPaintbox(dynamic_cast<PaintBox *>(object));
        else if (objectName.startsWith("TabButton_")) 
            destForm->setTabButton(object);
    } else {
        drWarning(QString("收到通知但object参数为空，objectName: %1").arg(objectName));
    }
}
QString TMainForm::onUIClick(const int tag, const QString message)
{
    if (message.contains(".")) {
        QString type = message.split(".")[0];
        QString kind = message.split(".")[1];
#ifdef DRGRAPH_WEBSOCKET
        if (type == "wss") {    // WebSocket
            if (kind == "connect")
                mWssClient->connectToServer(QUrl("ws://192.168.10.11:8765"));
            if (kind == "disConnect")
                mWssClient->disconnectFromServer();
            if (kind == "dir")
            {
                QJsonObject json;
                json["type"] = "file";
                QJsonObject payload;
                payload["command"] = "dir";
                payload["path"] = "/";
                json["data"] = payload;
                mWssClient->sendMessage(json);
            }
        } else 
#endif // DRGRAPH_WEBSOCKET
        if (type == "system") {    // 系统命令
            if(kind == "clearlog") {    // 清除日志
                // 添加空值检查，确保qmlRootObject已初始化
                if(globalLogStreamData.qmlRootObject) {
                    // 使用与DrLog.cpp中相同的调用模式
                    QMetaObject::invokeMethod(globalLogStreamData.qmlRootObject, "clearLog",
                            Qt::AutoConnection);
                } else {
                    drInfo("qmlRootObject未初始化，无法调用clearLog方法");
                }
            }
        }
        
        else if (type == "debug") { // 调试
            if(kind == "getqml") {  // 获取QML对象
            }
            drWarning("未知的UI点击：" << message);
        }
    } else {
        drInfo("未知的UI点击：" << message);
    }
    return "Success";
}
