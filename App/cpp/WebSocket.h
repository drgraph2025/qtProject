#ifndef DR_WEBSOCKET_H
#define DR_WEBSOCKET_H
#ifdef DRGRAPH_WEBSOCKET
    #include <QObject>
    #include <QtWebSockets/QtWebSockets>
    #include <QUrl>

    class DrJson;
    class WebSocketClient : public QObject
    {
        Q_OBJECT

    public:
        explicit WebSocketClient(QObject *parent = nullptr);
        ~WebSocketClient();

        void connectToServer(const QUrl& url);
        void sendMessage(const QString& message);
        void sendMessage(const QJsonObject& json);
        void disconnectFromServer();

    signals:
        void connected();
        void disconnected();
        void textMessageReceived(const QString& message);
        void error(const QString& errorString);

    private slots:
        void onConnected();
        void onDisconnected();
        void onError(QAbstractSocket::SocketError error);

    private:
        QWebSocket* m_wssClient;
        bool m_isConnected;
    };
#endif // DRGRAPH_WEBSOCKET
#endif
