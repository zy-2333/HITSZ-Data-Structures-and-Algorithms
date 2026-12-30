#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

typedef struct TreeNode // 定义树节点结构体
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
} TreeNode;

TreeNode *newNode(int val) // 创建新节点
{
    TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
    node->val = val;
    node->left = node->right = NULL; // 初始化左右子节点为NULL
    return node;
}

TreeNode *buildTree(char **input, int n) // 构建二叉树
{
    if (n == 0 || strcmp(input[0], "null") == 0)
    {
        return NULL;
    }
    TreeNode **queue = (TreeNode **)malloc(n * sizeof(TreeNode *)); // 创建队列
    TreeNode *root = newNode(atoi(input[0]));                       // 创建根节点
    queue[0] = root;                                                // 将根节点加入队列
    int front = 0, rear = 1;                                        // 初始化队列

    for (int i = 1; i < n; i += 2) // 遍历输入数组，创建节点并加入队列
    {
        TreeNode *current = queue[front++]; // 从队列取出一个节点

        if (strcmp(input[i], "null") != 0) // 判断左子节点是否存在
        {
            current->left = newNode(atoi(input[i])); // 创建左子节点并加入队列
            queue[rear++] = current->left;           // 将左子节点加入队列
        }

        if (i + 1 < n && strcmp(input[i + 1], "null") != 0) // 判断右子节点是否存在
        {
            current->right = newNode(atoi(input[i + 1])); // 创建右子节点并加入队列
            queue[rear++] = current->right;               // 将右子节点加入队列
        }
    }

    free(queue); // 释放队列内存
    return root;
}

int func(TreeNode *node, int *max_sum)
{
    if (!node) // 如果当前节点为空，返回0
    {
        return 0;
    }

    int left = (func(node->left, max_sum) > 0) ? func(node->left, max_sum) : 0;    // 递归计算左子树和右子树的最大路径和
    int right = (func(node->right, max_sum) > 0) ? func(node->right, max_sum) : 0; // 递归计算左子树和右子树的最大路径和

    int current_path_sum = node->val + left + right;                        // 计算当前节点的路径和
    *max_sum = (*max_sum > current_path_sum) ? *max_sum : current_path_sum; // 更新最大路径和

    return node->val + ((left > right) ? left : right); // 返回当前节点的路径和
}

int maxPathSum(TreeNode *root) // 求最大路径和
{
    int max_sum = INT_MIN;
    func(root, &max_sum);
    return max_sum;
}

void freeTree(TreeNode *root) // 释放二叉树内存
{
    if (root == NULL)
        return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main()
{
    char input[1000];
    fgets(input, sizeof(input), stdin); // 读取输入
    char *token = strtok(input, " \n");
    char *inputs[100];
    int n = 0;
    while (token != NULL)
    {
        inputs[n++] = token;
        token = strtok(NULL, " \n"); // 分割字符串（strtok函数）
    }
    TreeNode *root = buildTree(inputs, n); // 构建二叉树

    int result = maxPathSum(root); // 求最大路径和
    printf("%d\n", result);        // 输出结果

    freeTree(root); // 释放二叉树内存

    return 0;
}
