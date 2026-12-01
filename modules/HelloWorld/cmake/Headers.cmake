add_library(HelloWorldHeaders INTERFACE)
add_library(HelloWorld::Headers ALIAS HelloWorldHeaders)
target_include_directories(HelloWorldHeaders INTERFACE "${CMAKE_CURRENT_LIST_DIR}/../include")
target_link_libraries(HelloWorldHeaders INTERFACE ModuleFramework::Interfaces)
