#ifndef GRADIENT_G_H
#define GRADIENT_G_H

#include<png.h>
#include<libavutil/frame.h>
#include"frame_filter.h"

typedef struct{
    FILE *file;
    png_structp png;
    png_infop info;
    uint32_t width;
    uint32_t height;
} PngFile;


int create_png(PngFile *p, const char *filename, uint32_t width, uint32_t height);

int png_write_colour_row(PngFile *p, uint8_t r, uint8_t g, uint8_t b);

void png_close(PngFile *p);

#endif
