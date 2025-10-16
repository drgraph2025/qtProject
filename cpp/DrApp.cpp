#include <QFile>
#include <QQmlContext>
#include <QGuiApplication>
#include "DrApp.h"
#include "DrLog.h"

#ifdef BUILD_HUSKARUI_ON_DESKTOP_PLATFORM
#include <QWKQuick/qwkquickglobal.h>
#endif

#include <QtGui/QFontDatabase>
QString TForm::onUIClick(const int tag, const QString message)
{ 
    return QString("Under development"); 
}

TForm * DrApp::MainWindow = nullptr;
DrApp::~DrApp()
{

}

QString DrApp::libVersion()
{
    return "1.0.9.14";
}

DrApp *DrApp::instance()
{
    static DrApp *ins = new DrApp;
    return ins;
}

DrApp *DrApp::create(QQmlEngine *, QJSEngine *)
{
    /*! 移除Qt窗口的暗黑模式, 但会造成`QGuiApplication::styleHints()->colorScheme()`失效, 暂时不使用 */
/*
#if QT_VERSION >= QT_VERSION_CHECK(6, 5, 0) && defined(Q_OS_WIN)
    using QWindowsApplication = QNativeInterface::Private::QWindowsApplication;
    auto nativeWindowsApp = dynamic_cast<QWindowsApplication *>(QGuiApplicationPrivate::platformIntegration());
    if (nativeWindowsApp)
        nativeWindowsApp->setDarkModeHandling(QWindowsApplication::DarkModeStyle);
#endif
*/

    return instance();
}

DrApp::DrApp(QObject *parent)
    : QObject{parent}
{

}
QString DrApp::getPath(QString type)
{
    QString path = "";
    if(type == "app")
        path = QGuiApplication::applicationDirPath();
    path = path.replace("\\", "/");
    if(path.length() > 0 && path.endsWith("/") == false)
        path += "/";
    path = "file:///" + path;
    return path;
}
void DrApp::initialize(QQmlApplicationEngine *engine)
{
#ifdef BUILD_HUSKARUI_ON_DESKTOP_PLATFORM
    QWK::registerTypes(engine);
#endif

    QString iconFile = ":/DrGraph/resources/font/DrUI-Icons.ttf";
    QFile fontFile(iconFile);
    if (!fontFile.exists()) {
        qDebug() << "Font resource file " << iconFile << "does not exist";
    }
    int id = QFontDatabase::addApplicationFont(iconFile);  // 将指定的字体文件添加到应用程序的字体数据库中，使得应用程序可以使用该字体
    if(id == -1)
        qDebug() << "Failed to load font" << iconFile;
    else
        qDebug() << "Loaded font" << iconFile;
    engine->rootContext()->setContextProperty("DrApp", DrApp::instance());
}

void DrApp::logInQml(const QString message, const QString location, const QString type)
{
    onlyLogForQml_ToConsole(message, location, type);
    // qDebug() << "DrApp logInQml:" << message << "type:" << type;
}

QString DrApp::clickInQml(const int tag, const QString message) {
    if(DrApp::MainWindow)
        return DrApp::MainWindow->onUIClick(tag, message);
    onlyLogForQml_ToConsole(message, "QML", "info");
    return "No MainWindow, return default value";
}

void DrApp::notifyObjectLoaded(int index, const QString &objectName, QObject *object)
{
    if(DrApp::MainWindow)
        DrApp::MainWindow->notifyObjectLoaded(index, objectName, object);
    // drWarning(QString("收到QML通知：PaintBox组件已加载，索引: %1, objectName: %2").arg(index).arg(objectName));
    
    // // 立即查找并保存PaintBox对象
    // QObject *paintBox = mMainWindow->findChild<QObject*>(objectName);
    // if (paintBox) {
    //     drInfo(QString("成功获取到%1对象").arg(objectName));
    //     this->paintBox = paintBox;
        
    //     // 这里可以执行任何需要在PaintBox加载后进行的操作
    //     drInfo("PaintBox对象已保存，可用于后续操作");
    // } else {
    //     drError(QString("通知后仍未找到%1对象").arg(objectName));
    // }
}
