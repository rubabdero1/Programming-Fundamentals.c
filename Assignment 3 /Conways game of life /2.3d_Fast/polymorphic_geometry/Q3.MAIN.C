#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

typedef struct
{
    int type;
    float x, y;
} Dot;

typedef struct
{
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct
{
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct
{
    int type;
    float x, y, side;
} Square;

typedef struct
{
    int type;
    float x, y, width, height;
} Rectangle;

float calculateProperty(void *shapePtr, int propertyType)
{
    int type = *(int *)shapePtr;

    switch (type)
    {
        case 0:
        {
            Dot *d = (Dot *)shapePtr;

            if (propertyType == DISTANCE)
                return sqrt(d->x * d->x + d->y * d->y);

            break;
        }

        case 1:
        {
            Line *l = (Line *)shapePtr;

            if (propertyType == PERIMETER)
            {
                float dx = l->x2 - l->x1;
                float dy = l->y2 - l->y1;

                return sqrt(dx * dx + dy * dy);
            }

            if (propertyType == DISTANCE)
                return sqrt(l->x1 * l->x1 + l->y1 * l->y1);

            break;
        }

        case 2:
        {
            Triangle *t = (Triangle *)shapePtr;

            float a = sqrt(pow(t->x2 - t->x1, 2) +
                           pow(t->y2 - t->y1, 2));

            float b = sqrt(pow(t->x3 - t->x2, 2) +
                           pow(t->y3 - t->y2, 2));

            float c = sqrt(pow(t->x1 - t->x3, 2) +
                           pow(t->y1 - t->y3, 2));

            if (propertyType == PERIMETER)
                return a + b + c;

            if (propertyType == AREA)
            {
                float s = (a + b + c) / 2;
                return sqrt(s * (s - a) * (s - b) * (s - c));
            }

            if (propertyType == DISTANCE)
                return sqrt(t->x1 * t->x1 + t->y1 * t->y1);

            break;
        }

        case 3:
        {
            Square *s = (Square *)shapePtr;

            if (propertyType == AREA)
                return s->side * s->side;

            if (propertyType == PERIMETER)
                return 4 * s->side;

            if (propertyType == DISTANCE)
                return sqrt(s->x * s->x + s->y * s->y);

            break;
        }

        case 4:
        {
            Rectangle *r = (Rectangle *)shapePtr;

            if (propertyType == AREA)
                return r->width * r->height;

            if (propertyType == PERIMETER)
                return 2 * (r->width + r->height);

            if (propertyType == DISTANCE)
                return sqrt(r->x * r->x + r->y * r->y);

            break;
        }
    }

    return -1;
}

int main()
{
    void *shapes[5];

    Dot *d = (Dot *)malloc(sizeof(Dot));
    Line *l = (Line *)malloc(sizeof(Line));
    Triangle *t = (Triangle *)malloc(sizeof(Triangle));
    Square *s = (Square *)malloc(sizeof(Square));
    Rectangle *r = (Rectangle *)malloc(sizeof(Rectangle));

    if (d == NULL || l == NULL || t == NULL ||
        s == NULL || r == NULL)
    {
        printf("Memory allocation failed.\n");

        free(d);
        free(l);
        free(t);
        free(s);
        free(r);

        return 1;
    }

    d->type = 0;
    d->x = 3;
    d->y = 4;

    l->type = 1;
    l->x1 = 0;
    l->y1 = 0;
    l->x2 = 3;
    l->y2 = 4;

    t->type = 2;
    t->x1 = 0;
    t->y1 = 0;
    t->x2 = 4;
    t->y2 = 0;
    t->x3 = 0;
    t->y3 = 3;

    s->type = 3;
    s->x = 0;
    s->y = 0;
    s->side = 5;

    r->type = 4;
    r->x = 0;
    r->y = 0;
    r->width = 6;
    r->height = 4;

    shapes[0] = d;
    shapes[1] = l;
    shapes[2] = t;
    shapes[3] = s;
    shapes[4] = r;

    for (int i = 0; i < 5; i++)
    {
        printf("\nShape Type: %d\n", i);

        float area = calculateProperty(shapes[i], AREA);
        float perimeter = calculateProperty(shapes[i], PERIMETER);
        float distance = calculateProperty(shapes[i], DISTANCE);

        if (area != -1)
            printf("Area: %.2f\n", area);

        if (perimeter != -1)
            printf("Perimeter/Length: %.2f\n", perimeter);

        if (distance != -1)
            printf("Distance from Origin: %.2f\n", distance);
    }

    free(d);
    free(l);
    free(t);
    free(s);
    free(r);

    return 0;
}
