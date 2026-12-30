#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int original; // 原始数字
    int mapped;   // 映射数字
    int index;    // 原始数字在数组中的索引（遵守排序规则）
} MappNum;

int getMapped(int num, int *mapping) // 获取映射数字
{
    if (num == 0)
    {
        return mapping[0];
    }
    int value = 0; // 映射数字
    int base = 1;  // 进制

    while (num > 0)
    {
        int digit = num % 10;
        value = mapping[digit] * base + value; // 映射数字
        base *= 10;                            // 进位
        num /= 10;                             // 求余（取出位置上的数字）
    }
    return value;
}

int cmp(const void *a, const void *b) // 映射数字排序
{
    MappNum *ma = (MappNum *)a;
    MappNum *mb = (MappNum *)b;
    return (ma->mapped != mb->mapped) ? (ma->mapped - mb->mapped) : (ma->index - mb->index);
}

/******************* 排序 *******************/
void sortJumbled(int *mapping, int *nums, int numsSize)
{
    int *res_nums = (int *)malloc(numsSize * sizeof(int)); // 存储排序后的数字
    MappNum *arr = malloc(numsSize * sizeof(MappNum));     // 存储原始数字和映射数字
    for (int i = 0; i < numsSize; i++)                     // 遍历原始数字数组
    {
        arr[i].original = nums[i];
        arr[i].mapped = getMapped(nums[i], mapping);
        arr[i].index = i;
    }

    qsort(arr, numsSize, sizeof(MappNum), cmp); // 快速排序

    for (int i = 0; i < numsSize; i++) // 遍历排序后的数组
    {
        res_nums[i] = arr[i].original;
    }
    for (int i = 0; i < numsSize; i++)
    {
        printf("%d ", res_nums[i]);
    }

    printf("\n");
    free(arr);
    free(res_nums);
}
/*****************************************************/

/******************* 读取数据 *******************/
void readInput(int **mapping, int **nums, int *numsSize)
{
    scanf("%d", numsSize);

    *mapping = (int *)malloc(10 * sizeof(int));
    for (int i = 0; i < 10; i++)
    {
        scanf("%d", &((*mapping)[i]));
    }

    *nums = (int *)malloc((*numsSize) * sizeof(int));
    for (int i = 0; i < *numsSize; i++)
    {
        scanf("%d", &((*nums)[i]));
    }
}
/*****************************************************/

int main()
{
    int *mapping, *nums, numsSize;
    readInput(&mapping, &nums, &numsSize);
    sortJumbled(mapping, nums, numsSize);
    free(mapping);
    free(nums);
    return 0;
}