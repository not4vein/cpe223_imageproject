/*
 * image_io.c - Load and save images using the stb libraries
 * CPE 223 - Engineering Programming II, Fall 2026
 *
 * You do NOT need to modify or understand this file to complete the project.
 * stb_image.h and stb_image_write.h are public-domain libraries by Sean Barrett
 * (https://github.com/nothings/stb). The two #define lines below must appear in
 * exactly ONE .c file of the project - this one.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "image_io.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

int readImage(const char *filename, unsigned char image[][MAX_WIDTH],
              int *width, int *height)
{
    int channels, row, col;
    /* last argument 1 = give me 1 channel (grayscale), even for color photos */
    unsigned char *data = stbi_load(filename, width, height, &channels, 1);

    if (data == NULL) {
        printf("Error: cannot load '%s' (%s)\n", filename, stbi_failure_reason());
        return 0;
    }
    if (*width > MAX_WIDTH || *height > MAX_HEIGHT) {
        printf("Error: '%s' is %d x %d; maximum is %d x %d (resize it first)\n",
               filename, *width, *height, MAX_WIDTH, MAX_HEIGHT);
        stbi_image_free(data);
        return 0;
    }

    /* stb gives one long row of pixels: pixel (row, col) is at row * width + col */
    for (row = 0; row < *height; row++) {
        for (col = 0; col < *width; col++) {
            image[row][col] = data[row * *width + col];
        }
    }
    stbi_image_free(data);
    return 1;
}

/* Return 1 if filename ends with ext, ignoring upper/lower case (".JPG" == ".jpg") */
static int hasExtension(const char *filename, const char *ext)
{
    size_t n = strlen(filename), m = strlen(ext), i;

    if (n < m) {
        return 0;
    }
    for (i = 0; i < m; i++) {
        if (tolower((unsigned char)filename[n - m + i]) != tolower((unsigned char)ext[i])) {
            return 0;
        }
    }
    return 1;
}

int writeImage(const char *filename, unsigned char image[][MAX_WIDTH],
               int width, int height)
{
    static unsigned char packed[MAX_HEIGHT * MAX_WIDTH];
    int ok, row, col;

    if (width < 1 || width > MAX_WIDTH || height < 1 || height > MAX_HEIGHT) {
        printf("Error: invalid image size %d x %d\n", width, height);
        return 0;
    }

    if (hasExtension(filename, ".png")) {
        /* 1 channel; each row of the array is MAX_WIDTH bytes long */
        ok = stbi_write_png(filename, width, height, 1, image, MAX_WIDTH);
    } else if (hasExtension(filename, ".jpg") || hasExtension(filename, ".jpeg") ||
               hasExtension(filename, ".bmp")) {
        /* JPG and BMP need the rows packed together, width bytes each */
        for (row = 0; row < height; row++) {
            for (col = 0; col < width; col++) {
                packed[row * width + col] = image[row][col];
            }
        }
        if (hasExtension(filename, ".bmp")) {
            ok = stbi_write_bmp(filename, width, height, 1, packed);
        } else {
            ok = stbi_write_jpg(filename, width, height, 1, packed, 90);   /* quality 90 */
        }
    } else {
        printf("Error: '%s' must end in .png, .jpg or .bmp\n", filename);
        return 0;
    }

    if (!ok) {
        printf("Error: cannot write '%s' (does the output folder exist?)\n", filename);
        return 0;
    }
    return 1;
}

/* Putting functions into image_io file bc i lowkey forgot how to make the header/c file for them lol */

void lowPassFilter (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height) {
    for (int i = 0; i < height; ++i) {
        for (int r = 0; r < width; ++r) {
            output[i][r] = image[i][r];
        }
    }

   //essentially what low pass is doing (no array)
   for (int i = 1; i < height; i++) {
        for (int r = 1; r < width; r++) {
            int sum = 0;

            for (int j = -1; j <= 1; j++) {
                for (int k = -1; k <= 1; k++) {
                    sum += image[i + j][r + k];
                }
            }

            output[i][r] = sum / 9;
        }
   }
}

void highPassFilter (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height) {
     int highPassArray[3][3] = {    //high pass kernel
        {0, -1, 0},
        {-1, 4, -1},
        {0, -1, 0}
    };

    //same as low pass, but multiplying each iteration by each block in the kernel instead of dividing by 9
    for (int i = 0; i < height; ++i) {
        for (int r = 0; r < width; ++r) {
            output[i][r] = image [i][r];
        }
    }

    for (int i = 1; i < height; i++) {
        for (int r = 1; r < width; r++) {
            int sum = 0;

            for (int j = -1; j <= 1; j++) {
                for (int k = -1; k <= 1; k++) {
                    sum += image[i + j][r + k] * highPassArray[j + 1][k + 1];
                }
            }

            output[i][r] = sum;
        }
   }

   /* Apparently there is such a thing as invalid pixels that require clamping, which could be an issue
      but we're given the images so I don't think there will be invalid pixels. */


}

