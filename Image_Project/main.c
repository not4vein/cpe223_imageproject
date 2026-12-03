#include <stdio.h>
#include <stdlib.h>
#include "image_io.h"
#include "filters.h"

int main()
{
    //input/output variables
    static unsigned char image[MAX_HEIGHT][MAX_WIDTH];
    static unsigned char output[MAX_HEIGHT][MAX_WIDTH];
    int width = 0, height = 0, choice;

    //arrays storing file name and pathway
    char fileName[100];
    char filePath[200];

    printf("Select Image (Name): ");
    scanf("%99s", fileName);

    //snprintf allows for the file pathway to be stored in an array to be used in readImage()
    snprintf(filePath, sizeof(filePath), "images/%s", fileName);

    //do-while has menu input validation
    do {
        printf("1. Low Pass Filter\n");
        printf("2. High Pass Filter\n");
        printf("3. Histogram Equalization\n");
        printf("4. Grayscale Segmentation\n");
        printf("\nChoose (1-4): ");
        scanf("%d", &choice);

        //if choice isn't between 1-4, it allows you to select again
        if (choice < 1 || choice > 4) {
            printf("Invalid selection. Try again.\n");
        }
    } while (choice < 1 || choice > 4);

    //allows for readImage to function, but also checks if one of the correct images is selected
    if (!readImage(filePath, image, &width, &height)) {
        printf("Please retry and select a correct image from images folder.\n");
        return 1;
    }

    //bonus stuff not added
    //switch case allows for selected choice
    switch (choice) {
    case 1:
        printf("\nLow Pass Filter selected.");
        lowPassFilter(image, output, width, height);
        printf("\nProcessing Image...");
        break;
    case 2:
        printf("\nHigh Pass Filter selected.");
        highPassFilter(image, output, width, height);
        printf("\nProcessing Image...");
        break;
    case 3:
        printf("\nHistogram Equalization selected.");
        histogramEqualization(image, output, width, height);
        printf("\nProcessing Image...");
        break;
    case 4:
        printf("\nGrayscale Segmentation selected.");
        grayscaleSegment(image, output, width, height, 3);
        printf("\nProcessing Image...");
        break;
    default:
        printf("\nInvalid selection.");
    }


    //same as the readImage function, just checks if the image can actually be saved or not.
   if (!writeImage("images/output.png", output, width, height)) {
        printf("Error saving image.\n");
        return 1;
    }

   printf("\nImage saved to images/output.png\n");
   return 0;
}
