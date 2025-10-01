#ifndef DRLOG_H
#define DRLOG_H

#include <QString>
#include <QDateTime>
#include <QFileInfo>

class DrLogStream
{
    QString str;
    QTextStream *os;

public:
    DrLogStream()
    {
        str = "";
        os = new QTextStream(&str);
    }

    ~DrLogStream()
    {
        delete os;
    }

    QString toString()
    {
        return str;
    }

    QTextStream &Clear()
    {
        str = "";
        if (os)
        {
            os->flush();
            delete os;
        }
        os = new QTextStream(&str);

        return *os;
    }
    QObject *qmlRootObject = nullptr;
};
extern DrLogStream globalLogStreamData;

void onlyLogForQml_ToConsole(QString message, QString location, QString type);
void doOutput(QTextStream &os, QtMsgType type, QString file, int line, QString function);

#define drInfo(msg) doOutput((globalLogStreamData.Clear() << msg), QtInfoMsg, __FILE__, __LINE__, __FUNCTION__)
#define drDebug(msg) doOutput((globalLogStreamData.Clear() << msg), QtDebugMsg, __FILE__, __LINE__, __FUNCTION__)
#define drWarning(msg) doOutput((globalLogStreamData.Clear() << msg), QtWarningMsg, __FILE__, __LINE__, __FUNCTION__)
#define drCritical(msg) doOutput((globalLogStreamData.Clear() << msg), QtCriticalMsg, __FILE__, __LINE__, __FUNCTION__)
#define drError(msg) doOutput((globalLogStreamData.Clear() << msg), QtCriticalMsg, __FILE__, __LINE__, __FUNCTION__)
#define drFatal(msg) doOutput((globalLogStreamData.Clear() << msg), QtFatalMsg, __FILE__, __LINE__, __FUNCTION__)

#endif // DRAPP_H
