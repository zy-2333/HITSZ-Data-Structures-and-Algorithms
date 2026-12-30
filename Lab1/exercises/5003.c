#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

int main(void)
{
    int i, j, n, val; /* n: 输入的整数个数，val: 待插入的整数 */

    scanf("%d", &n); /* 输入整数个数 */
    int num[n];
    num[n] = INT_MAX;
    for (i = 0; i < n; i++) /* 输入整数列 */
    {
        scanf("%d ", &num[i]);
    }
    scanf("%d", &val); /* 输入待插入的整数 */

    i = 0;
    while (i < n) /* 循环插入 */
    {

        if (num[i] <= val && num[i + 1] >= val) /* 找到插入位置 */
        {

            for (j = n; j > i + 1; j--) /* 循环右移 */
            {
                num[j] = num[j - 1];
            }
            num[i + 1] = val; /* 插入 */
            break;
        }
        i++;
    }
    for (i = 0; i <= n; i++) /* 输出 */
    {
        if (i < n)
        {
            printf("%d ", num[i]);
        }
        else
        {
            printf("%d", num[i]);
        }
    }
}
