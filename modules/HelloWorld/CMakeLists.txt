add_library(HelloWorld MODULE HelloWorld.cpp)
target_link_libraries(HelloWorld PRIVATE HelloWorld::Headers PkgConfig::GTKMM)
target_compile_options(HelloWorld PRIVATE $<$<CXX_COMPILER_ID:GNU>:-fno-gnu-unique>)
set_target_properties(HelloWorld PROPERTIES LIBRARY_OUTPUT_DIRECTORY "${EVETOOL_MODULE_OUTPUT_DIRECTORY}")
