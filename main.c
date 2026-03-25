#include <stdio.h>
#include <stdlib.h>

#include "image.h"
#include "preprocess.h"
#include "detect.h"

// argc - число аргументов, argv - строки 
int main(int argc, char **argv)
{
    if(argc < 2)
    {
        printf("Usage: %s image.pgm\n", argv[0]);
        return 1;
    }

    int width, height;  // ширина, высота

    int **img = read_pgm(argv[1], &width, &height);

    // успешная загрузка
    printf("Image loaded successfully\n");
    printf("Width: %d\n", width);
    printf("Height: %d\n", height);

    printf("Step 1: extracting sea...\n");
    // extract_sea(img, width, height);

    printf("Step 2: thresholding...\n");
    threshold_image(img, width, height, 180);

    printf("Step 3: detecting tankers...\n");
    int tankers = count_tankers(img, width, height, 3, 50);

    printf("\nDetected tankers: %d\n", tankers);

    free_image(img, height);

    return 0;
}