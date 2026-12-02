#ifndef FILTERS_H_INCLUDED
#define FILTERS_H_INCLUDED

#define MAX_WIDTH  1024
#define MAX_HEIGHT 1024

void lowPassFilter (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height);

void highPassFilter (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height);

void histogramEqualization (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_WIDTH], int width, int height);

void grayscaleSegment (unsigned char image[][MAX_WIDTH], unsigned char output[][MAX_HEIGHT], int width, int height, int kValue);



#endif // FILTERS_H_INCLUDED
