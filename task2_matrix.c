#include <stdio.h>
#include <stdlib.h>
#define MAX 10

int readInt(void) {
    int x;
    if (scanf("%d", &x) != 1) {
        printf("Invalid input\n");
        exit(1);
    }
    return x;
}

void readMatrix(int m[MAX][MAX], int *r, int *c) {
    printf("Enter rows and columns (1-%d): ", MAX);
    *r = readInt();
    *c = readInt();
    if (*r < 1 || *r > MAX || *c < 1 || *c > MAX) {
        printf("Invalid size\n");
        exit(1);
    }
    printf("Enter %d elements:\n", (*r) * (*c));
    for (int i = 0; i < *r; i++)
        for (int j = 0; j < *c; j++)
            m[i][j] = readInt();
}

void printMatrix(int m[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            printf("%6d ", m[i][j]);
        printf("\n");
    }
}

void add(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            res[i][j] = a[i][j] + b[i][j];
}

void multiply(int a[MAX][MAX], int b[MAX][MAX], int res[MAX][MAX],
              int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++)
        for (int j = 0; j < c2; j++) {
            res[i][j] = 0;
            for (int k = 0; k < c1; k++)
                res[i][j] += a[i][k] * b[k][j];
        }
}

void transpose(int a[MAX][MAX], int res[MAX][MAX], int r, int c) {
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            res[j][i] = a[i][j];
}

int main(void) {
    int a[MAX][MAX], b[MAX][MAX], res[MAX][MAX];
    int r1, c1, r2, c2, choice;

    while (1) {
        printf("\n1.Addition  2.Multiplication  3.Transpose  4.Exit\nChoice: ");
        choice = readInt();

        if (choice == 4)
            break;
        if (choice < 1 || choice > 3) {
            printf("Invalid choice\n");
            continue;
        }

        printf("First matrix\n");
        readMatrix(a, &r1, &c1);

        if (choice == 3) {
            transpose(a, res, r1, c1);
            printf("Transpose:\n");
            printMatrix(res, c1, r1);
            continue;
        }

        printf("Second matrix\n");
        readMatrix(b, &r2, &c2);

        if (choice == 1) {
            if (r1 != r2 || c1 != c2) {
                printf("Addition needs matrices of the same size\n");
                continue;
            }
            add(a, b, res, r1, c1);
            printf("Sum:\n");
            printMatrix(res, r1, c1);
        } else {
            if (c1 != r2) {
                printf("Columns of first must equal rows of second\n");
                continue;
            }
            multiply(a, b, res, r1, c1, c2);
            printf("Product:\n");
            printMatrix(res, r1, c2);
        }
    }
    return 0;
}
