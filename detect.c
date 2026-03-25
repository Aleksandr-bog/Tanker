#include <stdlib.h>
#include "detect.h"

typedef struct {
    int x;
    int y;
} Point;

int count_tankers(int **img, int w, int h, int min_size, int max_size)
{
    // чтобы не считать один пиксель дважды
    int **visited = malloc(h * sizeof(int*));
    for(int i=0;i<h;i++)
        visited[i] = calloc(w, sizeof(int));

    //обход в ширину
    Point *queue = malloc(w * h * sizeof(Point)); // безопасный запас

    int count = 0;

    for(int i=0;i<h;i++)
    {
        for(int j=0;j<w;j++)
        {
            // не обработанный пиксель
            if(img[i][j] == 1 && !visited[i][j])
            {
                int front = 0, back = 0;
                int size = 0;

                // встаём в начало 
                queue[back++] = (Point){i,j};
                visited[i][j] = 1;

                // идём по соседям
                while(front < back)
                {
                    Point p = queue[front++];
                    size++;

                    // смещения
                    int dx[4] = {1,-1,0,0}; // строка
                    int dy[4] = {0,0,1,-1}; // столбец

                    for(int k=0;k<4;k++)
                    {
                        int nx = p.x + dx[k];
                        int ny = p.y + dy[k];

                        // границы и условия 
                        if(nx>=0 && ny>=0 && nx<h && ny<w)
                        {
                            if(img[nx][ny] == 1 && !visited[nx][ny])
                            {
                                visited[nx][ny] = 1;

                                if(back < w*h) // защита
                                    queue[back++] = (Point){nx,ny};
                            }
                        }
                    }
                }

                // найденный танкер 
                if(size >= 1 && size <= 1)
                    count++;
            }
        }
    }

    for(int i=0;i<h;i++)
        free(visited[i]);

    free(visited);
    free(queue);

    return count;
}