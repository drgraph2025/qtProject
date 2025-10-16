#include <QGuiApplication>
#include <QThread>
#include "DrLog.h"

DrLogStream globalLogStreamData;
const QString srcRootPath = "D:/Qt/HuskarUI/drgraph/";
void onlyLogForQml_ToConsole(QString str, QString locaiton, QString type) {
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString typeStr = type.toUpper();
    QString colorCode;

    if (typeStr == "DEBUG") {
        typeStr = "调试";
        colorCode = "\033[36m"; // Cyan	#00FFFF
    } else if (typeStr == "WARNING") {
        typeStr = "警告";
        colorCode = "\033[33m"; // Yellow	#FFFF00
    } else if (typeStr == "ERROR" || typeStr == "CRITICAL") {
        typeStr = "错误";
        colorCode = "\033[31m"; // Red	#FF0000
    } else if (typeStr == "FATAL") {
        typeStr = "灾难";
        colorCode = "\033[35m"; // Magenta	#FF00FF
    } else {
        typeStr = "信息";
        colorCode = "\033[32m"; // Green	#00FF00
    }
    // 重置颜色代码
    QString resetCode = "\033[0m";
    QTextStream stream(stdout);
    stream << QString("%1%2 | %3 | %4%5 @%6")
                  .arg(colorCode)
                  .arg(timestamp)
                  .arg(typeStr)
                  .arg(str)
                  .arg(resetCode)
                  .arg(locaiton)
           << Qt::endl;
    fflush(stdout);
}
void doOutput(QTextStream &os, QtMsgType type, QString file, int line, QString function)
{
    QString str = os.readAll();
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString typeStr;
    QString colorCode;

    switch (type)
    {
    case QtDebugMsg:
        typeStr = "调试";
        colorCode = "\033[36m"; // Cyan	#00FFFF
        break;
    case QtWarningMsg:
        typeStr = "警告";
        colorCode = "\033[33m"; // Yellow	#FFFF00
        break;
    case QtCriticalMsg:
        typeStr = "错误";
        colorCode = "\033[31m"; // Red	#FF0000
        break;
    case QtFatalMsg:
        typeStr = "灾难";
        colorCode = "\033[35m"; // Magenta	#FF00FF
        break;
    case QtInfoMsg:
    default:
        typeStr = "信息";
        colorCode = "\033[32m"; // Green	#00FF00
        break;
    }
    // 重置颜色代码
    QString resetCode = "\033[0m";
    QFileInfo fileInfo(file);
    QString fileName = fileInfo.absoluteFilePath();
    fileName = fileName.replace("\\", "/").replace(srcRootPath, "");
    file = "file://" + fileName;    // file.replace("\\", "/");
    
    QTextStream stream(stdout);
    stream << QString("%1%2 | %3 | %4%5 @%6:%7 (%8)")
                .arg(colorCode)
                .arg(timestamp)
                .arg(typeStr)
                .arg(str)
                .arg(resetCode)
                .arg(file)
                .arg(line)
                .arg(function)
            << Qt::endl;
    fflush(stdout);
    if (globalLogStreamData.qmlRootObject)
    {
        QString threadInfo = QString("thread:%1")
                               .arg(reinterpret_cast<quintptr>(QThread::currentThread()));
        QString logText = QString("%1 @%2:%3 (%4) [%5]")
                              .arg(str)
                              .arg(QFileInfo(file).fileName())
                              .arg(QString::number(line))
                              .arg(function)
                              .arg(threadInfo);
        QMetaObject::invokeMethod(globalLogStreamData.qmlRootObject, "addLog",
                                  Qt::AutoConnection,
                                  QVariant(logText),
                                  QVariant(typeStr.toLower()));
    }
}
