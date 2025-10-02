#include "MainForm.h"
#include "DrLog.h"
#include "WebSocket.h"
TMainForm::TMainForm() : TForm()
{
    wssClient = new WebSocketClient(this);
    drInfo("TMainForm初始化成功");
}

TMainForm::~TMainForm()
{
    delete wssClient;
}

QString TMainForm::onUIClick(const int tag, const QString message)
{
    // drInfo("点击了UI元素：" << message);
    if (message.contains("."))
    {
        QString type = message.split(".")[0];
        QString kind = message.split(".")[1];
        if (type == "wss")
        {
            if (kind == "connect")
                wssClient->connectToServer(QUrl("ws://192.168.10.11:8765"));
            if (kind == "disConnect")
                wssClient->disconnectFromServer();
            if (kind == "dir")
            {
                QJsonObject json;
                json["type"] = "file";
                QJsonObject payload;
                payload["command"] = "dir";
                payload["path"] = "/";
                json["data"] = payload;
                wssClient->sendMessage(json);
            }
        }
    } else {
        drInfo("未知的UI点击：" << message);
    }
    return "Success";
}
