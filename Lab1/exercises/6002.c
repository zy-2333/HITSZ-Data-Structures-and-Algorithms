#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
typedef int DataType;

typedef struct Stack // 栈结构
{
    int str[MAX];
    int top;
} Stack;

void InitStack(Stack *s) // 初始化栈
{
    s->top = -1;
}

int Push(Stack *s, DataType e) // 入栈
{
    if (s->top >= MAX - 1)
    {
        return 0; // 栈满
    }
    s->str[++(s->top)] = e;
    return 1;
}

int Pop(Stack *s, int *e) // 出栈
{
    if (s->top >= 0)
    {
        *e = s->str[s->top--];
        return 1;
    }
    return 0;
}

int main()
{
    int n;
    scanf("%d", &n); // 输入表达式个数

    char tokens[n][20];         // 输入表达式
    for (int i = 0; i < n; i++) // 输入表达式
    {
        scanf("%s", tokens[i]);
    }

    Stack s;       // 创建栈
    InitStack(&s); // 初始化栈

    for (int i = 0; i < n; i++) // 遍历表达式
    {
        char *token = tokens[i]; // 获取当前表达式
        if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
            strcmp(token, "*") == 0 || strcmp(token, "/") == 0) // 判断是否为运算符
        {

            int a, b;
            if (!Pop(&s, &b) || !Pop(&s, &a))
            {
                printf("Error\n");
                return 1;
            }

            int result; // 计算结果
            switch (token[0])
            {
            case '+':
                result = a + b;
                break;
            case '-':
                result = a - b;
                break;
            case '*':
                result = a * b;
                break;
            case '/':
                if (b == 0)
                {
                    printf("Error\n");
                    return 1;
                }
                result = a / b;
                break;
            }
            Push(&s, result); // 结果入栈
        }
        else
        {
            int num = atoi(token); // 将字符串转换为整数
            if (!Push(&s, num))
            {
                printf("Error\n");
                return 1;
            }
        }
    }

    int result;
    if (Pop(&s, &result) && s.top == -1) // 判断栈是否为空且只有一个元素
    {
        printf("%d\n", result); // 输出结果
    }
    else
    {
        printf("Error\n");
    }
    return 0;
}