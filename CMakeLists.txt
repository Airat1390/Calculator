cmake_minimum_required(VERSION 3.14)
project(calculator CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    libmath
    GIT_REPOSITORY https://github.com/Airat1390/libmath.git
    GIT_TAG v1.1.0
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.14.1
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.14.0
    GIT_SHALLOW TRUE 
)

FetchContent_MakeAvailable(libmath nlohmann_json spdlog googletest)

find_program(CLANG_TIDY_EXE clang-tidy)
if(CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY ${CLANG_TIDY_EXE} -config-file=${CMAKE_SOURCE_DIR}/.clang-tidy)
endif()

add_library(calculator_core
    src/app.cpp
    src/logger.cpp
)

target_include_directories(calculator_core PUBLIC src)
target_link_libraries(calculator_core
    PUBLIC
    libmath
    nlohmann_json::nlohmann_json
    spdlog::spdlog
)

add_executable(calculator src/main.cpp)
target_link_libraries(calculator PRIVATE calculator_core)

install(TARGETS calculator RUNTIME DESTINATION bin)

enable_testing()
add_executable(calculator_tests tests/test_calculator.cpp)
target_link_libraries(calculator_tests PRIVATE calculator_core GTest::gtest_main)

add_test(NAME CalculatorUnitTests COMMAND calculator_tests)

find_program(CLANG_FORMAT_EXE clang-format)
if(CLANG_FORMAT_EXE)
    file(GLOB_RECURSE ALL_SOURCE_FILES src/*.cpp src/*.h tests/*.cpp)
    add_custom_target(format
        COMMAND ${CLANG_FORMAT_EXE} -i -style=file ${ALL_SOURCE_FILES}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()

