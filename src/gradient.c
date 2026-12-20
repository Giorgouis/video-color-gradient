#include"gradient.h"
#include <stdio.h>

int create_png(PngFile *p, const char *filename, uint32_t width, uint32_t height){
    p->width = width;
    p->height = height;

    p->file = fopen(filename, "wb");
    if (!p->file) return -1;

    p->png = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL);
    if (!p->png){
        fclose(p->file);
        return -1;
    }

    p->info = png_create_info_struct(p->png);
    if (!p->info){
        png_destroy_write_struct(&p->png, NULL);
        fclose(p->file);
        return -1;
    }

    if (setjmp(png_jmpbuf(p->png))){
        png_close(p);
        return -1;
    }

    png_init_io(p->png, p->file);

    png_set_IHDR(p->png, p->info, width, height, 8,
        PNG_COLOR_TYPE_RGB,
        PNG_INTERLACE_NONE,
        PNG_COMPRESSION_TYPE_DEFAULT,
        PNG_FILTER_TYPE_DEFAULT
    );

    png_write_info(p->png, p->info);

    return 0;
}

int png_write_colour_row(PngFile *p, const struct RGB *rgb){
    png_bytep row = malloc(p->width * 3);
    if (!row) return -1;

    for (uint32_t x = 0; x < p->width; x++){
        row[x * 3 + 0] = rgb->r;
        row[x * 3 + 1] = rgb->g;
        row[x * 3 + 2] = rgb->b;
    }

    png_write_row(p->png, row);

    free(row);
    return 0;
}

void png_close(PngFile *p){
    if (p->png){
        png_write_end(p->png, p->info);
        png_destroy_write_struct(&p->png, &p->info);
    }

    if (p->file) fclose(p->file);

    p->png = NULL;
    p->info = NULL;
    p->file = NULL;
}