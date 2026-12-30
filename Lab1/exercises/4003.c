#include <stdio.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct
{
    char data[MAX_SIZE]; // 存储栈元素的数组
    int top;
} Stack;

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

void push(Stack *s, char e)
{
    if (isStackFull(s)) // 如果栈已满，则无法入栈
    {
        printf("Stack is full!\n");
    }
    s->data[++(s->top)] = e; // 入栈
}

void pop(Stack *s, char *e)
{
    if (isStackEmpty(s)) // 如果栈为空，则无法出栈
    {
        printf("Stack is empty!\n");
    }
    *e = s->data[(s->top)--]; // 出栈
}

int main(void)
{
    char a[MAX_SIZE];
    char b[MAX_SIZE];

    scanf("%s", &a);
    Stack s;

    initStack(&s);

    if (isStackEmpty(&s)) // 如果栈为空，则入栈
    {
        for (int i = 0; i < strlen(a); i++) // 遍历字符串
        {
            if (!isStackFull(&s))
                push(&s, a[i]);
        }
    }
    else
        printf("error!");

    char x;
    int i = 0;
    while (!isStackEmpty(&s)) // 遍历栈
    {
        pop(&s, &x);
        b[i++] = x;
    }

    if (strcmp(a, b) == 0) // 如果字符串和栈的元素相同，则输出true，否则输出false(回文)
    {
        printf("true");
    }
    else
    {
        printf("false");
    }
    return 0;
}