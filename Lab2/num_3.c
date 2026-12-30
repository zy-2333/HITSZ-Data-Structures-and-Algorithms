#include <stdio.h>
#include <stdlib.h>

struct TreeNode
{
    int val;
    struct TreeNode *left;
    struct TreeNode *right;
};

int countNodes(struct TreeNode *root)
{
    if (!root)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

void inorder(struct TreeNode *root, int *vals, int *index)
{
    if (!root)
        return;
    inorder(root->left, vals, index);
    vals[(*index)++] = root->val;
    inorder(root->right, vals, index);
}

void getNumber(struct TreeNode *root, int **ops, int opsSize)
{
    int nodeCount = countNodes(root);
    if (nodeCount == 0)
    {
        printf("0\n");
        return;
    }

    int *vals = (int *)malloc(nodeCount * sizeof(int));
    int index = 0;
    inorder(root, vals, &index);

    int *used = (int *)calloc(nodeCount, sizeof(int));
    int res = 0;

    // 逆序处理操作
    for (int i = opsSize - 1; i >= 0; i--)
    {
        int type = ops[i][0];
        int x = ops[i][1];
        int y = ops[i][2];

        // 二分查找左边界（第一个≥x的索引）
        int left = 0, right = nodeCount - 1;
        int lower = nodeCount;
        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            if (vals[mid] >= x)
            {
                lower = mid;
                right = mid - 1;
            }
            else
            {
                left = mid + 1;
            }
        }

        // 二分查找右边界（最后一个≤y的索引）
        left = 0;
        right = nodeCount - 1;
        int upper = -1;
        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            if (vals[mid] <= y)
            {
                upper = mid;
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }

        if (lower > upper)
            continue;

        // 统计未被处理的节点
        for (int j = lower; j <= upper; j++)
        {
            if (!used[j])
            {
                if (type == 1)
                    res++;
                used[j] = 1;
            }
        }
    }

    printf("%d\n", res);
    free(vals);
    free(used);
}

// 以下为数据读取函数，无需修改
struct TreeNode *newTreeNode(int val)
{
    struct TreeNode *node = (struct TreeNode *)malloc(sizeof(struct TreeNode));
    node->val = val;
    node->left = node->right = NULL;
    return node;
}

struct TreeNode *constructTree(int size)
{
    if (size == 0)
        return NULL;

    struct TreeNode **nodes = (struct TreeNode **)malloc(size * sizeof(struct TreeNode *));
    for (int i = 0; i < size; i++)
    {
        int val;
        scanf("%d", &val);
        nodes[i] = (val == -1) ? NULL : newTreeNode(val);
    }

    for (int i = 0, j = 1; j < size; i++)
    {
        if (nodes[i] != NULL)
        {
            nodes[i]->left = (j < size) ? nodes[j++] : NULL;
            nodes[i]->right = (j < size) ? nodes[j++] : NULL;
        }
    }

    struct TreeNode *root = nodes[0];
    free(nodes);
    return root;
}

void readOps(int ***ops, int *opsSize)
{
    scanf("%d", opsSize);
    *ops = (int **)malloc(*opsSize * sizeof(int *));
    while (getchar() != '[')
        ;
    for (int i = 0; i < *opsSize; i++)
    {
        (*ops)[i] = (int *)malloc(3 * sizeof(int));
        while (getchar() != '[')
            ;
        for (int j = 0; j < 3; j++)
        {
            scanf("%d", &((*ops)[i][j]));
        }
        while (getchar() != ']')
            ;
    }
}

int main()
{
    int nodeSize;
    scanf("%d", &nodeSize);
    struct TreeNode *root = constructTree(nodeSize);
    int **ops, opsSize;
    readOps(&ops, &opsSize);
    getNumber(root, ops, opsSize);
    return 0;
}