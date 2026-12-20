#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "file_handler.h"
#include "frame_filter.h"
#include "gradient.h"

static const double COLUMN_DT = 1;

int main(int argc, char **argv){
    
    const char *output_name = "gradient.png";

    if (argc < 2){
        fprintf(stderr, "Usage: %s <input_file> [output_file]\n", argv[0]);
        return 1;
    }
    if (argc>=3){

        if (strlen(argv[2]) < strlen(".png")) printf("Invalid ouput file name, default: gradient.png\n");
        
        else if (strcmp(argv[2]+ strlen(argv[2]) - strlen(".png"), ".png") == 0) output_name = argv[2];
        
        else printf("Invalid ouput file name, default: gradient.png\n");
        
    }

    Stream s = {0};

    if (open_file(argv[1], &s) < 0){
        fprintf(stderr, "Failed to open input file.\n");
        return 1;
    }

    struct RGB rgb = {0};
    struct RGB *colours = NULL;
    size_t column_count = 0;
    int ret;
    PixelColumn curr_column, next_column = {0};
    int64_t previous_pts = -1;
    PngFile png = {0};


    while((ret = read_frame(&s))>=0){

        if (ret == 0) break;

        if ((ret = process_frame(&s,&rgb))< 0){
            fprintf(stderr, "Failed to process frame\n");
            goto cleanup;
        }

        if (previous_pts < 0) ret = calculate_column(&s, 0, &rgb, &curr_column, COLUMN_DT, &next_column);

        else ret = calculate_column(&s, previous_pts, &rgb, &curr_column, COLUMN_DT, &next_column);

        if (ret == 1){
            column_count++;
            struct RGB *tmp = realloc(colours, column_count*sizeof(struct RGB));
            if (!tmp){
                fprintf(stderr, "Failed to allocate memory for RGB frame colours\n");
                goto cleanup;
            }
            colours = tmp;

            colours[column_count-1].r = curr_column.r_sum;
            colours[column_count-1].g = curr_column.g_sum;
            colours[column_count-1].b = curr_column.b_sum;
            curr_column = next_column;
        }

        previous_pts = s.frame->best_effort_timestamp;
    }

    if (ret<0){ // catch read_frame < 0
        fprintf(stderr, "Error while decoding\n");
        goto cleanup;
    }

    if (column_count == 0){
        printf("No frames decoded\n");
        goto cleanup;
    }

    
    if (create_png(&png, output_name, 1024, (uint32_t)column_count) < 0){
        fprintf(stderr, "Failed to create gradient.png\n");
        goto cleanup;
    }

    for (size_t i =0; i< column_count; i++){

        if (png_write_colour_row(&png , &colours[i]) < 0){
            fprintf(stderr, "Failed to write PNG row %zu", i);
            goto cleanup;
        }
    }

    free(colours);
    png_close(&png);
    free_stream(&s);

    return 0;
    
    cleanup:

    free(colours);
    png_close(&png);
    free_stream(&s);
    
    return 1;
}