#include "qt_chat_client.hpp"
#include <istream>

QtChatClient::QtChatClient(boost::asio::io_context& io_context, QObject* parent)
    : QObject(parent), io_context_(io_context), socket_(io_context) 
{
}

void QtChatClient::DoConnect(const tcp::endpoint& endpoint) {
    socket_.async_connect(endpoint,
        [this](const boost::system::error_code& connect_error) {
            if (!connect_error) {   
                emit statusMessage("Connected to server!");
                DoRead();
            } else {
                emit statusMessage("Connect failed: " + QString::fromStdString(connect_error.message()));
                emit repeatConnection(false);
            }
        }
    );
}

void QtChatClient::DoRead() {
    boost::asio::async_read_until(socket_, buffer_, '\n', 
        [this](const boost::system::error_code read_error, std::size_t bytes_transferred) {
            if (!read_error) {
                std::istream is(&buffer_);
                std::string line;
                std::getline(is, line);

                QString qline = QString::fromStdString(line);
                if (qline.startsWith("__Online__"))
                {
                    short online = std::stoi(qline.remove(0, 10).toStdString());
                    emit onlineInfo(online);
                    DoRead();
                }
                else
                {
                    emit messageReceived(QString::fromStdString(line));   
                    DoRead();
                }
            } else {
                emit statusMessage("The message wasn't read! Error: " + QString::fromStdString(read_error.message()));
            }
        }
    );  
}

void QtChatClient::DoWrite(std::string msg) {
    msg += "\n";
    boost::asio::async_write(socket_, boost::asio::buffer(msg), 
        [this](const boost::system::error_code &error_, [[maybe_unused]] std::size_t bytes_transferred) {
            if (!error_) {
                // "The message has been sent!"
            } else {
                emit statusMessage("Sending error: " + QString::fromStdString(error_.message()));
            }
        }
    );
}