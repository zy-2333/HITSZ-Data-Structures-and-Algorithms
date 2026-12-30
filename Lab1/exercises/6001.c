#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

// 栈结构
typedef struct
{
    char str[MAX];
    int top;
} Stack;

// 入栈
void push(Stack *s, char c)
{
    if (s->top >= MAX - 1)
    {
        printf("Stack overflow\n");
        exit(1);
    }
    s->str[++s->top] = c;
}

// 出栈
char pop(Stack *s)
{
    if (s->top == -1)
    {
        printf("Stack underflow\n");
        exit(1);
    }
    return s->str[s->top--];
}

// 主函数
int main()
{
    Stack s = {.top = -1}; // 初始化栈
    char str1[MAX];
    int flag = 1;

    scanf("%s", str1);                     // 输入字符串
    for (int i = 0; i < strlen(str1); i++) // 遍历字符串
    {
        char c = str1[i];
        if (c == '(' || c == '[' || c == '{') // 如果遇到左括号，则入栈
        {
            push(&s, c);
        }
        else if (c == ')' || c == ']' || c == '}') // 如果遇到右括号，则出栈
        {
            if (s.top == -1)
            {
                flag = 0;
                break;
            }
            char top = pop(&s);
            if ((c == ')' && top != '(') ||
                (c == ']' && top != '[') ||
                (c == '}' && top != '{')) // 如果栈顶元素与当前右括号不匹配，则括号不匹配
            {
                flag = 0;
                break;
            }
        }
    }

    if (flag && s.top == -1) // 如果栈为空且括号匹配，则括号匹配
    {
        printf("True");
    }
    else
    {
        printf("False");
    }
    return 0;
}