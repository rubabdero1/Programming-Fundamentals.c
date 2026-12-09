#include <stdio.h>

void printPattern(int n)
{
    int mid = n / 2;

    for (int i = 0; i <= mid; i++)
    {
        for (int j = 0; j < mid - i; j++)
            printf(" ");

        for (int j = 0; j <= 2 * i; j++)
        {
            if (j == 0 || j == 2 * i || i == mid)
                printf("* ");
            else
                printf("  ");
        }

        printf("\n");
    }

    for (int i = mid - 1; i >= 0; i--)
    {
        for (int j = 0; j < mid - i; j++)
            printf(" ");

        for (int j = 0; j <= 2 * i; j++)
        {
            if (j == 0 || j == 2 * i)
                printf("* ");
            else
                printf("  ");
        }

        printf("\n");
    }
}

int main()
{
    int N;

    printf("Enter an odd value of N: ");
    scanf("%d", &N);

    if (N < 3 || N % 2 == 0)
    {
        printf("Enter an odd number greater than or equal to 3.\n");
        return 0;
    }

    // Print both patterns
    printPattern(N);
    printf("\n");
    printPattern(N);

    return 0;
}
