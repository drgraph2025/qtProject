#ifndef DRGRAPH_MAINFORM_H
#define DRGRAPH_MAINFORM_H
#include <QObject>
#include "DrApp.h"
class WebSocketClient;
class TMainForm : public TForm
{
    WebSocketClient *wssClient;

public:
    TMainForm();
    ~TMainForm();

    virtual QString onUIClick(const int tag, const QString message);
};

#endif
