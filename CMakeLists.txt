cmake_minimum_required(VERSION 3.10)
PROJECT( eyelike_project )

FIND_PACKAGE( OpenCV REQUIRED )

# Включите поиск Boost
FIND_PACKAGE(Boost REQUIRED COMPONENTS system thread)

# Добавьте пути включения Boost
INCLUDE_DIRECTORIES(${Boost_INCLUDE_DIRS})

SET(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}/bin)
set(CMAKE_BINARY_DIR ${PROJECT_BINARY_DIR}/bin)
set(CMAKE_CXX_STANDARD 14)

# nlohmann_json - header-only библиотека
set(NLOHMANN_JSON_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/external/nlohmann" CACHE PATH "Path to nlohmann json")

set(ASIO_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/external/asio/include" CACHE PATH "Path to standalone ASIO")

# WebSocketpp - header-only библиотека
set(WEBSOCKETPP_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/external/websocketpp" CACHE PATH "Path to websocketpp")

# Проверка наличия необходимых файлов
if(NOT EXISTS "${NLOHMANN_JSON_INCLUDE_DIR}/json.hpp")
    message(WARNING "nlohmann/json.hpp not found in ${NLOHMANN_JSON_INCLUDE_DIR}")
    message(WARNING "Download from: https://github.com/nlohmann/json/releases/latest/download/json.hpp")
endif()

if(NOT EXISTS "${WEBSOCKETPP_INCLUDE_DIR}/websocketpp")
    message(WARNING "websocketpp not found in ${WEBSOCKETPP_INCLUDE_DIR}")
    message(WARNING "Clone from: git clone https://github.com/zaphoyd/websocketpp.git external/websocketpp")
endif()

add_definitions(-DWEBSOCKETPP_NO_BOOST_DEPENDENCE -DWEBSOCKETPP_NO_INIT_LIST)

add_subdirectory(src)