#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int type;
    double x;
    double y;
} Dot;

typedef struct
{
    int type;
    double x1, y1;
    double x2, y2;
} Line;

int compare(const void *a, const void *b)
{
    Dot *p1 = (Dot *)a;
    Dot *p2 = (Dot *)b;

    if (p1->x < p2->x)
        return -1;

    if (p1->x > p2->x)
        return 1;

    if (p1->y < p2->y)
        return -1;

    if (p1->y > p2->y)
        return 1;

    return 0;
}

double cross(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) -
           (b.y - a.y) * (c.x - a.x);
}

int main()
{
    FILE *fp = fopen("points.txt", "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    int N;

    if (fscanf(fp, "%d", &N) != 1 || N < 3 ||
        N > 1000000)
    {
        printf("Invalid number of points.\n");
        fclose(fp);
        return 1;
    }

    Dot *points = (Dot *)malloc(N * sizeof(Dot));

    if (points == NULL)
    {
        printf("Memory allocation failed.\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < N; i++)
    {
        points[i].type = 0;

        if (fscanf(fp, " %lf , %lf",
                   &points[i].x, &points[i].y) != 2)
        {
            printf("Invalid file data.\n");

            free(points);
            fclose(fp);
            return 1;
        }
    }
//closing file if i dont do it program will crash
    fclose(fp);

    qsort(points, N, sizeof(Dot), compare);

    int unique = 0;

    for (int i = 0; i < N; i++)
    {
        if (unique == 0 ||
            points[i].x != points[unique - 1].x ||
            points[i].y != points[unique - 1].y)
        {
            points[unique] = points[i];
            unique++;
        }
    }

    if (unique < 2)
    {
        printf("Not enough distinct points.\n");
        free(points);
        return 1;
    }

    Dot *hull = (Dot *)malloc(2 * unique * sizeof(Dot));

    if (hull == NULL)
    {
        printf("Memory allocation failed.\n");
        free(points);
        return 1;
    }

    int k = 0;

    for (int i = 0; i < unique; i++)
    {
        while (k >= 2 &&
               cross(hull[k - 2], hull[k - 1], points[i]) <= 0)
        {
            k--;
        }

        hull[k++] = points[i];
    }

    int t = k + 1;

    for (int i = unique - 2; i >= 0; i--)
    {
        while (k >= t &&
               cross(hull[k - 2], hull[k - 1], points[i]) <= 0)
        {
            k--;
        }

        hull[k++] = points[i];
    }

    if (k > 1)
        k--;

    Line *edges = (Line *)malloc(k * sizeof(Line));

    if (edges == NULL)
    {
        printf("Memory allocation failed.\n");

        free(points);
        free(hull);
        return 1;
    }

    printf("Convex Hull Points:\n");

    for (int i = 0; i < k; i++)
    {
        printf("(%.4lf, %.4lf)\n",
               hull[i].x, hull[i].y);
    }

    // Connecting consecutive hull points for understanding 
    printf("\nConvex Hull Lines:\n");

    for (int i = 0; i < k; i++)
    {
        edges[i].type = 1;

        edges[i].x1 = hull[i].x;
        edges[i].y1 = hull[i].y;

        edges[i].x2 = hull[(i + 1) % k].x;
        edges[i].y2 = hull[(i + 1) % k].y;

        printf("(%.4lf, %.4lf) to (%.4lf, %.4lf)\n",
               edges[i].x1, edges[i].y1,
               edges[i].x2, edges[i].y2);
    }

    free(points);
    free(hull);
    free(edges);

    return 0;
}
