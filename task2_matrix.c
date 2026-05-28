/*
 * ============================================================
 *  CodeAlpha C Internship — Task 2: Matrix Operations
 *  Implements: Addition, Multiplication, Transpose
 *  Uses functions and 2D arrays for modularity.
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>

#define MAX 10

/* ── Utility: read a matrix from user ─────────────────────── */
void readMatrix(double m[MAX][MAX], int rows, int cols, const char *name)
{
    printf("\n  Enter elements for Matrix %s (%d x %d):\n", name, rows, cols);
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
        {
            printf("    %s[%d][%d] = ", name, i, j);
            scanf("%lf", &m[i][j]);
        }
}

/* ── Utility: print a matrix ──────────────────────────────── */
void printMatrix(double m[MAX][MAX], int rows, int cols, const char *label)
{
    printf("\n  [ %s ]\n", label);
    for (int i = 0; i < rows; i++)
    {
        printf("  | ");
        for (int j = 0; j < cols; j++)
            printf("%8.2lf ", m[i][j]);
        printf("|\n");
    }
}

/* ── Matrix Addition ──────────────────────────────────────── */
void addMatrices(double A[MAX][MAX], double B[MAX][MAX],
                 double C[MAX][MAX], int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            C[i][j] = A[i][j] + B[i][j];
}

/* ── Matrix Multiplication ────────────────────────────────── */
void multiplyMatrices(double A[MAX][MAX], double B[MAX][MAX],
                      double C[MAX][MAX],
                      int rA, int cA, int cB)
{
    for (int i = 0; i < rA; i++)
        for (int j = 0; j < cB; j++)
        {
            C[i][j] = 0;
            for (int k = 0; k < cA; k++)
                C[i][j] += A[i][k] * B[k][j];
        }
}

/* ── Matrix Transpose ─────────────────────────────────────── */
void transposeMatrix(double A[MAX][MAX], double T[MAX][MAX],
                     int rows, int cols)
{
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j][i] = A[i][j];
}

/* ── Menu ─────────────────────────────────────────────────── */
void showMenu(void)
{
    printf("\n╔═══════════════════════════╗\n");
    printf("║    MATRIX OPERATIONS      ║\n");
    printf("╠═══════════════════════════╣\n");
    printf("║  1. Matrix Addition       ║\n");
    printf("║  2. Matrix Multiplication ║\n");
    printf("║  3. Matrix Transpose      ║\n");
    printf("║  4. Exit                  ║\n");
    printf("╚═══════════════════════════╝\n");
    printf("  Choice: ");
}

int main(void)
{
    double A[MAX][MAX], B[MAX][MAX], C[MAX][MAX], T[MAX][MAX];
    int    choice, rA, cA, rB, cB;

    printf("\n  Welcome to CodeAlpha Matrix Operations!\n");

    while (1)
    {
        showMenu();
        scanf("%d", &choice);

        if (choice == 4)
        {
            printf("\n  Exiting. Goodbye!\n\n");
            break;
        }

        switch (choice)
        {
            /* ── Addition ── */
            case 1:
                printf("\n  Enter dimensions for both matrices (must be equal).\n");
                printf("  Rows: "); scanf("%d", &rA);
                printf("  Cols: "); scanf("%d", &cA);

                readMatrix(A, rA, cA, "A");
                readMatrix(B, rA, cA, "B");
                addMatrices(A, B, C, rA, cA);

                printMatrix(A, rA, cA, "Matrix A");
                printMatrix(B, rA, cA, "Matrix B");
                printMatrix(C, rA, cA, "A + B (Result)");
                break;

            /* ── Multiplication ── */
            case 2:
                printf("\n  Enter dimensions of Matrix A:\n");
                printf("  Rows: "); scanf("%d", &rA);
                printf("  Cols: "); scanf("%d", &cA);
                printf("  Enter dimensions of Matrix B:\n");
                printf("  Rows (must equal cols of A = %d): ", cA);
                scanf("%d", &rB);

                if (rB != cA)
                {
                    printf("  [!] Incompatible dimensions for multiplication.\n");
                    break;
                }
                printf("  Cols of B: "); scanf("%d", &cB);

                readMatrix(A, rA, cA, "A");
                readMatrix(B, rB, cB, "B");
                multiplyMatrices(A, B, C, rA, cA, cB);

                printMatrix(A, rA, cA, "Matrix A");
                printMatrix(B, rB, cB, "Matrix B");
                printMatrix(C, rA, cB, "A × B (Result)");
                break;

            /* ── Transpose ── */
            case 3:
                printf("\n  Enter dimensions of Matrix A:\n");
                printf("  Rows: "); scanf("%d", &rA);
                printf("  Cols: "); scanf("%d", &cA);

                readMatrix(A, rA, cA, "A");
                transposeMatrix(A, T, rA, cA);

                printMatrix(A, rA, cA, "Matrix A");
                printMatrix(T, cA, rA, "Transpose of A");
                break;

            default:
                printf("  [!] Invalid choice. Please enter 1-4.\n");
        }
    }

    return 0;
}
