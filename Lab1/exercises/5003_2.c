#include <stdio.h>
#include <stdlib.h>

// 定义链表节点结构体
typedef struct Num
{
    int data;
    struct Num *next;
} Num;

// 创建新节点
Num *CreateNum(int data)
{
    Num *newNum = (Num *)malloc(sizeof(Num)); // 分配内存
    newNum->data = data;                      // 赋值
    newNum->next = NULL;                      // 初始化指针域
    return newNum;
}

// 在链表尾部插入新节点
void InsertAtTail(Num **head, int data)
{
    Num *newNum = CreateNum(data); // 创建一个新结点储存信息

    if (*head == NULL) // 判断是否是空链表
    {
        *head = newNum;
        return;
    }
    Num *current = *head;
    while (current->next != NULL) // 找到链表尾部
    {
        current = current->next; // 遍历链表
    }
    current->next = newNum; // 将新节点插入链表尾部
}

// 在链表头部插入新节点
void InsertAtHead(Num **head, int data)
{
    Num *newNum = CreateNum(data);
    newNum->next = *head; // 新节点指向原头节点
    *head = newNum;       // 更新头指针指向新节点
}

// 在指定位置插入新节点
int InsertAtPosition(Num *position, int data)
{
    Num *newNum = CreateNum(data); // 创建一个新结点储存信息

    if (position == NULL) // 判断是否是空链表
    {
        return -1;
    }
    newNum->next = position->next; // 新节点指向原位置的下一个结点
    position->next = newNum;       // 原位置指向新节点
    return 1;
}

// 遍历并输出所有数字
void TraverseList(Num *head)
{
    Num *current = head;
    while (current->next != NULL)
    {
        printf("%d ", current->data);
        current = current->next; // 更新当前结点，继续遍历
    }
    printf("%d", current->data);
}

// 主函数
int main()
{
    Num *head = NULL; // 链表头节点
    int n, data, val;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) // 输入链表
    {
        scanf("%d", &data);
        InsertAtTail(&head, data);
    }

    scanf("%d", &val);

    Num *current1 = head;
    while (current1->next != NULL) // 找到插入位置
    {
        if (current1->data <= val && current1->next->data >= val)
        {
            InsertAtPosition(current1, val);
            break;
        }
        current1 = current1->next; // 遍历
    }

    if (head->next->data >= val) // val比所有数组元素小的情况
    {
        InsertAtHead(&head, val);
    }

    Num *current = head;
    while (current->next != NULL)
    {
        current = current->next;
    }
    if (current->data <= val) // val比所有数组元素大的情况
    {
        InsertAtPosition(current, val);
    }

    TraverseList(head); // 输出链表

    Num *current2 = head; // 释放内存
    while (current2 != NULL)
    {
        Num *temp = current2;
        current2 = current2->next;
        free(temp);
    }

    return 0;
}