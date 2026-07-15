#include <QApplication>
#include <thread>
#include <boost/asio.hpp>
#include "mainwindow.hpp"
#include "qt_chat_client.hpp"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    boost::asio::io_context io_context;

    auto work_guard = boost::asio::make_work_guard(io_context);
    auto chat_client = std::make_shared<QtChatClient>(io_context);

    std::thread asio_thread([&io_context]() {
        io_context.run(); // io_context в отдельном фоновом потоке
    });

    MainWindow window(chat_client);
    window.show();

    // Подключение к серверу
    boost::asio::ip::tcp::endpoint ep(boost::asio::ip::make_address("127.0.0.1"), 4242);
    chat_client->DoConnect(ep);

    int result = app.exec();

    work_guard.reset();
    io_context.stop();

    if (asio_thread.joinable()) {
        asio_thread.join();
    }

    return result;
}