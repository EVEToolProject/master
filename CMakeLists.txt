cmake_minimum_required(VERSION 3.20)
project(EVETool LANGUAGES CXX)

option(EVETOOL_BUILD_HELLOWORLD "Build the runtime-optional HelloWorld demo" ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTKMM REQUIRED IMPORTED_TARGET gtkmm-4.0)

if(NOT TARGET ModuleFramework::Core)
    add_subdirectory(dependencies/ModuleFramework)
endif()

add_executable(EVETool src/main.cpp)
target_link_libraries(EVETool PRIVATE ModuleFramework::Core PkgConfig::GTKMM)
set_target_properties(EVETool PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

if(EVETOOL_BUILD_HELLOWORLD)
    set(EVETOOL_MODULE_OUTPUT_DIRECTORY "$<TARGET_FILE_DIR:EVETool>/modules")
    include(modules/HelloWorld/cmake/Headers.cmake)
    add_subdirectory(modules/HelloWorld)
    target_link_libraries(EVETool PRIVATE HelloWorld::Headers)
    target_compile_definitions(EVETool PRIVATE EVETOOL_WITH_HELLOWORLD)
endif()
