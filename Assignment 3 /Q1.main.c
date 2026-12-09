#include <stdio.h>
#include <stdlib.h>

int **createGrid(int n)
{
    int **grid = (int **)malloc(n * sizeof(int *));

    if (grid == NULL)
        return NULL;

    for (int i = 0; i < n; i++)
    {
        grid[i] = (int *)malloc(n * sizeof(int));

        if (grid[i] == NULL)
        {
            for (int j = 0; j < i; j++)
                free(grid[j]);

            free(grid);
            return NULL;
        }
    }

    return grid;
}

void freeGrid(int **grid, int n)
{
    for (int i = 0; i < n; i++)
    {
        free(grid[i]);
    }

    free(grid);
}

void displayGrid(int **grid, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            printf("%d ", grid[i][j]);
        }

        printf("\n");
    }
}

int countNeighbors(int **grid, int n, int row, int col)
{
    int count = 0;

    for (int i = row - 1; i <= row + 1; i++)
    {
        for (int j = col - 1; j <= col + 1; j++)
        {
            if (i >= 0 && i < n && j >= 0 && j < n)
            {
                if (i != row || j != col)
                {
                    count += grid[i][j];
                }
            }
        }
    }

    return count;
}

void nextGeneration(int **curr, int **next, int n)
{
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            int neighbors = countNeighbors(curr, n, i, j);

            if (curr[i][j] == 1)
            {
                if (neighbors == 2 || neighbors == 3)
                    next[i][j] = 1;
                else
                    next[i][j] = 0;
            }
            else
            {
                if (neighbors == 3)
                    next[i][j] = 1;
                else
                    next[i][j] = 0;
            }
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("File could not be opened\n");
        return 1;
    }

    int n, generations;

    if (fscanf(fp, "%d", &n) != 1 ||
        fscanf(fp, "%d", &generations) != 1 ||
        n <= 0 || generations < 0)
    {
        printf("Invalid input\n");
        fclose(fp);
        return 1;
    }

    int **curr_grid = createGrid(n);
    int **next_grid = createGrid(n);

    if (curr_grid == NULL || next_grid == NULL)
    {
        printf("Memory allocation failed.\n");

        if (curr_grid != NULL)
            freeGrid(curr_grid, n);

        if (next_grid != NULL)
            freeGrid(next_grid, n);

        fclose(fp);
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (fscanf(fp, "%d", &curr_grid[i][j]) != 1 ||
                (curr_grid[i][j] != 0 && curr_grid[i][j] != 1))
            {
                printf("Invalid grid data.\n");

                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }
        }
    }

    fclose(fp);

    for (int g = 0; g < generations; g++)
    {
        nextGeneration(curr_grid, next_grid, n);

        
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;
    }

    printf("Final Grid:\n");
    displayGrid(curr_grid, n);

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);

    return 0;
}
