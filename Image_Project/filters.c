#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "filters.h"

void lowPassFilter (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height) {
    for (int i = 0; i < height; ++i) {
        for (int r = 0; r < width; ++r) {
            output[i][r] = image[i][r];
        }
    }

   //using nested for loops to calculate the sum and then dividing it by 9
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
                    sum += image[i + j][r + k] * highPassArray[j + 1][k + 1];   //here is where the multiplication is happening in each block of the kernel
                }
            }

            output[i][r] = sum;
        }
   }

}

void histogramEqualization (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_WIDTH], int width, int height) {
    int histogram[256] = {0};
    int newShade[256];
    int totalPixels = width * height;
    int runningTotal = 0;

    //counts how many pixels have each shade of gray
    for (int i = 0; i < height; i++) {
        for (int r = 0; r < width; r++) {
            histogram[image[i][r]]++;
        }
    }

    //the running total includes every pixel at this shade or darker
    for (int shade = 0; shade < 256; shade++) {
        runningTotal += histogram[shade];
        newShade[shade] = runningTotal * 255 / totalPixels;
    }

    //looks up the new shade for each pixel
    for (int i = 0; i < height; i++) {
        for (int r = 0; r < width; r++) {
            output[i][r] = newShade[image[i][r]];
        }
    }
}

void grayscaleSegment (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height, int kValue) {
    int centroids[kValue];
    int count[kValue];

    int maxIterations = 100;
    //uses long because sum val is extremely big
    long long sum[kValue];

    //randomizes centroids
    for (int i = 0; i < kValue; i++) {
        //"rand()" uses stdlib.h
        centroids[i] = rand() % 256;
    }

    //overall iteration loop, constantly resets sum and count to recalculate for the next iteration
    for (int i = 0; i < maxIterations; i++) {
        for (int j = 0; j < kValue; j++) {
            sum [j] = 0;
            count [j] = 0;
        }

        //used a similar setup to the low/high pass filters with nested for loops, but assigns pixels to clusters instead
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                int pixel = image[row][col];
                int closest = 0;
                //abs is absolute difference, from stdlib.h
                int minDistance = abs(pixel - centroids[0]);

                //compares pixel to each centroid
                for (int i = 0; i < kValue; i++) {
                    int distance = abs(pixel - centroids[i]);

                    if (distance < minDistance) {
                        minDistance = distance;
                        closest = i;
                    }
                }

                sum[closest] += pixel;
                count[closest]++;

            }
        }


        //recalculating centroids
        for (int i = 0; i < kValue; i++) {
            if (count[i] > 0) {
                int newCentroid = sum[i] / count[i];

                if (newCentroid != centroids[i]) {
                    centroids [i] = newCentroid;
                }
            }
        }

        //same setup used for assigning pixels to clusters
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < width; col++) {
                int pixel = image[row][col];
                int closest = 0;
                int minDistance = abs(pixel - centroids[0]);

                //compares pixel to each centroid again
                for (int i = 0; i < kValue; i++) {
                    int distance = abs(pixel - centroids[i]);

                    if (distance < minDistance) {
                        minDistance = distance;
                        closest = i;
                    }
                }

                output[row][col] = centroids[closest];  //finally outputs the image after filtering
            }
        }
    }
}
