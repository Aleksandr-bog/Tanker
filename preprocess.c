#include <stdlib.h>
#include "preprocess.h"

typedef struct {
    int x;
    int y;
} Point;

/*
Идея:
- море = тёмные пиксели (низкая яркость)
- делаем flood fill от края изображения
- всё связанное с краем и тёмное = море
*/

void extract_sea(int **img, int w, int h)
{
    int **sea = malloc(h * sizeof(int*));
    for(int i=0;i<h;i++)
        sea[i] = calloc(w, sizeof(int)); // заполняем массив нулями

    int max_size = w * h; // max точек в очереди
    Point *queue = malloc(max_size * sizeof(Point));

    int front = 0, back = 0;  // начало и конец 

    // границы
    for(int i=0;i<h;i++)
    {
        if(img[i][0] < 120) // слева
        {
            sea[i][0] = 1;  // метка
            queue[back++] = (Point){i,0}; // в очередь
        }

        if(img[i][w-1] < 120) // справа
        {
            sea[i][w-1] = 1;
            queue[back++] = (Point){i,w-1};
        }
    }

    for(int j=0;j<w;j++)
    {
        if(img[0][j] < 120) // верх тёмный
        {
            sea[0][j] = 1;
            queue[back++] = (Point){0,j};
        }

        if(img[h-1][j] < 120) // низ тёмный
        {
            sea[h-1][j] = 1;
            queue[back++] = (Point){h-1,j};
        }
    }

    // основа, 
    while(front < back)
    {
        Point p = queue[front++];

        int dx[4] = {1,-1,0,0}; 
        int dy[4] = {0,0,1,-1}; 

        // крест 
        for(int k=0;k<4;k++)
        {
            int nx = p.x + dx[k];
            int ny = p.y + dy[k];

            if(nx>=0 && ny>=0 && nx<h && ny<w)
            {
                if(!sea[nx][ny] && img[nx][ny] < 120)
                {
                    sea[nx][ny] = 1; // метка

                    if(back < max_size)
                        queue[back++] = (Point){nx,ny};  // в очередь
                }
            }
        }
    }

    // оставляем только море
    for(int i=0;i<h;i++)
    {
        for(int j=0;j<w;j++)
        {
            if(!sea[i][j])
                img[i][j] = 0;
        }
    }

    for(int i=0;i<h;i++)
        free(sea[i]);

    free(sea);
    free(queue);
}

//оставляем только яркие точки (танкеры)
void threshold_image(int **img, int w, int h, int threshold)
{
    for(int i=0;i<h;i++) // строка
    {
        for(int j=0;j<w;j++) // столбец
        {
            if(img[i][j] > threshold)
                img[i][j] = 1; // белый
            else
                img[i][j] = 0; // чёрный
        }
    }
}