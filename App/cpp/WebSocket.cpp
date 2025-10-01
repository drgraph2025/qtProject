#include "WebSocket.h"
#include "DrLog.h"

WebSocketClient::WebSocketClient(QObject *parent)
    : QObject(parent)
    , m_wssClient(new QWebSocket())
{
    m_isConnected = false;
    connect(m_wssClient, &QWebSocket::connected, this, &WebSocketClient::onConnected);
    connect(m_wssClient, &QWebSocket::disconnected, this, &WebSocketClient::onDisconnected);
    connect(m_wssClient, QOverload<QAbstractSocket::SocketError>::of(&QWebSocket::errorOccurred),
            this, &WebSocketClient::onError);
    connect(m_wssClient, &QWebSocket::textMessageReceived,
            this, &WebSocketClient::textMessageReceived);
}

WebSocketClient::~WebSocketClient()
{
    m_wssClient->deleteLater();
}

void WebSocketClient::connectToServer(const QUrl& url)
{
    if(m_isConnected)
        disconnectFromServer();
    m_wssClient->open(url);
}

void WebSocketClient::disconnectFromServer()
{
    if (!m_isConnected)
        return;
    m_wssClient->close();
}

void WebSocketClient::onConnected()
{
    drDebug("WebSocket connected to:" << m_wssClient->requestUrl().toString());
    m_isConnected = true;
    emit connected();
}

void WebSocketClient::onDisconnected()
{
    drDebug("WebSocket disconnected");
    emit disconnected();
    m_isConnected = false;
}

void WebSocketClient::onError(QAbstractSocket::SocketError error)
{
    drDebug("WebSocket error:" << error << m_wssClient->errorString());
    // emit error(m_wssClient->errorString());
}

void WebSocketClient::sendMessage(const QString& message)
{
    if (m_wssClient->state() == QAbstractSocket::ConnectedState) {
        m_wssClient->sendTextMessage(message);
    }
}

void WebSocketClient::sendMessage(const QJsonObject& json)
{
    sendMessage(QJsonDocument(json).toJson(QJsonDocument::Compact));
}
