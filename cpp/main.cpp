/**
编译：
cd D:/Qt/HuskarUI/output/build; $env:PATH = "D:/Program/QT/Tools/mingw1310_64/bin;$env:PATH"; D:/Program/QT/Tools/mingw1310_64/bin/mingw32-make.exe -j12

链接
clear; D:/Program/QT/Tools/mingw1310_64/bin/mingw32-make -j12

运行：
clear; d:/Qt/HuskarUI/output/bin/DrGraph.exe

链接与运行
clear; D:/Program/QT/Tools/mingw1310_64/bin/mingw32-make; d:/Qt/HuskarUI/output/bin/DrGraph.exe
 */
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickWindow>
#include <QFileInfo>
#include <QTimer>

#include "App/cpp/Common/THelper.h"
#include "DrApp.h"
#include "DrLog.h"

#if defined(DRGRAPH_APP)
    #include "App/cpp/MainForm.h"
    #include <opencv2/core/core.hpp>
    #include <opencv2/highgui/highgui.hpp>
    #include <opencv2/imgproc/imgproc.hpp>
    using namespace cv;
#endif
QQuickWindow * qmlMainWindow = nullptr;

int main(int argc, char *argv[])
{
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);
    QQuickWindow::setDefaultAlphaBuffer(true);

    QGuiApplication app(argc, argv);
    app.setOrganizationName("MenPenS");
    app.setApplicationName("DrUI");
    app.setWindowIcon(QIcon(":/DrGraph/resources/images/DrGraph.ico"));
    app.setApplicationDisplayName("DrGraph Application");
    app.setApplicationVersion(DrApp::libVersion());
    THelper::InitApp(&app);
    QGuiApplication::setDesktopSettingsAware(true);
    // DrApp::applicationPath = QCoreApplication::applicationDirPath();
    drWarning(QGuiApplication::applicationDirPath());

    // Mat image = cv::imread("D:/1.png");
    // imshow("1.png", image);
    // waitKey(0);
    QQmlApplicationEngine engine;
    DrApp::initialize(&engine);;
#if defined(DRGRAPH_APP)
    DrApp::MainWindow = new TMainForm(engine);
    // 将TMainForm对象暴露给QML，命名为"mainWindow"
    engine.rootContext()->setContextProperty("appMainWindow", DrApp::MainWindow);
    drInfo("TMainForm对象已暴露给QML，命名为'appMainWindow'");
#endif// CustomTheme::instance()->registerAll();

    const QUrl url("qrc:/DrGraph/qml/DrGraph.qml");
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
        &app, [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        }, Qt::QueuedConnection);
    engine.load(url);
    drInfo("----------------- QML window created -------------------");

    auto objs = engine.rootObjects();
    if (!objs.isEmpty()) {
        globalLogStreamData.qmlRootObject = objs.first();
        drInfo("QML界面构造完毕...");
        drDebug("QML界面构造完毕...");
    }
    return app.exec();
}
