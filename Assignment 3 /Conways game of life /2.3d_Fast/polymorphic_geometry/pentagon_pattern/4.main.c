/*
 * Program: Hollow Pentagon Pattern Printer
 *
 * Pattern Description:
 * This program prints a symmetrical hollow pentagon made of asterisks ('*')
 * for any odd positive integer N (N >= 3).
 *
 * Geometric & Grid Details (0-indexed):
 * - Length of each side: N asterisks (all 5 sides have N stars, sharing vertices).
 * - Total height (rows): 2*N - 1 rows (from row 0 to row 2*N - 2).
 * - Maximum width (columns): 4*N - 3 columns (at the widest row N - 1).
 * - Position of the center: Row (N - 1), Column (2*N - 2)
 *   [or Row N, Column (2*N - 1) if 1-indexed].
 * - Structure:
 *   1. Upper V-roof (rows 0 to N - 1): expands outward by 2 spaces per row on each side.
 *   2. Lower tapering sides (rows N to 2*N - 3): narrows inward by 1 space per row on each side.
 *   3. Bottom horizontal base (row 2*N - 2): N asterisks separated by single spaces.
 */

#include <stdio.h>

int main() {
    int n, row, space, i;

    // Step 1: Prompt the user to enter an odd value for N
    printf("Enter an odd value of N (N >= 3): ");
    scanf("%d", &n);

    // Step 2: Validate that N is an odd number greater than or equal to 3
    if (n < 3 || n % 2 == 0) {
        printf("Invalid input! Please enter an odd integer >= 3.\n");
        return 1;
    }

    printf("\n");

    // Step 3: Print the upper expanding part of the pentagon (rows 0 to N - 1)
    for (row = 0; row < n; row++) {
        // Print leading spaces before the left edge
        for (space = 0; space < 2 * (n - 1 - row); space++) {
            printf(" ");
        }

        // Print the top vertex or left edge star
        printf("*");

        // For rows below the top vertex, print inner spaces and the right edge star
        if (row > 0) {
            for (space = 0; space < 4 * row - 1; space++) {
                printf(" ");
            }
            printf("*");
        }

        printf("\n");
    }

    // Step 4: Print the lower tapering sides of the pentagon (N - 2 rows)
    for (row = 1; row <= n - 2; row++) {
        // Print leading spaces (increases by 1 each row)
        for (space = 0; space < row; space++) {
            printf(" ");
        }

        // Print the left slanted edge star
        printf("*");

        // Print inner spaces (decreases by 2 each row)
        for (space = 0; space < (4 * n - 5) - 2 * row; space++) {
            printf(" ");
        }

        // Print the right slanted edge star
        printf("*");
        printf("\n");
    }

    // Step 5: Print the bottom horizontal base of the pentagon (N stars)
    for (space = 0; space < n - 1; space++) {
        printf(" ");
    }
    for (i = 0; i < n; i++) {
        printf("*");
        if (i < n - 1) {
            printf(" "); // Single space between base stars
        }
    }
    printf("\n");

    return 0;
}
