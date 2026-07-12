#include <iostream>
#include <thread>
#include <boost/asio.hpp>
#include <windows.h>

void handler(const boost::system::error_code &error)
{
    if (!error)
    {
        std::cout << "Do handler-func" << std::endl;
        for(int i = 1; i < 6; i++)
        {
            std::cout << "new task #" << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
}

int main()
{   
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    boost::asio::io_context io;
    boost::asio::ip::tcp::endpoint ep(boost::asio::ip::tcp::v4(), 4242);
    boost::asio::ip::tcp::acceptor acceptor(io, ep);

    auto buffer = std::make_shared<boost::asio::streambuf>();
    auto socket = std::make_shared<boost::asio::ip::tcp::socket>(io);
    acceptor.async_accept(*socket, 
        [socket, buffer](const boost::system::error_code& error)
        {
            if (!error)
            {
                std::cout << "New client!" << std::endl;
                boost::asio::async_read_until(*socket, *buffer, '\n',
                    [socket, buffer](const boost::system::error_code& error, std::size_t bytes_transferred) 
                    {
                        if (!error)
                        {
                            std::istream is(buffer.get());
                            std::string line;
                            std::getline(is, line);

                            std::cout << "OK" << "\n";
                            std::cout << "Message from client is '" << line << "'\n";
                            
                            line += "\n";
                            boost::asio::async_write(*socket, boost::asio::buffer(line),
                                [socket](const boost::system::error_code &write_error, [[maybe_unused]] std::size_t bytes_transferred)
                                {
                                    if (!write_error) 
                                    {
                                        std::cout << "Echo sent successfully!" << std::endl;
                                    }
                                }
                            );
                        }
                        else
                        {
                            std::cout << "Client disconnected or error: " << error.message() << "\n";
                        }
                    }
                );
            }
        }
    );
    
    io.run();

    return 0;
}