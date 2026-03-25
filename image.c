#include <stdio.h>
#include <stdlib.h>
#include "image.h"

int **read_pgm(const char *filename, int *width, int *height)
{
    FILE *f = fopen(filename, "rb");

    if(!f)
    {
        printf("Error: cannot open file\n");
        exit(1);
    }

    char format[3];
    fscanf(f,"%2s",format);

    if(format[0] != 'P')
    {
        printf("Error: not PGM\n");
        exit(1);
    }

    // ширина и высота
    fscanf(f,"%d %d",width,height);

    // яркость 
    int maxval;
    fscanf(f,"%d",&maxval);

    fgetc(f); // убрать \n


    // высота изображения
    int **img = malloc(*height * sizeof(int*));

    // ширина изображения
    for(int i=0;i<*height;i++)
        img[i] = malloc(*width * sizeof(int));

    if(format[1] == '5') // binary
    {
        for(int i=0;i<*height;i++) // строка 
        {
            for(int j=0;j<*width;j++)  // пиксель
            {
                unsigned char pixel;
                fread(&pixel,1,1,f);
                img[i][j] = pixel;
            }
        }
    }
    else
    {
        printf("Error: use P5 format\n");
        exit(1);
    }

    fclose(f);

    return img;
}

// правильное удаление изображения из памяти
void free_image(int **img, int height)
{
    // освобождение строки ( по отдельности )
    for(int i=0;i<height;i++)
        free(img[i]);

    free(img);
}