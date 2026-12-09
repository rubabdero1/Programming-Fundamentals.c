#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void fft1D(float *real, float *imag, int N);

typedef struct
{
    float ***v;
    float **rows;
    float *data;
} Volume;

Volume createVolume(int N)
{
    Volume a;

    a.v = (float ***)malloc(N * sizeof(float **));
    a.rows = (float **)malloc(N * N * sizeof(float *));
    a.data = (float *)calloc(N * N * N, sizeof(float));

    if (a.v == NULL || a.rows == NULL || a.data == NULL)
    {
        free(a.v);
        free(a.rows);
        free(a.data);

        a.v = NULL;
        a.rows = NULL;
        a.data = NULL;

        return a;
    }

    for (int z = 0; z < N; z++)
    {
        a.v[z] = &a.rows[z * N];

        for (int y = 0; y < N; y++)
        {
            a.v[z][y] = &a.data[z * N * N + y * N];
        }
    }

    return a;
}
// for me to understand
void freeVolume(Volume a)
{
    free(a.v);
    free(a.rows);
    free(a.data);
}

void fft2D(float **real, float **imag, int N)
{
    float *tempReal = (float *)malloc(N * sizeof(float));
    float *tempImag = (float *)malloc(N * sizeof(float));

    if (tempReal == NULL || tempImag == NULL)
    {
        free(tempReal);
        free(tempImag);
        return;
    }

    for (int i = 0; i < N; i++)
    {
        fft1D(real[i], imag[i], N);
    }

    for (int j = 0; j < N; j++)
    {
        for (int i = 0; i < N; i++)
        {
            tempReal[i] = real[i][j];
            tempImag[i] = imag[i][j];
        }

        fft1D(tempReal, tempImag, N);

        for (int i = 0; i < N; i++)
        {
            real[i][j] = tempReal[i];
            imag[i][j] = tempImag[i];
        }
    }

    free(tempReal);
    free(tempImag);
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s grid3d.txt\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL)
    {
        printf("File could not be opened.\n");
        return 1;
    }

    int N;

    if (fscanf(fp, "%d", &N) != 1 || N <= 0)
    {
        printf("Invalid dimension.\n");
        fclose(fp);
        return 1;
    }

    Volume real = createVolume(N);
    Volume imag = createVolume(N);

    Volume transReal = createVolume(N);
    Volume transImag = createVolume(N);

    if (real.v == NULL || imag.v == NULL ||
        transReal.v == NULL || transImag.v == NULL)
    {
        printf("Memory allocation failed.\n");

        freeVolume(real);
        freeVolume(imag);
        freeVolume(transReal);
        freeVolume(transImag);

        fclose(fp);
        return 1;
    }

    for (int z = 0; z < N; z++)
    {
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++)
            {
                if (fscanf(fp, "%f", &real.v[z][y][x]) != 1)
                {
                    printf("Invalid input data.\n");

                    freeVolume(real);
                    freeVolume(imag);
                    freeVolume(transReal);
                    freeVolume(transImag);

                    fclose(fp);
                    return 1;
                }

                imag.v[z][y][x] = 0;
            }
        }
    }

    fclose(fp);

    for (int z = 0; z < N; z++)
    {
        fft2D(real.v[z], imag.v[z], N);
    }

    // Transpose the 3D volume
    for (int z = 0; z < N; z++)
    {
        for (int y = 0; y < N; y++)
        {
            for (int x = 0; x < N; x++)
            {
                transReal.v[z][y][x] = real.v[x][y][z];
                transImag.v[z][y][x] = imag.v[x][y][z];
            }
        }
    }

    for (int z = 0; z < N; z++)
    {
        fft2D(transReal.v[z], transImag.v[z], N);
    }

    printf("Magnitude of final spectrum at z = 0:\n");

    for (int y = 0; y < N; y++)
    {
        for (int x = 0; x < N; x++)
        {
            float magnitude = sqrt(
                transReal.v[0][y][x] * transReal.v[0][y][x] +
                transImag.v[0][y][x] * transImag.v[0][y][x]
            );

            printf("%.2f ", magnitude);
        }

        printf("\n");
    }

    freeVolume(real);
    freeVolume(imag);
    freeVolume(transReal);
    freeVolume(transImag);

    return 0;
}
