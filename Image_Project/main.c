#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"

int main()
{
    //variables declared
    //1.1 placeholder for low pass kernel (3 x 3, each value is 1/9th)

    static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
    static unsigned char output[MAX_HEIGHT][MAX_WIDTH];
    int width = 0, height = 0, i, r, j, k;
    double sum, avg;

    if (!readImage("C:/Users/epicn/Documents/cpe223_imageproject/Image_Project/images/cat.jpg", image, &width, &height)) {
        printf("Error loading image.\n");
        return 1;
    }

    for (i = 0; i < height; ++i) {
        for (r = 0; r < width; ++r) {
            output[i][r] = image[i][r];
        }
    }

   //essentially what low pass is doing (no array)
   for (i = 1; i < height; i++) {
        for (r = 1; r < width; r++) {
            sum = 0;

            for (j = -1; j <= 1; j++) {
                for (k = -1; k <= 1; k++) {
                    sum += image[i + j][r + k];
                }
            }

            output[i][r] = sum / 9;
        }
   }

   if (!writeImage("C:/Users/epicn/Documents/cpe223_imageproject/Image_Project/images/output.png", output, width, height)) {
        printf("Error saving image.\n");
        return 1;
    }


   return 0;
}
