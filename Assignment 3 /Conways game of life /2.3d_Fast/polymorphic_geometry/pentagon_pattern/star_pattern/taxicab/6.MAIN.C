#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

typedef unsigned long long ull;

typedef struct
{
    ull sum;
    ull a;
    ull b;
} Pair;

Pair *heap = NULL;
int size = 0;
int capacity = 0;

int makePair(ull a, ull b, Pair *p)
{
    if (a > ULLONG_MAX / a / a ||
        b > ULLONG_MAX / b / b)
        return 0;

    ull x = a * a * a;
    ull y = b * b * b;

    if (x > ULLONG_MAX - y)
        return 0;

    p->a = a;
    p->b = b;
    p->sum = x + y;

    return 1;
}

int insert(Pair p)
{
    if (size == capacity)
    {
        int newCapacity = capacity == 0 ? 16 : capacity * 2;

        Pair *temp = realloc(heap, newCapacity * sizeof(Pair));

        if (temp == NULL)
            return 0;

        heap = temp;
        capacity = newCapacity;
    }

    int i = size;
    size++;

    while (i > 0 && heap[(i - 1) / 2].sum > p.sum)
    {
        heap[i] = heap[(i - 1) / 2];
        i = (i - 1) / 2;
    }

    heap[i] = p;

    return 1;
}

Pair removeMin()
{
    Pair result = heap[0];
    Pair last = heap[size - 1];

    size--;

    if (size > 0)
    {
        int i = 0;

        while (2 * i + 1 < size)
        {
            int child = 2 * i + 1;

            if (child + 1 < size &&
                heap[child + 1].sum < heap[child].sum)
            {
                child++;
            }

            if (last.sum <= heap[child].sum)
                break;

            heap[i] = heap[child];
            i = child;
        }

        heap[i] = last;
    }

    return result;
}

int main(int argc, char *argv[])
{
    if (argc != 2 || argv[1][0] == '-')
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }

    char *end;
    ull N = strtoull(argv[1], &end, 10);

    if (*argv[1] == '\0' || *end != '\0' ||
        N == 0 || N > INT_MAX)
    {
        printf("Invalid N.\n");
        return 1;
    }

    Pair p;

    makePair(1, 1, &p);
    insert(p);

    ull nextA = 2;
    ull found = 0;

    while (found < N)
    {
        if (size == 0)
            break;

        ull currentSum = heap[0].sum;

        ull firstA = 0, firstB = 0;
        ull secondA = 0, secondB = 0;
        int count = 0;

        while (1)
        {
            // Add new rows when their minimum sum is small enough
            while (1)
            {
                Pair newPair;

                if (!makePair(nextA, nextA, &newPair))
                    break;

                if (newPair.sum > currentSum)
                    break;

                if (!insert(newPair))
                {
                    free(heap);
                    return 1;
                }

                nextA++;
            }

            if (size == 0 || heap[0].sum != currentSum)
                break;

            Pair temp = removeMin();

            if (count == 0)
            {
                firstA = temp.a;
                firstB = temp.b;
            }
            else if (count == 1)
            {
                secondA = temp.a;
                secondB = temp.b;
            }

            count++;

            Pair nextPair;

            if (temp.b < ULLONG_MAX &&
                makePair(temp.a, temp.b + 1, &nextPair))
            {
                if (!insert(nextPair))
                {
                    free(heap);
                    return 1;
                }
            }
        }

        if (count >= 2)
        {
            found++;

            printf("%llu. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                   found, currentSum,
                   firstA, firstB,
                   secondA, secondB);
        }
    }

    if (found < N)
        printf("Number range exhausted before finding N values.\n");

    free(heap);

    return 0;
}
