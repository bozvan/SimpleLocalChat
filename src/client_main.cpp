#include <iostream>
#include <boost/asio.hpp>


int main()
{
    boost::asio::io_context io;
    boost::asio::ip::tcp::endpoint ep(boost::asio::ip::make_address("127.0.0.1"), 4242);
    boost::asio::ip::tcp::socket socket(io);
    socket.async_connect(ep, 
        [&](const boost::system::error_code& error)
        {
            if (!error)
            {
                std::cout << "Connected to server!\n";
                std::string message = "Hello from client!\n";
                boost::asio::async_write(socket, boost::asio::buffer(message), 
                    [&](const boost::system::error_code &error_, [[maybe_unused]] std::size_t bytes_transferred)
                    {
                        if (!error_)
                        {
                            std::cout << "The message has been sent!\n";
                            auto read_buf = std::make_shared<boost::asio::streambuf>();
                            boost::asio::async_read_until(socket, *read_buf, '\n', 
                                [read_buf](const boost::system::error_code error__, std::size_t bytes_transferred)
                                {
                                    if (!error__)
                                    {
                                        std::cout << "The message has been read!\n";

                                        std::istream is(read_buf.get());
                                        std::string line;
                                        std::getline(is, line);

                                        std::cout << "Answer from server is '" << line << "'\n";
                                    }
                                    else
                                    {
                                        std::cout << "The message wasn`t read! Error: " << error__.message() << "\n";
                                    }
                                }
                            );
                        }
                        else
                        {
                            std::cout << "Sending error: " << error_.message() << "\n";
                        }
                    }
                );
            }
            else
            {
                std::cout << "Connect failed: " << error.message() << "\n";
            }
        }
    );

    io.run();

    return 0;
}