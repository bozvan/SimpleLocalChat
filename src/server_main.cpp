#include <iostream>
#include <thread>
#include <boost/asio.hpp>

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
    boost::asio::thread_pool pool(2);

    //boost::asio::io_context io;
    boost::asio::post(pool, []()
        {
            for(int i = 1; i < 6; i++)
            {
                std::cout << "task #" << i << std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(1));
            }
        }
    );

    boost::asio::steady_timer t(pool, std::chrono::seconds(3));
    t.async_wait(handler);

    //io.run();
    pool.join();

    std::cout << "All tasks completed!" << std::endl;

    return 0;
}