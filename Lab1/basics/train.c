#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_SIZE 100

// 定义栈结构体
typedef struct
{
    int data[MAX_SIZE];
    int top;
} Stack;

// 初始化栈
void initStack(Stack *s)
{
    s->top = -1; // 初始化栈顶为-1
}

// 判断栈是否为空
int isStackEmpty(Stack *s)
{
    return s->top == -1; // 如果栈顶为-1，则栈为空
}

// 判断栈是否已满
int isStackFull(Stack *s)
{
    return s->top == MAX_SIZE - 1; // 如果栈顶为MAX_SIZE-1，则栈已满
}

// 入栈操作
int push(Stack *s, int value)
{
    if (isStackFull(s)) // 如果栈已满，则无法入栈
    {
        printf("Stack is full!\n");
        return -1; // 返回-1表示失败
    }
    s->data[++(s->top)] = value; // 入栈
    return 1;                    // 返回1表示成功
}

// 出栈操作
int pop(Stack *s)
{
    if (isStackEmpty(s)) // 如果栈为空，则无法出栈
    {
        printf("Stack is empty!\n");
        return -1; // 返回-1表示失败
    }

    return s->data[(s->top)--]; // 出栈
}

// 获取栈顶元素
int peek(Stack *s)
{
    if (isStackEmpty(s)) // 如果栈为空，则无法获取栈顶元素
    {
        printf("Stack is empty!\n");
        return -1; // 返回-1表示失败
    }
    return s->data[s->top];
    return 1; // 返回1表示成功
}

// 定义队列结构体
typedef struct
{
    int data[MAX_SIZE]; // 存储数据的数组
    int front;
    int rear;
} Queue;

// 初始化队列
void initQueue(Queue *q)
{
    q->front = -1; // 初始化队首和队尾为-1
    q->rear = -1;
}

// 判断队列是否为空
int isQueueEmpty(Queue *q)
{
    return (q->front == -1 && q->rear == -1); // 如果队首和队尾都为-1，则队列为空
}

// 判断队列是否已满
int isQueueFull(Queue *q)
{
    return (q->rear == MAX_SIZE - 1); // 如果队尾为MAX_SIZE-1，则队列已满
}

// 入队操作
int enqueue(Queue *q, int value)
{
    if (isQueueFull(q)) // 如果队列已满，则无法入队
    {
        printf("Queue is full!\n");
        return -1;
    }
    q->data[++(q->rear)] = value; // 入队
    return 1;                     // 返回1表示成功
}

// 出队操作
int dequeue(Queue *q)
{
    if (isQueueEmpty(q)) // 如果队列为空，则无法出队
    {
        printf("Queue is empty!\n");
        return -1; // 返回-1表示失败
    }
    return q->data[(++q->front)]; // 出队
    return 1;                     // 返回1表示成功
}

// 获取队首元素
int front(Queue *q)
{
    if (isQueueEmpty(q)) // 如果队列为空，则无法获取队首元素
    {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->data[q->front + 1]; // 获取队首元素
    return 1;                     // 返回1表示成功
}

// 输入数据
void input_data(Stack *s1, Stack *s2)
{
    char line1[MAX_SIZE], line2[MAX_SIZE]; // 输入字符串
    fgets(line1, MAX_SIZE, stdin);         // 读取第一行字符串
    fgets(line2, MAX_SIZE, stdin);         // 读取第二行字符串

    // 调用strtok函数的好处是不限制数字之间的空格数量，输入容错率更高
    char *token = strtok(line1, " \n"); // 按照空格和换行符分割字符串（strtok函数功能）
    int temp[MAX_SIZE];                 // 存储分割后的字符串
    int count = 0;                      // 计数数字个数

    while (token != NULL) // 循环存储数字
    {
        temp[count++] = atoi(token); // atoi函数将字符串转整型
        token = strtok(NULL, " \n"); // 这里的NULL是strtok函数再次调用时的默认规则，再次调用的返回值是下一个分割出的字符串
    }
    for (int i = 0; i <= count - 1; i++) // 将提取的数字依次入栈
    {
        push(s1, temp[i]);
    }

    // 同上
    count = 0;
    token = strtok(line2, " \n");
    while (token != NULL)
    {
        temp[count++] = atoi(token);
        token = strtok(NULL, " \n");
    }
    for (int i = 0; i <= count - 1; i++)
    {
        push(s2, temp[i]);
    }
}

// 排序数据
void sort_data(Stack *s1, Stack *s2, Queue *q)
{
    while (!isStackEmpty(s1) || !isStackEmpty(s2)) // 只要两个栈都不为空，就继续循环
    {
        int val1 = isStackEmpty(s1) ? INT_MAX : peek(s1); // 获取栈顶元素，如果栈为空则返回整型最大值
        int val2 = isStackEmpty(s2) ? INT_MAX : peek(s2);

        // 比较并选择更小者入队
        if (val1 <= val2)
        {
            enqueue(q, pop(s1));
        }
        else
        {
            enqueue(q, pop(s2));
        }
    }
}

void output_data(Queue *q)
{
    // 直接遍历队列存储数组，避免频繁出队操作
    for (int i = q->front + 1; i <= q->rear; i++)
    {
        printf("%d ", q->data[i]);
    }
    printf("\n");
}
int main()
{
    Stack s1, s2; // 定义两个栈和队列
    Queue q;
    initStack(&s1); // 初始化栈和队列
    initStack(&s2);
    initQueue(&q);

    input_data(&s1, &s2);    // 输入数据
    sort_data(&s1, &s2, &q); // 排序数据
    output_data(&q);         // 输出排序后的数据

    return 0;
}