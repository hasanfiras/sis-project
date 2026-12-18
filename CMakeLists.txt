
cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

# Main application
add_executable(sis src/main.cpp)

target_include_directories(sis PRIVATE include)
target_link_libraries(sis PRIVATE PkgConfig::PQXX)

# Unit tests
enable_testing()

add_executable(test_validation tests/test_validation.cpp)

target_include_directories(test_validation PRIVATE include)

add_test(NAME ValidationTests COMMAND test_validation)
