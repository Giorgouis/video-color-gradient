#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "file_handler.h"
#include "frame_filter.h"
#include "gradient.h"

int main(int argc, char **argv){

    if (argc < 2){
        fprintf(stderr, "Usage: %s <input_file1>\n", argv[0]);
        return 1;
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
    double column_duration = 1.8;

    while((ret = read_frame(&s))>=0){

        if (ret == 0){
            printf("Finished\n");
            goto cleanup;
        }

        if ((ret = process_frame(&s,&rgb))!=0){
            fprintf(stderr, "Failed to process frame\n");
            goto cleanup;
        }

        if (previous_pts < 0) ret = calculate_column(&s, 0, &rgb, &curr_column, column_duration, &next_column);

            ret = calculate_column(&s, previous_pts, &rgb, &curr_column, column_duration, &next_column);

            if (ret == 1){
                struct RGB *tmp = realloc(colours, ++ column_count * sizeof(struct RGB));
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

    cleanup:
    return 0;
}