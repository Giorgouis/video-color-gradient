# Video to Color Gradient
A C program that converts a video to a gradient image, representing the average color of the video over time

Frames are decoded using FFmpeg and converted into RGB, then the average color over a time interval `COLUMN_DT` is calculated. These colors are then arranged horizontally, forming a gradient of the video's color average over time in a PNG file

COLUMN_DT can be modified to any positive value. However any lower than 1/(2*fps) (fps can be variable, not constat too) can cause frame loss because handling is made such that at most two columns at a time(current and next if there is overhead), which can be insufficient with low time intervals

## Requirements
- C compiler
- CMake
- PkgConfig
- FFmpeg libraries
- libpng

## Build
 `git clone https://github.com/Giorgouis/video-color-gradient.git`

`cd video-color-gradient`

`cmake -S . -B build`

`cmake --build build`

## Usage
`build/gradient.exe <input_file> [output_file]`
