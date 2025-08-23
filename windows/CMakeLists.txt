cmake_minimum_required(VERSION 3.20)
project(cs2_win_overlay LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_definitions(-DUNICODE -D_UNICODE)

add_executable(cs2_win_overlay
  src/main.cpp
  src/overlay.cpp
  src/win_memory.cpp
  src/win_process.cpp
  src/aim.cpp
)

target_include_directories(cs2_win_overlay PRIVATE src)

target_link_libraries(cs2_win_overlay PRIVATE user32 gdi32 dwmapi)

if(MSVC)
  target_compile_options(cs2_win_overlay PRIVATE /W4 /permissive-)
else()
  target_compile_options(cs2_win_overlay PRIVATE -Wall -Wextra -Wpedantic)
endif()