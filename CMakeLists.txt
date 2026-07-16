cmake_minimum_required(VERSION 3.16)
project(SimpleLocalChat VERSION 1.0)

set(CMAKE_MESSAGE_LOG_LEVEL NOTICE)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_PREFIX_PATH "C:/Program Files (x86)/Qt6")

find_package(Qt6 COMPONENTS Core Gui Widgets REQUIRED)

# Boost
set(BOOST_ROOT "C:/boost_1_91_0/installed")
set(BOOST_INCLUDE_DIR "C:/boost_1_91_0/installed/include/boost-1_91")

# ==================== BUILD / SERVER ====================
set(SERVER_SOURCES
    src/server_main.cpp
)
add_executable(SimpleLocalChatServer ${SERVER_SOURCES})
target_include_directories(SimpleLocalChatServer PRIVATE ${BOOST_INCLUDE_DIR})
if(WIN32)
    target_link_libraries(SimpleLocalChatServer PRIVATE ws2_32 mswsock)
endif()



# ==================== BUILD / GUI-CLIENT ====================
set(CLIENT_SOURCES
    src/client_main.cpp
    src/mainwindow.cpp
    src/mainwindow.hpp
    src/mainwindow.ui
    src/qt_chat_client.cpp
    src/qt_chat_client.hpp
)

add_executable(SimpleLocalChatClient WIN32 ${CLIENT_SOURCES}
    src/mainwindow.ui)
target_include_directories(SimpleLocalChatClient PRIVATE ${BOOST_INCLUDE_DIR})
target_link_libraries(SimpleLocalChatClient 
    PRIVATE 
        Qt6::Widgets
)
if(WIN32)
    target_link_libraries(SimpleLocalChatClient PRIVATE ws2_32 mswsock)
endif()
# Static link
if(WIN32 AND MINGW)
    target_link_options(SimpleLocalChatServer PRIVATE -static-libgcc -static-libstdc++ -static)
    target_link_options(SimpleLocalChatClient PRIVATE -static-libgcc -static-libstdc++ -static)
endif()
