cmake_minimum_required(VERSION 3.26)
project(VarifyServer)

set(CMAKE_CXX_STANDARD 17)

add_executable(VarifyServer main.cpp
        CServer.cpp
        HttpConnection.cpp
        LogicSystem.cpp)

find_package(boost_asio CONFIG REQUIRED)
find_package(boost_beast CONFIG REQUIRED)
find_package(jsoncpp CONFIG REQUIRED)

target_link_libraries(VarifyServer PRIVATE Boost::asio)
target_link_libraries(VarifyServer PRIVATE Boost::beast)
target_link_libraries(VarifyServer PRIVATE JsonCpp::JsonCpp)