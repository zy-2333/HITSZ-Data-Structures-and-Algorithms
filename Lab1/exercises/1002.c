#include <stdlib.h>
#include <stdio.h>
#define MaxSize 40 // 数组容量

#define PUSH 0
#define POP 1
#define GET_TOP 2
#define STACK_EMPTY 3
#define EXIT -1

typedef int DataType;
typedef struct
{
    DataType data[MaxSize];
    int top; // 栈顶指针
} Stack;     // 结构体类型名

/**
 * 初始化一个栈
 * @param S
 */
void InitStack(Stack *s)
{
    s->top = -1;
}

/**
 * 向栈插入一个元素
 * @param S 操作栈
 * @param e 操作数
 * @return 成功返回1，否则返回0
 */
int Push(Stack *s, DataType e)
{
    int flag = s->top;

    s->data[++(s->top)] = e; // 栈顶指针加1,再赋值为e，添加成功

    if (s->top <= MaxSize)
    {
        if (flag == s->top - 1) // 原栈顶指针加1后，等于现栈顶指针，说明成功添加
        {
            return 1;
        }
    }
    else
        return 0;
}

/**
 * 从栈中弹出一个元素
 * @param S 操作栈
 * @param e 接受栈弹出的值
 * @return 成功返回1，否则返回0
 */
int Pop(Stack *S, DataType *e)
{
    int flag = S->top;
    if (S->top >= 0)
    {
        *e = S->data[S->top--]; // 栈顶元素赋值给e，然后栈顶指针减1弹出栈顶元素
        return 1;               // 成功弹出
    }
    else
    {
        return 0;
    }
}

/**
 * 获取栈顶元素，不删除该元素
 * @param S 操作栈
 * @param e 接受栈顶元素
 * @return 成功返回1，否则返回0
 */
int GetTop(Stack S, DataType *e)
{
    if (S.top >= 0)
    {
        *e = S.data[S.top]; // 栈顶元素赋值给e，栈顶指针不动则不删除元素
        return 1;
    }
    else
    {
        return 0;
    }
}

/**
 * 判断栈是否空，为空返回1，否则返回0
 * @param S
 * @return
 */
int StackEmpty(Stack S)
{
    return S.top == -1; // 栈顶指针为-1，则栈为空
}

/**
 * 获取栈的一个数组拷贝
 * @param S 操作栈
 * @param seq 栈中元素的一个拷贝
 */
void StackToArray(Stack S, DataType *seq)
{
    int i = 0;
    for (i = 0; i <= S.top; i++)
    {
        seq[i] = S.data[S.top - i]; // 自栈顶至栈底
    }
}

/**
 * 返回栈已使用长度
 * @param S 操作栈
 * @return 返回栈的长度
 */
int StackLength(Stack S)
{
    return S.top + 1; // 栈顶指针加1，表示已使用长度（从0开始）
}

void outputStack(Stack *S)
{
    int seq[MaxSize], i = 0;
    StackToArray(*S, seq); // 获取栈的一个数组拷贝
    printf("Stack: ");
    for (i = 0; i < StackLength(*S); i++) // 输出栈的全部元素
    {
        printf("%d", seq[i]);
        if (i < StackLength(*S) - 1)
        {
            printf(" ");
        }
    }
    printf("\n");
}

// 主函数
int main(int argc, char **argv)
{
    Stack *S = (Stack *)malloc(sizeof(Stack)); // 申请内存
    InitStack(S);                              // 初始化
    int mode, num, e, status;
    while (scanf("%d", &mode)) // 循环读取操作，接受指令
    {
        if (mode == EXIT) // 退出程序
        {
            break;
        }
        switch (mode)
        {
        case PUSH: // 插入元素
            num = 0;
            scanf("%d", &num);
            while (num > 0) // 循环插入元素
            {
                num--;
                scanf("%d", &e);
                status = Push(S, e);
            }
            outputStack(S);
            break;
        case POP: // 弹出元素
            num = 0;
            scanf("%d", &num);
            while (num > 0) // 循环弹出
            {
                num--;
                status = Pop(S, &e);
                if (status)
                {
                    printf("Pop: %d\n", e);
                    outputStack(S);
                }
                else
                {
                    printf("Pop failed\n");
                }
            }
            break;
        case GET_TOP: // 获取栈顶元素
            status = GetTop(*S, &e);
            if (status)
            {
                printf("GetTop: %d\n", e);
                outputStack(S);
            }
            else
            {
                printf("GetTop failed\n");
            }
            break;
        case STACK_EMPTY: // 判断栈是否为空
            status = StackEmpty(*S);
            if (status)
            {
                printf("The Stack is Empty\n");
            }
            else
            {
                printf("The Stack is not Empty\n");
                outputStack(S);
            }
            break;
        default:
            break;
        }
    }
    free(S);
    return 0;
}