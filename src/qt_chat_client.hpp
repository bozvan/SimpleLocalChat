#pragma once

#include <QObject>
#include <QString>
#include <string>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

class QtChatClient : public QObject {
    Q_OBJECT

public:
    explicit QtChatClient(boost::asio::io_context& io_context, QObject* parent = nullptr);

    void DoConnect(const tcp::endpoint& endpoint);
    void DoWrite(std::string msg);

signals:
    void messageReceived(const QString& message);
    void statusMessage(const QString& status);
    void onlineInfo(short online);
    void repeatConnection(bool connection);

private:
    void DoRead();

    boost::asio::io_context& io_context_;
    tcp::socket socket_;
    boost::asio::streambuf buffer_;
};