cmake_minimum_required(VERSION 3.15)
project(GraphAlgorithms VERSION 1.0.0)

# Установка политики для использования $<CONFIG> в одноконфигурационных генераторах
cmake_policy(SET CMP0022 NEW)

# Установка стандарта C++
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Для одноконфигурационных генераторов устанавливаем по умолчанию Debug, если не задано
if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# Исходные файлы
set(SOURCES
    main.cpp
    Graph.cpp
)

set(HEADERS
    Graph.h
    DSU.h
    DynamicArray.h
    Edge.h
    LinkedList.h
    Stack.h
    Queue.h
)

# Основной исполняемый файл
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Установка выходной директории: build/<конфигурация>
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIG>"
)

# Копирование graph.txt в выходную директорию
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory 
        "${CMAKE_BINARY_DIR}/$<CONFIG>"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/graph.txt"
        "${CMAKE_BINARY_DIR}/$<CONFIG>/graph.txt"
    COMMENT "Copying graph.txt to ${CMAKE_BINARY_DIR}/$<CONFIG>"
)

# Для удобства: также копируем graph.txt в корень сборки (опционально)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/graph.txt"
        "${CMAKE_BINARY_DIR}/graph.txt"
)

# Настройки компилятора
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /WX)
    target_compile_definitions(${PROJECT_NAME} PRIVATE _CRT_SECURE_NO_WARNINGS)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Добавляем информацию о версии
target_compile_definitions(${PROJECT_NAME} PRIVATE 
    "PROJECT_VERSION=\"${PROJECT_VERSION}\""
)

# Кастомные цели для запуска
add_custom_target(run
    COMMAND $<TARGET_FILE:${PROJECT_NAME}>
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}/$<CONFIG>
    DEPENDS ${PROJECT_NAME}
    COMMENT "Running ${PROJECT_NAME}"
)

# Информация о проекте
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: $<CONFIG>")
message(STATUS "Output directory: ${CMAKE_BINARY_DIR}/$<CONFIG>")