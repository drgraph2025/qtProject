#include "MainForm.h"
#include "DrLog.h"
#include "WebSocket.h"
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQuickItem>
#include <QQuickView>

TMainForm::TMainForm(QQmlApplicationEngine& engine) : TForm()
{
    mEngine = &engine;
    mWssClient = new WebSocketClient(this);
    drInfo("TMainForm初始化成功");
    mMainWindow = nullptr;
    // 延迟获取QML对象，确保QML已经完全加载
    QTimer::singleShot(1000, this, [this]() {
        // this->getQMLObjects();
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
    delete mWssClient;
}

void TMainForm::notifyObjectLoaded(int index, const QString &objectName, QObject *object)
{
    drWarning(QString("收到QML通知：对象已加载，索引: %1, objectName: %2").arg(index).arg(objectName));
    
    // 直接使用传入的object参数
    if (object) {
        drInfo(QString("成功通过参数获取到%1对象").arg(objectName));
        
        // 根据objectName判断是哪种对象，进行相应的处理
        if (objectName.contains("dynamicPaintBoxControl_")) {
            this->paintBox = object;
            drInfo("PaintBox对象已保存，可用于后续操作");
        }
        // 可以添加其他对象类型的处理逻辑
    } else {
        drWarning(QString("收到通知但object参数为空，objectName: %1").arg(objectName));
    }
}

void TMainForm::getQMLObjects()
{
    if(!mMainWindow) {
        drError("未找到QML根窗口");
        return;
    }
    // 直接从根窗口查找dynamicPaintBoxControl_0
    QObject *paintBox = mMainWindow->findChild<QObject*>("dynamicPaintBoxControl_0");
    if (paintBox) {
        drInfo("成功获取到 dynamicPaintBoxControl_0 对象");
    } else {
        drError("未找到 dynamicPaintBoxControl_0 对象，尝试查找所有子对象...");
        
        // 添加调试信息：递归查找所有名为dynamicPaintBoxControl_0的对象
        QList<QObject*> allFound = mMainWindow->findChildren<QObject*>("dynamicPaintBoxControl_0");
        drInfo(QString("递归查找结果：找到 %1 个dynamicPaintBoxControl_0对象").arg(allFound.count()));
        
        // 调试：检查tabView下的对象
        QObject *tabView = mMainWindow->findChild<QObject*>("tabView");
        if (tabView) {
            drInfo("开始检查tabView下的对象...");
            // 递归查找tabView下所有名为dynamicPaintBoxControl_0的对象
            QList<QObject*> tabViewFound = tabView->findChildren<QObject*>("dynamicPaintBoxControl_0");
            drInfo(QString("tabView下递归查找结果：找到 %1 个dynamicPaintBoxControl_0对象").arg(tabViewFound.count()));
            
            // 检查tabView下所有具有objectName的对象
            drInfo("列出tabView下所有具有objectName的对象：");
            QList<QObject*> tabViewChildren = tabView->findChildren<QObject*>();
            for (auto child : tabViewChildren) {
                if (!child->objectName().isEmpty()) {
                    drInfo(QString("对象路径: %1, 类名: %2, objectName: %3").arg(
                        child->objectName(),
                        child->metaObject()->className(),
                        child->objectName()));
                }
            }
            
            // 尝试方法6：获取当前活动的Tab内容
            drInfo("尝试直接获取当前活动的Tab内容...");
            QObject *contentItem = nullptr;
            
            // 尝试访问Repeater的delegate实例
            QObject *__content = tabView->findChild<QObject*>("__content");
            if (__content) {
                QObject *repeater = __content->findChild<QObject*>("Repeater");
                if (repeater) {
                    // 尝试直接通过QML方法获取Loader实例
                    drInfo("尝试通过QML引擎获取Repeater的delegate实例...");
                    
                    // 尝试获取tabView的currentIndex
                    QVariant currentIndex = tabView->property("currentIndex");
                    if (currentIndex.isValid()) {
                        int index = currentIndex.toInt();
                        drInfo(QString("当前活动Tab索引: %1").arg(index));
                        
                        // 尝试通过Repeater的model创建或访问delegate
                        QVariant model = repeater->property("model");
                        if (model.isValid()) {
                            drInfo("成功获取到Repeater的model属性");
                        }
                    }
                }
            }
        }
    }
    // 获取tabView对象
    QObject *tabView = mMainWindow->findChild<QObject*>("tabView");
    if (tabView) {
        drInfo("成功获取到tabView对象");
        
        // 获取Tab数据模型 - 通过ListView获取其model属性
        QObject *__tabView = tabView->findChild<QObject*>("__tabView");
        if (__tabView) {
            drInfo("成功获取到 __tabView 对象");
            QObject *tabModel = __tabView->property("model").value<QObject*>();
            if (tabModel) {
                drInfo("成功获取到 model 对象");
            } else {
                drError("未找到 model 对象");
            }
        } else {
            drError("未找到__tabView对象");
        }
        
        // 获取第一个Tab（页面1）的内容
        // 根据DrTabView.qml的实现，内容在__content对象内部的Repeater中
        QObject *contentLoader = nullptr;
        
        // 先查找__content对象
        QObject *__content = tabView->findChild<QObject*>("__content");
        if (__content) {
            drInfo("成功获取到 __content 对象");
            
            // 添加调试信息：列出__content的所有直接子对象
            QObjectList directChildren = __content->children();
            drInfo(QString("__content对象有 %1 个直接子对象").arg(directChildren.count()));
            
            // 尝试方法1：查找Repeater对象并访问其delegate实例
            QObject *repeater = __content->findChild<QObject*>("Repeater");
            if (repeater) {
                drInfo("成功找到 Repeater 对象");
                
                // 尝试通过itemAt方法获取第0个Loader实例
                QVariant returnedValue;
                bool success = QMetaObject::invokeMethod(repeater, "itemAt", 
                                                       Q_RETURN_ARG(QVariant, returnedValue),
                                                       Q_ARG(QVariant, 0));
                
                if (success && returnedValue.isValid()) {
                    QObject *itemAtResult = qvariant_cast<QObject*>(returnedValue);
                    if (itemAtResult) {
                        drInfo(QString("通过itemAt(0)获取到对象，类名: %1, objectName: %2").arg(
                            itemAtResult->metaObject()->className(), itemAtResult->objectName()));
                        // 检查是否是Loader类型
                        if (QString(itemAtResult->metaObject()->className()).contains("Loader")) {
                            contentLoader = itemAtResult;
                            drInfo("成功通过itemAt获取到Loader对象");
                        }
                    } else {
                        drInfo("itemAt(0)返回nullptr，尝试其他方法...");
                    }
                } else {
                    drInfo("无法调用itemAt方法，尝试直接访问Repeater的子对象...");
                    // 尝试查找Repeater的子对象
                    QObjectList repeaterChildren = repeater->children();
                    drInfo(QString("Repeater 对象有 %1 个子对象").arg(repeaterChildren.count()));
                    for (auto child : repeaterChildren) {
                        drInfo(QString("Repeater 子对象类名: %1, objectName: %2").arg(child->metaObject()->className()).arg(child->objectName()));
                    }
                }
            }
            
            // 尝试方法2：查找所有Loader类型的对象（不使用objectName）
            if (!contentLoader) {
                drInfo("尝试通过类名查找Loader对象...");
                QList<QObject*> allChildren = __content->findChildren<QObject*>();
                drInfo(QString("__content对象及其子对象共有 %1 个对象").arg(allChildren.count()));
                
                for (auto child : allChildren) {
                    QString className = child->metaObject()->className();
                    QString objectName = child->objectName();
                    drInfo(QString("子对象类名: %1, objectName: %2").arg(className).arg(objectName));
                    
                    // 检查是否是Loader类型
                    if (className.contains("Loader") || className.contains("QQuickLoader")) {
                        drInfo("找到Loader类型的对象");
                        // 检查是否有index属性
                        if (child->property("index").isValid()) {
                            int index = child->property("index").toInt();
                            drInfo(QString("Loader对象的index属性值: %1").arg(index));
                            if (index == 0 || contentLoader == nullptr) { // 如果找到索引为0的，或者还没找到任何Loader，则使用它
                                contentLoader = child;
                                drInfo(QString("选中Loader对象，index值: %1").arg(index));
                                if (index == 0) break; // 如果找到索引为0的，直接使用
                            }
                        }
                    }
                }
            }
            
            // 尝试方法3：直接查找objectName为"__contentLoader"的对象
            if (!contentLoader) {
                drInfo("尝试直接查找__contentLoader对象...");
                QList<QObject*> namedLoaders = __content->findChildren<QObject*>("__contentLoader");
                drInfo(QString("找到 %1 个objectName为__contentLoader的对象").arg(namedLoaders.count()));
                if (!namedLoaders.isEmpty()) {
                    contentLoader = namedLoaders.first();
                    drInfo("使用第一个__contentLoader对象");
                }
            }
            
            // 尝试方法4：查找所有具有sourceComponent属性的对象（Loader通常有这个属性）
            if (!contentLoader) {
                drInfo("尝试查找具有sourceComponent属性的对象...");
                QList<QObject*> allChildren = __content->findChildren<QObject*>();
                for (auto child : allChildren) {
                    if (child->property("sourceComponent").isValid()) {
                        drInfo("找到具有sourceComponent属性的对象");
                        contentLoader = child;
                        break;
                    }
                }
            }
            
            // 尝试方法5：通过tabView的属性直接获取当前内容
            if (!contentLoader) {
                drInfo("尝试通过tabView直接获取当前页面内容...");
                // 尝试访问tabView的currentItem或currentContent属性
                if (tabView->property("currentItem").isValid()) {
                    contentLoader = tabView->property("currentItem").value<QObject*>();
                    drInfo("通过currentItem属性获取内容");
                } else if (tabView->property("currentContent").isValid()) {
                    contentLoader = tabView->property("currentContent").value<QObject*>();
                    drInfo("通过currentContent属性获取内容");
                } else if (tabView->property("contentItem").isValid()) {
                    contentLoader = tabView->property("contentItem").value<QObject*>();
                    drInfo("通过contentItem属性获取内容");
                }
            }
            
            // 最终调试信息
            if (contentLoader) {
                drInfo(QString("成功获取到Loader对象，类名: %1, objectName: %2").arg(
                    contentLoader->metaObject()->className(), 
                    contentLoader->objectName()));
            } else {
                drError("所有方法都未能找到Loader对象");
            }
        } else {
            drError("未找到__content对象");
        }
        
        if (contentLoader) {
            drInfo("成功获取到第一个页面的Loader对象");
            
            // 获取Loader的item（即canvasComponent创建的对象）
            QObject *canvasItem = contentLoader->property("item").value<QObject*>();
            if (canvasItem) {
                drInfo("成功获取到canvasComponent创建的对象");
                
                // 在canvasItem中查找PaintBox对象
                QObject *paintBox = nullptr;
                
                // 方法1：通过objectName="dynamicPaintBoxControl_0"查找
                paintBox = canvasItem->findChild<QObject*>("dynamicPaintBoxControl_0");
                if (paintBox) {
                    drInfo("成功通过dynamicPaintBoxControl_0获取到PaintBox对象");
                } else {
                    // 方法2：通过canvasControl id查找
                    paintBox = canvasItem->findChild<QObject*>("canvasControl");
                    if (paintBox) {
                        drInfo("成功通过canvasControl获取到PaintBox对象");
                    } else {
                        drError("未找到PaintBox对象，尝试查找所有子对象...");
                        // 调试：列出canvasItem的所有子对象
                        QList<QObject*> canvasChildren = canvasItem->children();
                        drInfo(QString("canvasItem有 %1 个子对象").arg(canvasChildren.count()));
                        for (auto child : canvasChildren) {
                            drInfo(QString("canvas子对象类名: %1, objectName: %2").arg(
                                child->metaObject()->className(), 
                                child->objectName()));
                        }
                    }
                }
                
                if (paintBox) {
                    // 保存PaintBox引用供后续使用
                    this->paintBox = paintBox;
                    
                    // 示例：调用PaintBox的方法
                    // QMetaObject::invokeMethod(paintBox, "someMethod");
                }
            } else {
                drError("未找到canvasComponent的item对象");
            }
        } else {
            drError("未找到第一个页面的Loader对象");
        }
    } else {
        drError("未找到tabView对象");
    }
}

QString TMainForm::onUIClick(const int tag, const QString message)
{
    // drInfo("点击了UI元素：" << message);
    if (message.contains("."))
    {
        QString type = message.split(".")[0];
        QString kind = message.split(".")[1];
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
        }
        else if (type == "system") {    // 系统命令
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
                this->getQMLObjects();
                return "正在获取QML对象...";
            }
        }
    } else {
        drInfo("未知的UI点击：" << message);
    }
    return "Success";
}
