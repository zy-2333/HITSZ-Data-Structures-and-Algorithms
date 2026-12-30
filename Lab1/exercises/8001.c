#include <stdio.h>
#include <string.h>

#define MAX 10000

typedef struct
{
    char data[MAX];
    int top;
} Stack;

void InitStack(Stack *s)
{
    s->top = -1;
}

int Push(Stack *s, char c) // 入栈
{
    if (s->top >= MAX - 1)
        return 0; // 栈满
    s->data[++s->top] = c;
    return 1;
}

int Pop(Stack *s, char *c) // 出栈
{
    if (s->top < 0)
        return 0; // 栈空
    *c = s->data[s->top--];
    return 1;
}

void func(char *s, int start, int end)
{
    Stack stack;
    InitStack(&stack);
    // 将字符依次压入栈
    for (int i = start; i <= end; i++)
    {
        Push(&stack, s[i]);
    }
    // 将字符依次弹出，实现反转
    for (int i = start; i <= end; i++)
    {
        Pop(&stack, &s[i]);
    }
}

int main()
{
    char s[MAX];
    int k;

    // 读取输入并处理换行符
    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")] = '\0'; // 去除末尾的换行符
    scanf("%d", &k);

    int len = strlen(s);
    for (int i = 0; i < len; i += 2 * k)
    {
        int end = i + k - 1;
        if (end >= len)
            end = len - 1; // 处理剩余字符不足k的情况
        func(s, i, end);   // 反转当前区间的前k个字符
    }

    printf("%s\n", s);
    return 0;
}