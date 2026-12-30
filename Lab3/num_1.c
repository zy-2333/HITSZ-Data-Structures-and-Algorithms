#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int max(int a, int b) // 求最大值函数
{
    return a > b ? a : b;
}

int main()
{
    int C, n, i, j;
    scanf("%d %d", &C, &n); // 输入容量和物品数量

    int *c = (int *)malloc(n * sizeof(int)); // 创建时间数组和价值数组
    int *w = (int *)malloc(n * sizeof(int));

    for (int i = 0; i < n; ++i)
    {
        scanf("%d %d", &c[i], &w[i]); // 输入时间和价值
    }

    // 初始化dp数组
    int *dp = (int *)calloc(C + 1, sizeof(int));

    // 完全背包
    for (i = 0; i < n; ++i)
    {
        for (j = c[i]; j <= C; ++j)
        { // 正序遍历时间
            dp[j] = max(dp[j], dp[j - c[i]] + w[i]);
        }
    }

    printf("%d\n", dp[C]); // 输出最大价值

    free(c); // 释放内存
    free(w);
    free(dp);

    return 0;
}