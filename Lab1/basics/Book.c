#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义图书信息结构体
typedef struct
{
    char bookId[20]; // 书号
    char title[100]; // 书名
    char author[50]; // 作者
    int stock;       // 库存数量
} Book;

// 定义链表节点结构体
typedef struct Node
{
    Book book;
    struct Node *next;
} Node;

// 创建新节点
Node *CreateNode(Book book)
{
    Node *newNode = (Node *)malloc(sizeof(Node)); // 分配内存
    newNode->book = book;                         // 赋值
    newNode->next = NULL;                         // 初始化指针域
    return newNode;
}

// 在链表尾部插入图书信息
void InsertBook(Node **head, Book book)
{
    Node *newNode = CreateNode(book); // 创建一个新结点储存信息

    if (*head == NULL) // 判断是否是空链表
    {
        *head = newNode;
        return;
    }
    Node *current = *head;
    while (current->next != NULL) // 找到链表尾部
    {
        current = current->next;
    }
    current->next = newNode;
}

// 根据书号删除图书信息
int DeleteBook(Node **head, char bookId[])
{
    if (*head == NULL) // 判断是否是空链表
    {
        return 0;
    }

    Node *prev = NULL;     // 用于记录当前结点的前一个结点
    Node *current = *head; // 用于记录当前结点
    while (current != NULL)
    {
        if (strcmp(current->book.bookId, bookId) == 0) // 判断书号是否相同
        {
            if (prev == NULL)
            {
                *head = current->next; // 如果当前结点是链表头结点，则更新头结点
            }
            else
            {
                prev->next = current->next; // 更新前一个结点的next指针，指向现结点的下一个节点（将现结点从链表中删除）
            }
            free(current); // 释放内存
            printf("图书%s删除成功！\n", bookId);
            return 1;
        }

        prev = current; // 更新前一个结点与现结点，继续寻找
        current = current->next;
    }
    return 0;
}

// 根据书号修改图书库存数量
int UpdateStock(Node *head, char bookId[], int newStock)
{
    Node *current = head; // 用于记录当前结点
    while (current != NULL)
    {
        if (strcmp(current->book.bookId, bookId) == 0) // 判断书号是否相同
        {
            current->book.stock = newStock; // 修改库存数量
            printf("图书%s的库存数量已修改为%d！\n", bookId, newStock);
            return 1;
        }
        current = current->next; // 更新当前结点，继续寻找
    }
    return 0;
}

// 根据书号查找图书信息
Node *FindBook(Node *head, char bookId[])
{
    Node *current = head; // 用于记录当前结点
    while (current != NULL)
    {
        if (strcmp(current->book.bookId, bookId) == 0) // 判断书号是否相同
        {
            printf("查找的图书信息：\n书号：%s,书名：%s,作者：%s,库存：%d\n",
                   current->book.bookId,
                   current->book.title,
                   current->book.author,
                   current->book.stock); // 打印查找到的图书信息
            return current;
        }
        current = current->next; // 更新当前结点，继续寻找
    }
    printf("未找到书号%s的图书\n", bookId);
    return NULL;
}

// 遍历并输出所有图书信息
void TraverseList(Node *head)
{
    Node *current = head; // 用于记录当前结点
    printf("图书列表：\n");
    while (current != NULL)
    {
        printf("书号：%s,书名：%s,作者：%s,库存：%d\n",
               current->book.bookId,
               current->book.title,
               current->book.author,
               current->book.stock); // 打印当前结点的图书信息
        current = current->next;     // 更新当前结点，继续遍历
    }
}

// 主函数
int main()
{
    Node *head = NULL; // 链表头节点
    char bookId_find[20], bookId_update[20], bookId_delete[20];
    int num;

    scanf("%s", bookId_find);
    scanf("%s", bookId_update);
    scanf("%d", &num);
    scanf("%s", bookId_delete);

    // 添加图书信息
    Book book1 = {"001", "C程序设计", "谭浩强", 10};
    Book book2 = {"002", "数据结构", "严蔚敏", 5};
    Book book3 = {"003", "算法导论", "Thomas H. Cormen", 3};
    // 初始化链表
    InsertBook(&head, book1);
    InsertBook(&head, book2);
    InsertBook(&head, book3);

    // 查找图书信息
    FindBook(head, bookId_find);

    // 修改库存数量
    UpdateStock(head, bookId_update, num);

    // 删除图书信息
    DeleteBook(&head, bookId_delete);

    // 遍历链表并输出所有图书信息
    TraverseList(head);

    Node *current = head; // 释放内存
    while (current != NULL)
    {
        Node *temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}