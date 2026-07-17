#include <iostream>
#include <thread>
#include <memory>
#include <set>
#include <boost/asio.hpp>
#include <windows.h>

using boost::asio::ip::tcp;

class Session;

class ChatRoom 
{
private:
    std::set<std::shared_ptr<Session>> sessions_;

public:
    void Join(std::shared_ptr<Session> session);
    void Leave(std::shared_ptr<Session> session);
    void Deliver(const std::string& msg, std::shared_ptr<Session> author);
};

class Session : public std::enable_shared_from_this<Session>
{
public:
    explicit Session(tcp::socket socket, ChatRoom& room) : socket_(std::move(socket)), room_(room) {}

    void Start()
    {
        //room_.Join(shared_from_this());
        DoRead();
    }

    void DoWrite(const std::string& msg)
    {
        boost::asio::async_write(socket_, boost::asio::buffer(msg), 
            [](const boost::system::error_code& write_error, [[maybe_unused]] std::size_t bytes_transferred)
            {
                if (!write_error) 
                {
                    // "Msg sent successfully!"
                }
            }
        );
    }

private:
    tcp::socket socket_;
    boost::asio::streambuf buffer_;
    ChatRoom& room_;

    bool has_username_ = false;
    std::string username_;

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
                    if (!has_username_)
                    {
                        username_ = line;
                        has_username_ = true;
                        room_.Join(shared_from_this());
                        DoRead();
                    }
                    else
                    {
                        std::cout << "[" << username_ << "]: " << line << "\n";
                        std::string formatted_msg = "[" + username_ + "]: " + line + "\n";
                        room_.Deliver(formatted_msg, shared_from_this());
                        DoRead();
                    }
                }
                else
                {
                    std::cout << "Client disconnected or error: " << read_error.message() << "\n";
                    room_.Leave(shared_from_this());
                }
            }
        );
    }
};

class ChatServer
{
public:
    explicit ChatServer(boost::asio::io_context& io, short port) : 
        socket_(io), acceptor_(io, boost::asio::ip::tcp::endpoint(boost::asio::ip::tcp::v4(), port)) 
    {
        DoAccept();
    }
private:
    tcp::socket socket_;
    tcp::acceptor acceptor_;
    ChatRoom room_;

    void DoAccept()
    {
        acceptor_.async_accept(socket_, 
            [this](const boost::system::error_code &error)
            {
                if (!error)
                {
                    auto session = std::make_shared<Session>(std::move(socket_), room_);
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

void ChatRoom::Join(std::shared_ptr<Session> session)
{
    sessions_.insert(session);
    Deliver("__Online__" + std::to_string(sessions_.size()) + "\n", nullptr);
}

void ChatRoom::Leave(std::shared_ptr<Session> session)
{
    sessions_.erase(session);
    Deliver("__Online__" + std::to_string(sessions_.size()) + "\n", nullptr);
}

void ChatRoom::Deliver(const std::string& msg, std::shared_ptr<Session> author)
{
    for (const auto& session: sessions_)
    {
        if (session != author)
        {
            session->DoWrite(msg);
        }
    }
}

int main()
{   
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    boost::asio::io_context io;
    ChatServer chat_server = ChatServer(io, 4242);
    
    io.run();
    return 0;
}