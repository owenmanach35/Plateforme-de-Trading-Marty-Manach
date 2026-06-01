cmake_minimum_required(VERSION 3.15)
project(TradingPlatform CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(trading_sim
    src/main.cpp
    src/MarketDataFeed.cpp
    src/OrderBook.cpp
    src/MeanReversionStrategy.cpp
    src/TrendFollowingStrategy.cpp
    src/Portfolio.cpp
    src/Reporting.cpp
)

target_include_directories(trading_sim PRIVATE include)

# tests
include(FetchContent)
FetchContent_Declare(googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)
enable_testing()

add_executable(run_tests
    tests/tests.cpp
    src/MarketDataFeed.cpp
    src/OrderBook.cpp
    src/MeanReversionStrategy.cpp
    src/TrendFollowingStrategy.cpp
    src/Portfolio.cpp
    src/Reporting.cpp
)
target_include_directories(run_tests PRIVATE include)
target_link_libraries(run_tests GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(run_tests)
