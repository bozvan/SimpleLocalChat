cmake_minimum_required(VERSION 3.15)
project(SimpleLocalChat)

set(CMAKE_CXX_STANDARD 17)

set(BOOST_ROOT "C:/boost_1_91_0/installed")
set(BOOST_INCLUDE_DIR "C:/boost_1_91_0/installed/include/boost-1_91")

file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

add_executable(my_app ${ALL_SOURCES})

target_include_directories(my_app PRIVATE ${BOOST_INCLUDE_DIR})

if(WIN32)
    target_link_libraries(my_app PRIVATE ws2_32 mswsock)
endif()