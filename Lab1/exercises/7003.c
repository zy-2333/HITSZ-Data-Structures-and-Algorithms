#include <stdio.h>
#include <string.h>

int func(char *A, char *B) // 判断B是否是A的子串
{
    int lenA = strlen(A);
    int lenB = strlen(B);
    if (lenB == 0) // B为空串则视为A的子串
        return 1;
    for (int i = 0; i <= lenA - lenB; i++) // 从A的每个位置开始判断
    {
        int j;
        for (j = 0; j < lenB; j++)
        {
            if (A[i + j] != B[j])
                break;
        }
        if (j == lenB)
            return 1;
    }
    return 0;
}

int main()
{
    char A[81], B[81];

    // 读取输入
    fgets(A, 81, stdin);
    fgets(B, 81, stdin);
    int i;
    for (i = 0; A[i] != '\0'; i++) // 去除换行符
    {
        if (A[i] == '\n')
        {
            A[i] = '\0';
        }
    }
    for (int i = 0; B[i] != '\0'; i++) // 去除换行符
    {
        if (B[i] == '\n')
            B[i] = '\0';
    }

    // 检查输入合法性
    if (strlen(B) > strlen(A))
    {
        printf("No\n");
        return 0;
    }

    // 判断子串
    printf("%s\n", func(A, B) ? "Yes" : "No");
    return 0;
}