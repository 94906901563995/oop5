cmake_minimum_required(VERSION 3.10)
project(gtest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# Установка Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

file(GLOB_RECURSE SRC_FILES
    "${CMAKE_SOURCE_DIR}/src/*.cpp"
)
add_library(listt STATIC ${SRC_FILES})

target_include_directories(listt PUBLIC ${CMAKE_SOURCE_DIR}/include)


# Добавление тестов
enable_testing()

add_executable(listt_tests test/tests.cpp)
target_link_libraries(listt_tests PRIVATE listt GTest::gtest_main)

# Добавление тестов в тестовый набор
add_test(NAME all_unit_tests COMMAND listt_tests)
