cmake_minimum_required(VERSION 3.20)
project(ftxui_play VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Fetch FTXUI
FetchContent_Declare(ftxui
  GIT_REPOSITORY https://github.com/ArthurSonzogni/ftxui
  GIT_TAG v5.0.0
)
FetchContent_MakeAvailable(ftxui)

# Fetch Google Test
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# Main executable
add_executable(ftxui_play src/main.cpp)
target_link_libraries(ftxui_play 
  ftxui::screen
  ftxui::dom
  ftxui::component
)

# Enable testing
enable_testing()

# Test executable
add_executable(tests test/test_main.cpp)
target_link_libraries(tests
  gtest_main
  gtest
)

include(GoogleTest)
gtest_discover_tests(tests)