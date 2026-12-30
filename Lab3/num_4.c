#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct // 字符频率结构体
{
    char ch;
    int freq;
} CharFreq;

int compare(const void *a, const void *b) // 比较函数
{
    const CharFreq *ca = (const CharFreq *)a;
    const CharFreq *cb = (const CharFreq *)b;
    // 降序排列频率，升序排列
    return (ca->freq != cb->freq) ? (cb->freq - ca->freq) : (ca->ch - cb->ch);
}

char *frequencySort(char *s) // 频率排序函数
{
    int freq[128] = {0};
    // 统计字符频率
    for (int i = 0; s[i] != '\0'; ++i)
        freq[(int)s[i]]++;

    // 收集有效字符
    int count = 0;
    for (int i = 0; i < 128; ++i)
        if (freq[i] > 0)
        {
            count++;
        }

    CharFreq *arr = malloc(count * sizeof(CharFreq));
    for (int i = 0, idx = 0; i < 128; ++i) // 遍历
    {
        if (freq[i] > 0)
        {
            arr[idx++] = (CharFreq){(char)i, freq[i]};
        }
    }

    // 使用标准库快速排序[9,10](@ref)
    qsort(arr, count, sizeof(CharFreq), compare);

    // 构建结果字符串
    char *result = malloc(strlen(s) + 1);
    int pos = 0;
    for (int i = 0; i < count; ++i)
    {
        for (int j = 0; j < arr[i].freq; ++j)
        {
            result[pos++] = arr[i].ch; // 添加字符到结果字符串
        }
    }
    result[pos] = '\0';

    free(arr);
    return result;
}

int main()
{
    char s[1000];
    scanf("%s", s);
    char *result = frequencySort(s);
    printf("%s\n", result);
    free(result);
    return 0;
}