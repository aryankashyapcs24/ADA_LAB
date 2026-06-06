#include <stdio.h>
#include <time.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int knapsackDP(int n, int M, int W[], int P[])
{
    int table[n + 1][M + 1];

    for (int i = 0; i <= n; i++)
        table[i][0] = 0;

    for (int j = 0; j <= M; j++)
        table[0][j] = 0;

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= M; j++)
        {
            if (j < W[i])
                table[i][j] = table[i - 1][j];
            else
                table[i][j] = max(table[i - 1][j],
                                  P[i] + table[i - 1][j - W[i]]);
        }
    }

    return table[n][M];
}

int main()
{
    int n, M;

    printf("Enter number of objects: ");
    scanf("%d", &n);

    int W[n + 1], P[n + 1];

    printf("Enter weights:\n");

    for (int i = 1; i <= n; i++)
        scanf("%d", &W[i]);

    printf("Enter profits:\n");

    for (int i = 1; i <= n; i++)
        scanf("%d", &P[i]);

    printf("Enter knapsack capacity: ");
    scanf("%d", &M);

    clock_t start, end;

    start = clock();

    int result = knapsackDP(n, M, W, P);

    end = clock();

    double time_taken =
        ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Maximum Profit = %d\n", result);

    printf("Execution Time = %lf seconds\n", time_taken);

    return 0;
}