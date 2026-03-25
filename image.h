#ifndef IMAGE_H
#define IMAGE_H

int **read_pgm(const char *filename, int *width, int *height);
void free_image(int **img, int height);

#endif