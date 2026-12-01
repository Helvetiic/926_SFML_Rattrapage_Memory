add_executable(memory src/main.cc src/board.cc src/card.cc)
target_include_directories(memory PRIVATE include)
target_link_libraries(memory PRIVATE SFML::Graphics)
copy_data(memory)
