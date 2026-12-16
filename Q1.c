/*
 * Assessment 2 - Question 1 starter code
 *
 * This program reads one 8-bit grayscale PGM image, applies a 3 x 3 mean
 * filter to pixels that have a complete neighbourhood, and writes a PGM
 * output image.
 *
 * Students will extend this program to:
 *   A. Process border pixels using zero padding.
 *   B. Process all 24 input images using a loop and dynamically allocated
 *      image buffers.
 *
 * Update INPUT_FILE and OUTPUT_FILE if the supplied image names differ.
 */
// A. Border pixels use zero padding: neighbours outside the image count as 0
//B. Images are processed in a loop, with image buffers allocatoed dynamically and freed before next image

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
//fix: added one conctant for the image count so the loop limit is easier to change
#define NUM_IMAGES 24

/* Fixed-size buffers are used in this starter version.
   Part B requires replacing these with dynamic allocations. */
   // fix: pointers instead of fixed size arrays because image sizes differ between files
static unsigned char *input_image = NULL;
static unsigned char *output_image= NULL;

static int read_pgm_token(FILE *file, char *token, size_t token_size)
{
    int ch;
    size_t length = 0;

    /* Skip whitespace and comments before the next token. */
    while ((ch = fgetc(file)) != EOF) {
        if (isspace((unsigned char)ch)) {
            continue;
        }
        if (ch == '#') {
            while ((ch = fgetc(file)) != EOF && ch != '\n') {
                /* Skip comment text. */
            }
            continue;
        }
        break;
    }

    if (ch == EOF) {
        return 0;
    }

    do {
        if (length + 1 < token_size) {
            token[length++] = (char)ch;
        }
        ch = fgetc(file);
    } while (ch != EOF && !isspace((unsigned char)ch) && ch != '#');

    /* Handle CRLF after a header token in a P5 file. */
    if (ch == '\r') {
        int next = fgetc(file);
        if (next != '\n' && next != EOF) {
            ungetc(next, file);
        }
    } else if (ch == '#') {
        while ((ch = fgetc(file)) != EOF && ch != '\n') {
            /* Skip comment text. */
        }
    }

    token[length] = '\0';
    return 1;
}

static int read_image(const char *filename, int *width, int *height)
{
    FILE *file = fopen(filename, "rb");
    char token[64];
    int max_value;
    int pixel_count;

    if (file == NULL) {
        fprintf(stderr, "Could not open input file: %s\n", filename);
        return 0;
    }

    if (!read_pgm_token(file, token, sizeof(token)) ||
        (strcmp(token, "P2") != 0 && strcmp(token, "P5") != 0)) {
        fprintf(stderr, "Unsupported image format in %s (expected P2 or P5 PGM).\n",
                filename);
        fclose(file);
        return 0;
    }

    {
        int is_ascii_pgm = (strcmp(token, "P2") == 0);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        *width = atoi(token);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        *height = atoi(token);

        if (!read_pgm_token(file, token, sizeof(token))) {
            fclose(file);
            return 0;
        }
        max_value = atoi(token);

        if (*width <= 0 || *height <= 0 ||
            //fix removed the maximum width/height check as buffers now fit each image
            max_value <= 0 || max_value > 255) {
            fprintf(stderr, "Image dimensions or pixel range are not supported: %s\n",
                    filename);
            fclose(file);
            return 0;
        }

        pixel_count = (*width) * (*height);

        input_image = malloc((size_t)pixel_count);
        output_image= malloc ((size_t)pixel_count);
        if(input_image== NULL|| output_image==NULL){
                    fprintf(stderr, "out of memory: %s\n", filename);
                   free(input_image);
                   free(output_image);
                    fclose(file);
                    return 0;
                }
                if (is_ascii_pgm) {

        for (size_t i = 0; i < pixel_count; i++) {

            if (!read_pgm_token(file, token, sizeof(token))) {

                fprintf(stderr, "Unexpected end of image data: %s\n",
                        filename);

                free(input_image);
                free(output_image);

                input_image = NULL;
                output_image = NULL;

                fclose(file);
                return 0;
            }

            input_image[i] = (unsigned char)atoi(token);
        }
    }
//fix: read binary PGM pixel values.
    else {

        if (fread(input_image, sizeof(unsigned char),
                  pixel_count, file) != pixel_count) {

            fprintf(stderr, "Could not read all image data: %s\n",
                    filename);

            free(input_image);
            free(output_image);

            input_image = NULL;
            output_image = NULL;

            fclose(file);
            return 0;
        }
    }

    fclose(file);
    return 1;
}
                
    fclose(file);
    return 1;}         

    


static int write_image(const char *filename, int width, int height)
{
    FILE *file = fopen(filename, "w");

    if (file == NULL) {
        fprintf(stderr, "Could not open output file: %s\n", filename);
        return 0;
    }

    fprintf(file, "P2\n%d %d\n255\n", width, height);

    for (int row = 0; row < height; row++) {
        for (int col = 0; col < width; col++) {
            fprintf(file, "%u ",
                    (unsigned int)output_image[row * width + col]);
        }
        fputc('\n', file);
    }

    fclose(file);
    return 1;
}

/* Starter implementation: only process pixels with a complete 3 x 3
   neighbourhood. Students will update this function for Question 1A. */
static void smooth_image(int width, int height)
{
    int row;
    int col;

  
// fix: process every row including the first and the last
    for (row = 0; row < height; row++) {
        //fix: process every column including the first and the last
        for (col = 0; col < width; col++) {
            int sum = 0;
            //fix: checking all 9 neighbouring position
            for (int row_offset = -1; row_offset <= 1; row_offset++) {
                for (int col_offset = -1; col_offset <= 1; col_offset++) {
                    //fix: it was neighbour instead of neighbour_row
                    int neighbour_row = row + row_offset;
                    int neighbour_col= col + col_offset;
                   int pixel_value=0;

                   //fix: check whether the neighbour is inside the image
                   if( neighbour_row >=0 && neighbour_row< height && neighbour_col>=0 && neighbour_col<width){
                    int neighbour = neighbour_row * width+ neighbour_col;
                    pixel_value = input_image [ neighbour];
                   } sum+= pixel_value;
                }
            }

            output_image[row * width + col] = (unsigned char)(sum / 9);
        }
    }
}

int main(void)
{
    char input_path[64];
    char output_path[64];
    int status = EXIT_SUCCESS;

    // fix: loop through all images in index order instead of repeating code
    for (int i = 0; i < NUM_IMAGES; i++) {
        int width, height;

        // fix: build each filename from the index (files are named a0.pgm, a1.pgm, ...)
        sprintf(input_path, "input_images/a%d.pgm", i);
        sprintf(output_path, "output_images/a%d.pgm", i);

        // fix: carry on to the next image if one fails, but report failure at the end
        if (read_image(input_path, &width, &height)) {
            smooth_image(width, height);
            if (write_image(output_path, width, height)) {
                printf("Processed %s (%d x %d)\n", input_path, width, height);
            } else {
                status = EXIT_FAILURE;
            }
        } else {
            status = EXIT_FAILURE;
        }

        // fix: free this image's buffers before the next one to prevent memory leaks
        free(input_image);
        free(output_image);
        // fix: reset the pointers so a failed read cannot free the same memory twice
        input_image = NULL;
        output_image = NULL;
    }

    return status;
}