cmake_minimum_required(VERSION 3.20)

project(orderbook_and_low_latency_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(orderbook_lab INTERFACE)
target_include_directories(orderbook_lab INTERFACE include)

add_executable(orderbook_demo src/main.cpp)
target_link_libraries(orderbook_demo PRIVATE orderbook_lab)

add_executable(orderbook_benchmark benchmarks/order_book_benchmark.cpp)
target_link_libraries(orderbook_benchmark PRIVATE orderbook_lab)

enable_testing()

add_executable(test_order_book tests/test_order_book.cpp)
target_link_libraries(test_order_book PRIVATE orderbook_lab)

add_test(NAME order_book_tests COMMAND test_order_book)
