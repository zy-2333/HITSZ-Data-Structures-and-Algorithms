#include <stdio.h>
#include <stdlib.h>

typedef int ElemType; // 纸牌正反面状态值类型

// 顺序表结构体，存储纸牌状态
typedef struct
{
    ElemType *elem; // 空间基地址，空间存放纸牌正反面状态值,正/反分别用1/0表示
    int length;     // 存放纸牌数
    int listsize;   // 存放空间的容量
} SqList;

// 初始化顺序表
void InitList(SqList *L, int n)
{
    L->elem = (ElemType *)malloc((n + 1) * sizeof(ElemType)); // 分配空间
    L->length = n;                                            // 初始化长度
    L->listsize = n + 1;                                      // 初始化容量
    for (int i = 1; i <= n; i++)
    {
        L->elem[i] = 1; // 初始所有牌正面朝上
    }
}

// 释放顺序表
void DestroyList(SqList *L)
{
    free(L->elem);
}

// 执行翻牌模拟过程
void FlipCards(SqList *L)
{
    // 双层循环按照题目要求翻转纸牌
    for (int k = 2; k <= L->length; k++)
    {
        // 每次加k的数都是k的倍数
        for (int j = k; j <= L->length; j += k)
        {
            L->elem[j] = !L->elem[j]; // 翻转
        }
    }
}

// 输出
void PrintFaceUpCards(SqList *L)
{
    int count = 0; // 记录正面朝上的纸牌数
    for (int i = 1; i <= L->length; i++)
    {
        if (L->elem[i] == 1)
        {
            printf("%d ", i); // 输出纸牌编号
            count++;          // 记一次数
        }
    }
    printf("\n%d\n", count);
}

int main()
{
    int n;
    scanf("%d", &n); // 读取纸牌数量

    SqList L;
    InitList(&L, n); // 初始化顺序表

    FlipCards(&L); // 执行翻转

    PrintFaceUpCards(&L); // 输出结果

    DestroyList(&L); // 释放内存

    return 0;
}
