cmake_minimum_required(VERSION 3.20)

project(StackWithQueue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Header-only library with basic stack and queue containers
set(STACK_WITH_QUEUE_HEADERS
    include/stack_with_queue/Stack.h
    include/stack_with_queue/Queue.h
)

add_library(stack_with_queue INTERFACE)

target_include_directories(stack_with_queue
    INTERFACE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_sources(stack_with_queue
    INTERFACE
        ${STACK_WITH_QUEUE_HEADERS}
)

source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/include"
             FILES ${STACK_WITH_QUEUE_HEADERS})

option(ENABLE_TESTS "Build the example tests" ON)

if(ENABLE_TESTS)
    enable_testing()

    # Минимальная локальная сборка GoogleTest из файлов в папке gtest
    add_library(gtest STATIC
        gtest/gtest-all.cc
    )
    target_include_directories(gtest PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/gtest"
    )
    target_compile_definitions(gtest PUBLIC
        GTEST_HAS_TR1_TUPLE=0
        GTEST_HAS_STD_TUPLE=1
    )

    # Отдельная библиотека с функцией main для GoogleTest
    add_library(gtest_main STATIC
        test/gtest_main.cpp
    )
    target_link_libraries(gtest_main PUBLIC gtest)

    # Тесты стека
    add_executable(stack_tests
        test/StackTests.cpp
    )
    target_link_libraries(stack_tests PRIVATE stack_with_queue gtest_main)

    # Тесты очереди
    add_executable(queue_tests
        test/QueueTests.cpp
    )
    target_link_libraries(queue_tests PRIVATE stack_with_queue gtest_main)

    # Регистрация тестов в CTest
    add_test(NAME StackTests COMMAND stack_tests)
    add_test(NAME QueueTests COMMAND queue_tests)
endif()


