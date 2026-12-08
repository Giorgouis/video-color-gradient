
cmake_minimum_required(VERSION 3.20)
project(MyProject LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)

pkg_check_modules(FFmpeg REQUIRED IMPORTED_TARGET
    libavcodec
    libavformat
    libavutil
    libswscale
)
pkg_check_modules(PNG REQUIRED IMPORTED_TARGET libpng)

add_executable(my_app
    src/main.c
    src/file_handler.c
    src/frame_filter.c
    src/gradient.c
)
target_include_directories(my_app PRIVATE include)
target_link_libraries(my_app PRIVATE
    PkgConfig::FFmpeg
    PkgConfig::PNG
)
