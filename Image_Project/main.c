#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"
#include "filters.h"

int main()
{
    //input/output variables
    static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
    static unsigned char output[MAX_HEIGHT][MAX_WIDTH];
    int width = 0, height = 0, i, r, j, k, choice;
    double sum, avg;

    printf("1. Low Pass Filter\n");
    printf("2. High Pass Filter\n");
    printf("3. Histogram Equalization\n");
    printf("4. Grayscale Segmentation\n");
    printf("\nChoose (1-4): ");
    scanf("%d", &choice);


    //cat.jpg is being used as a placeholder until image selection is added
    if (!readImage("images/cat.jpg", image, &width, &height)) {
        printf("Error loading image.\n");
        return 1;
    }

    //bonus stuff not added
    switch (choice) {
    case 1:
        printf("\nLow Pass Filter selected.");
        lowPassFilter(image, output, width, height);
        break;
    case 2:
        highPassFilter(image, output, width, height);
        printf("\nHigh Pass Filter selected.");
        break;
    case 3:
        printf("\nHistogram Equalization selected.");
        histogramEqualization(image, output, width, height);
        break;
    case 4:
        printf("\nGrayscale Segmentation selected.");
        grayscaleSegment(image, output, width, height, 3);
        break;
    default:
        printf("\nInvalid selection.");
    }



   if (!writeImage("images/output.png", output, width, height)) {
        printf("Error saving image.\n");
        return 1;
    }

   printf("\nImage saved to images/output.png\n");
   return 0;
}
