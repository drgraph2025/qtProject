#ifndef DRAPP_H
#define DRAPP_H

#include <QtQml/qqml.h>
#include <QQmlApplicationEngine>

#include "DrGraphDefs.h"

class TForm : public QObject {
    Q_OBJECT
public:
    TForm() {}

    virtual QString onUIClick(const int tag, const QString message);

    virtual void notifyObjectLoaded(int index, const QString &objectName, QObject *object = nullptr) {}
};

class DR_EXPORT DrApp : public QObject
{
    Q_OBJECT
    QML_SINGLETON
    QML_NAMED_ELEMENT(DrApp)

public:
    ~DrApp();

    static void initialize(QQmlApplicationEngine *engine);
    Q_INVOKABLE static QString getPath(QString type);

    Q_INVOKABLE static QString libVersion();
    Q_INVOKABLE void logInQml(const QString message, const QString location, const QString type);
    Q_INVOKABLE QString clickInQml(const int tag, const QString message);
    Q_INVOKABLE void notifyObjectLoaded(int index, const QString &objectName, QObject *object = nullptr);

    static DrApp *instance();
    static DrApp *create(QQmlEngine *, QJSEngine *);

    static TForm * MainWindow;

private:
    explicit DrApp(QObject *parent = nullptr);
};

#endif // DRAPP_H
