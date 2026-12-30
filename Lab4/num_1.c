#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BLOOM_SIZE 10000 // 布隆过滤器位数组大小（位数）
#define NUM_HASHES 3     // 使用的哈希函数数量

typedef struct
{
    unsigned char *bit_array; // 位数组，以字节为单位存储
    int size;                 // 位数组的大小（位数）
} BloomFilter;

// 初始化布隆过滤器
BloomFilter *bloom_init(int size)
{
    BloomFilter *filter = (BloomFilter *)malloc(sizeof(BloomFilter));
    filter->size = size;
    filter->bit_array = (unsigned char *)calloc((size + 7) / 8, sizeof(unsigned char));
    return filter;
}

// 释放布隆过滤器
void bloom_free(BloomFilter *filter)
{
    free(filter->bit_array);
    free(filter);
}

// 设置位数组中的某一位为1
void set_bit(BloomFilter *filter, unsigned int index)
{
    index %= filter->size;
    unsigned int byte_idx = index / 8;
    unsigned int bit_pos = index % 8;
    filter->bit_array[byte_idx] |= (1 << bit_pos);
}

// 检查位数组中的某一位是否为1
int get_bit(BloomFilter *filter, unsigned int index)
{
    index %= filter->size;
    unsigned int byte_idx = index / 8;
    unsigned int bit_pos = index % 8;
    return (filter->bit_array[byte_idx] & (1 << bit_pos)) != 0;
}

// 哈希函数1：djb2
unsigned int hash1(const char *str)
{
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
    {
        hash = ((hash << 5) + hash) + c;
    }
    return (unsigned int)hash;
}

// 哈希函数2：sdbm
unsigned int hash2(const char *str)
{
    unsigned long hash = 0;
    int c;
    while ((c = *str++))
    {
        hash = c + (hash << 6) + (hash << 16) - hash;
    }
    return (unsigned int)hash;
}

// 哈希函数3：lose-lose
unsigned int hash3(const char *str)
{
    unsigned long hash = 0;
    int c;
    while ((c = *str++))
    {
        hash += c;
    }
    return (unsigned int)hash;
}

// 添加元素到布隆过滤器
void bloom_add(BloomFilter *filter, const char *item)
{
    set_bit(filter, hash1(item));
    set_bit(filter, hash2(item));
    set_bit(filter, hash3(item));
}

// 检查元素是否可能在布隆过滤器中
int bloom_check(BloomFilter *filter, const char *item)
{
    if (!get_bit(filter, hash1(item)))
        return 0;
    if (!get_bit(filter, hash2(item)))
        return 0;
    if (!get_bit(filter, hash3(item)))
        return 0;
    return 1;
}

int main()
{
    BloomFilter *filter = bloom_init(BLOOM_SIZE);
    int m, n;
    char str_add[100];

    scanf("%d", &m);
    for (int i = 0; i < m; i++)
    {
        scanf("%s", str_add);
        bloom_add(filter, str_add);
    }

    scanf("%d", &n);
    char str_check[100];
    for (int i = 0; i < n; i++)
    {
        scanf("%s", str_check);
        int res = bloom_check(filter, str_check);
        if (i < n - 1)
            printf("%d\n", res);
        else
            printf("%d", res);
    }

    bloom_free(filter);
    return 0;
}
