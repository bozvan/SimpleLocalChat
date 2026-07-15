#include <iostream>
#include <thread>
#include <boost/asio.hpp>
#include <windows.h>

using boost::asio::ip::tcp;

class ChatClient
{
private:
    boost::asio::io_context& io_context_;
    tcp::socket socket_;
    boost::asio::streambuf buffer_;

public:
    explicit ChatClient(boost::asio::io_context& io_context) : io_context_(io_context), socket_(io_context) {}
    void DoConnect(const tcp::endpoint& endpoint)
    {
        socket_.async_connect(endpoint,
            [this](const boost::system::error_code& connect_error)
            {
                if (!connect_error)
                {   
                    std::cout << "Connected to server!\n";
                    DoRead();
                }
                else
                {
                    std::cout << "Connect failed: " << connect_error.message() << "\n";
                }
            }
        );
    }

    void DoRead()
    {
        boost::asio::async_read_until(socket_, buffer_, '\n', 
            [this](const boost::system::error_code read_error, std::size_t bytes_transferred)
            {
                if (!read_error)
                {
                    std::istream is(&buffer_);
                    std::string line;
                    std::getline(is, line);

                    std::cout << line << "\n";
                    DoRead();
                }
                else
                {
                    std::cout << "The message wasn`t read! Error: " << read_error.message() << "\n";
                }
            }
        );
    }

    void DoWrite(std::string msg)
    {
        msg += "\n";
        boost::asio::async_write(socket_, boost::asio::buffer(msg), 
            [](const boost::system::error_code &error_, [[maybe_unused]] std::size_t bytes_transferred)
            {
                if (!error_)
                {
                    std::cout << "The message has been sent!\n";
                }
                else
                {
                    std::cout << "Sending error: " << error_.message() << "\n";
                }
            }
        );
    }
};

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    boost::asio::io_context io;
    boost::asio::ip::tcp::endpoint ep(boost::asio::ip::make_address("127.0.0.1"), 4242);
    
    ChatClient chat_client(io);
    chat_client.DoConnect(ep);

    std::thread input_thread(
        [&chat_client]()
        {
            std::string line;
            while (std::getline(std::cin, line))
            {
                if (line == "exit")
                {
                    std::cout << "EXIT\n";
                    break;
                }
                chat_client.DoWrite(line);
            }
        }
    );
    input_thread.detach();

    io.run();

    return 0;
}