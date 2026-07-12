cmake_minimum_required(VERSION 3.15)
project(SimpleLocalChat)

set(CMAKE_CXX_STANDARD 17)

set(BOOST_ROOT "C:/boost_1_91_0/installed")
set(BOOST_INCLUDE_DIR "C:/boost_1_91_0/installed/include/boost-1_91")

#file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS "src/*.cpp")
#add_executable(my_app ${ALL_SOURCES})

add_executable(chat_server src/server_main.cpp)
add_executable(chat_client src/client_main.cpp)

target_include_directories(chat_server PRIVATE ${BOOST_INCLUDE_DIR})
target_include_directories(chat_client PRIVATE ${BOOST_INCLUDE_DIR})

if(WIN32)
    target_link_libraries(chat_server PRIVATE ws2_32 mswsock)
    target_link_libraries(chat_client PRIVATE ws2_32 mswsock)
endif()