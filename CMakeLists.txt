cmake_minimum_required(VERSION 3.20)
project(VetClinic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_library(vetclinic_core STATIC ${CORE_SOURCES})
target_include_directories(vetclinic_core PUBLIC src)

add_executable(vetclinic app/main.cpp)
target_link_libraries(vetclinic PRIVATE vetclinic_core)

file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
if(TEST_SOURCES)
    enable_testing()
    add_executable(vetclinic_tests ${TEST_SOURCES})
    target_link_libraries(vetclinic_tests PRIVATE vetclinic_core)
    add_test(NAME all_tests COMMAND vetclinic_tests)
endif()
