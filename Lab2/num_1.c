#include <stdio.h>
#include <stdlib.h>

#define MAX 10000 // 队列最大长度

typedef struct TreeNode // 二叉树节点
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

struct TreeNode *buildTree(int *preorder, int preorderSize, int *inorder, int inorderSize) // 构建二叉树
{
    if (preorderSize == 0 || inorderSize == 0) // 边界条件
        return NULL;

    struct TreeNode *root = (struct TreeNode *)malloc(sizeof(struct TreeNode)); // 申请内存
    root->val = preorder[0];                                                    // 根节点的值
    root->left = root->right = NULL;                                            // 初始化左右子树

    int mid = 0;                                           // 中序遍历的根节点位置
    while (mid < inorderSize && inorder[mid] != root->val) // 找到中序遍历的根节点位置
    {
        mid++;
    }

    root->left = buildTree(preorder + 1, mid, inorder, mid);                                                       // 构建左子树
    root->right = buildTree(preorder + 1 + mid, preorderSize - mid - 1, inorder + mid + 1, inorderSize - mid - 1); // 构建右子树
    return root;
}

void printTree(struct TreeNode *root) // 输出二叉树
{
    if (root == NULL) // 边界条件
    {
        printf("null");
        return;
    }

    struct TreeNode **queue = (struct TreeNode **)malloc(MAX * sizeof(struct TreeNode *)); // 队列
    int front = 0, rear = 0;                                                               // 队列头尾指针
    queue[rear++] = root;                                                                  // 根节点入队
    int isFirst = 1;                                                                       // 是否是第一个节点，为了满足OJ平台的输出要求建立的flag

    while (front < rear) // 遍历队列
    {
        int levelSize = rear - front;
        for (int i = 0; i < levelSize; i++)
        {
            struct TreeNode *node = queue[front++]; // 节点出队
            if (node)
            {
                if (!isFirst)
                    printf(" ");
                printf("%d", node->val);
                isFirst = 0;
                queue[rear++] = node->left;  // 左右子树入队
                queue[rear++] = node->right; // 左右子树入队
            }
            else
            {
                if (!isFirst)
                    printf(" ");
                printf("null");
                isFirst = 0;
            }
        }
    }
    printf(" ");
    free(queue);
}

int main()
{
    int preorderSize;                                          // 输入前序遍历序列的长度
    scanf("%d", &preorderSize);                                // 输入前序遍历序列
    int *preorder = (int *)malloc(preorderSize * sizeof(int)); // 申请内存
    for (int i = 0; i < preorderSize; i++)
    {
        scanf("%d", &preorder[i]);
    }

    int *inorder = (int *)malloc(preorderSize * sizeof(int)); // 申请内存
    for (int i = 0; i < preorderSize; i++)
    {
        scanf("%d", &inorder[i]);
    }

    struct TreeNode *root = buildTree(preorder, preorderSize, inorder, preorderSize); // 构建二叉树
    printTree(root);                                                                  // 输出二叉树

    free(preorder); // 释放内存
    free(inorder);
    return 0;
}