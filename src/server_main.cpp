#include <iostream>
#include <thread>
#include <memory>
#include <boost/asio.hpp>
#include <windows.h>

using boost::asio::ip::tcp;

class Session : public std::enable_shared_from_this<Session>
{
public:
    explicit Session(tcp::socket socket) : socket_(std::move(socket)) {}

    void Start()
    {
        DoRead();
    }

private:
    tcp::socket socket_;
    boost::asio::streambuf buffer_;

    void DoRead()
    {
        auto self(shared_from_this());

        boost::asio::async_read_until(socket_, buffer_, '\n', 
            [this, self](const boost::system::error_code& read_error, std::size_t byte_transferred)
            {
                if (!read_error)
                {
                    std::istream is(&buffer_);
                    std::string line;
                    std::getline(is, line);

                    std::cout << "OK" << "\n";
                    std::cout << "Message from client is '" << line << "'\n";
                    
                    line += "\n";
                    boost::asio::async_write(socket_, boost::asio::buffer(line),
                        [this, self](const boost::system::error_code &write_error, [[maybe_unused]] std::size_t bytes_transferred)
                        {
                            if (!write_error) 
                            {
                                std::cout << "Echo sent successfully!" << std::endl;
                                DoRead();
                            }
                        }
                    );
                }
                else
                {
                    std::cout << "Client disconnected or error: " << read_error.message() << "\n";
                }
            }
        );
    }
};

class ChatServer
{
public:
    explicit ChatServer(boost::asio::io_context &io, short port) : 
        socket_(io), acceptor_(io, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) 
    {
        DoAccept();
    }
private:
    tcp::socket socket_;
    tcp::acceptor acceptor_;

    void DoAccept()
    {
        acceptor_.async_accept(socket_, 
            [this](const boost::system::error_code &error)
            {
                if (!error)
                {
                    auto session = std::make_shared<Session>(std::move(socket_));
                    session->Start();
                }
                else
                {
                    std::cout << "Acceptor error: " << error.message() << "\n";
                }
                DoAccept();
            }
        );
    }
};

int main()
{   
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    boost::asio::io_context io;
    ChatServer chat_server = ChatServer(io, 4242);
    
    io.run();
    return 0;
}