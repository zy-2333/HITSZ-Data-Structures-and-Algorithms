#include <stdio.h>
#include <stdlib.h>

typedef struct // 定义信封结构体
{
    int width;
    int height;
} Envelope;

// 比较函数：先按宽度升序，宽度相同则按高度降序
int com(const void *a, const void *b)
{
    Envelope *e1 = (Envelope *)a; // 将指针转换为结构体指针
    Envelope *e2 = (Envelope *)b;
    if (e1->width != e2->width)
    {
        return e1->width - e2->width;
    }
    else
    {
        return e2->height - e1->height;
    }
}

// 二分查找第一个大于等于目标的位置
int find_first_ge(int *dp, int len, int target)
{
    int left = 0, right = len - 1;
    int ans = len;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        if (dp[mid] >= target)
        {
            ans = mid;
            right = mid - 1;
        }
        else
        {
            left = mid + 1;
        }
    }
    return ans;
}

int maxEnvelopes(Envelope *envelopes, int n)
{
    if (n == 0)
        return 0;

    // 按规则排序信封
    qsort(envelopes, n, sizeof(Envelope), com);

    // 提取高度数组
    int *heights = (int *)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++)
    {
        heights[i] = envelopes[i].height;
    }

    int *dp = (int *)malloc(n * sizeof(int));
    int len = 0;

    for (int i = 0; i < n; i++)
    {
        int h = heights[i];
        int idx = find_first_ge(dp, len, h);
        if (idx == len)
        {
            dp[len++] = h; // 扩展序列长度
        }
        else
        {
            dp[idx] = h; // 更新最小末尾值
        }
    }

    free(heights);
    free(dp);
    return len;
}

int main()
{
    int n;
    scanf("%d", &n);

    Envelope *envelopes = (Envelope *)malloc(n * sizeof(Envelope));
    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &envelopes[i].width, &envelopes[i].height);
    }

    int result = maxEnvelopes(envelopes, n);
    printf("%d\n", result);

    free(envelopes);
    return 0;
}