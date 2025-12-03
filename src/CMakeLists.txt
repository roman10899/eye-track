file(GLOB SOURCES "*.cpp" "*.h")

add_executable(eyeLike ${SOURCES})

# Подключаем директории с заголовочными файлами
include_directories(
        ${OpenCV_INCLUDE_DIRS}
        ${Boost_INCLUDE_DIRS}
        ${NLOHMANN_JSON_INCLUDE_DIR}
        ${WEBSOCKETPP_INCLUDE_DIR}
        ${ASIO_INCLUDE_DIR}
)

# Линкуем библиотеки
target_link_libraries(eyeLike
        ${OpenCV_LIBS}
        ${Boost_LIBRARIES}
)

# Для Windows добавляем системные библиотеки для сокетов
if (WIN32)
    target_link_libraries(eyeLike ws2_32 wsock32)
    # Для Windows также может понадобиться добавить определения
    add_definitions(-D_WIN32_WINNT=0x0601)
endif ()

# Для Unix систем может понадобиться pthread
if (UNIX)
    target_link_libraries(eyeLike pthread)
endif ()

# Для ASIO (требуется для websocketpp)
target_compile_definitions(eyeLike PRIVATE ASIO_STANDALONE)

# Добавляем директории для websocketpp
if (WEBSOCKETPP_INCLUDE_DIR)
    target_include_directories(eyeLike PRIVATE ${WEBSOCKETPP_INCLUDE_DIR})
endif ()

# Для ASIO (требуется для websocketpp)
target_compile_definitions(eyeLike PRIVATE ASIO_STANDALONE)