#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define max_dis 100000

typedef char vextype[20];

typedef struct
{
    int N, E;        // N is vertex count, E is edge count
    int **matrix;    // adjacency matrix
    vextype *vertex; // vertex names
} Graph;

Graph createGraph(int n);
int isConnected(Graph g);
void nodeDegree(Graph g, int *node_degree);
double clusteringCoefficient(Graph g);
int dijkstra(Graph g, int start, int end, int *path);
void printPath(int d, int *path, Graph g);
int Diameter(Graph g);
int Radius(Graph g);

Graph createGraph(int n)
{
    int i, j;
    Graph g;
    g.N = n;
    g.matrix = (int **)malloc(sizeof(int *) * n);
    for (i = 0; i < n; i++)
    {
        g.matrix[i] = (int *)malloc(sizeof(int) * n);
    }
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            g.matrix[i][j] = (i == j ? 0 : max_dis);
        }
    }
    g.vertex = (vextype *)malloc(sizeof(vextype) * n);
    return g;
}

void dfs(Graph g, int u, int *visited)
{
    visited[u] = 1;
    for (int v = 0; v < g.N; v++)
    {
        if (!visited[v] && g.matrix[u][v] < max_dis)
        {
            dfs(g, v, visited);
        }
    }
}

int isConnected(Graph g)
{
    int *visited = (int *)calloc(g.N, sizeof(int));
    dfs(g, 0, visited);
    for (int i = 0; i < g.N; i++)
    {
        if (!visited[i])
        {
            free(visited);
            return 0;
        }
    }
    free(visited);
    return 1;
}

void nodeDegree(Graph g, int *node_degree)
{
    for (int i = 0; i < g.N; i++)
    {
        int count = 0;
        for (int j = 0; j < g.N; j++)
        {
            if (i != j && g.matrix[i][j] < max_dis)
                count++;
        }
        node_degree[i] = count;
    }
}

double clusteringCoefficient(Graph g)
{
    double sum = 0.0;
    for (int i = 0; i < g.N; i++)
    {
        // collect neighbors
        int neighbors[g.N];
        int k = 0;
        for (int j = 0; j < g.N; j++)
        {
            if (i != j && g.matrix[i][j] < max_dis)
            {
                neighbors[k++] = j;
            }
        }
        if (k < 2)
            continue;
        int actual = 0;
        for (int a = 0; a < k; a++)
        {
            for (int b = a + 1; b < k; b++)
            {
                if (g.matrix[neighbors[a]][neighbors[b]] < max_dis)
                {
                    actual++;
                }
            }
        }
        int max_edges = k * (k - 1) / 2;
        sum += (double)actual / max_edges;
    }
    return sum / g.N;
}

int dijkstra(Graph g, int start, int end, int *path)
{
    int *dist = (int *)malloc(sizeof(int) * g.N);
    int *prev = (int *)malloc(sizeof(int) * g.N);
    int *visited = (int *)calloc(g.N, sizeof(int));
    for (int i = 0; i < g.N; i++)
    {
        dist[i] = g.matrix[start][i];
        prev[i] = (dist[i] < max_dis && i != start) ? start : -1;
    }
    dist[start] = 0;
    visited[start] = 1;
    for (int count = 1; count < g.N; count++)
    {
        int u = -1, min = max_dis;
        for (int i = 0; i < g.N; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                u = i;
                min = dist[i];
            }
        }
        if (u == -1)
            break;
        visited[u] = 1;
        for (int v = 0; v < g.N; v++)
        {
            if (!visited[v] && g.matrix[u][v] < max_dis)
            {
                int alt = dist[u] + g.matrix[u][v];
                if (alt < dist[v])
                {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
        }
    }
    // build path
    int u = end;
    int idx = 0;
    while (u != -1)
    {
        path[idx++] = u;
        u = prev[u];
    }
    // reverse
    for (int i = 0; i < idx / 2; i++)
    {
        int tmp = path[i];
        path[i] = path[idx - 1 - i];
        path[idx - 1 - i] = tmp;
    }
    int res = dist[end];
    free(dist);
    free(prev);
    free(visited);
    return res;
}

void printPath(int d, int *path, Graph g)
{
    printf("Path: ");
    for (int i = 0; path[i] != -1 && i < g.N; i++)
    {
        printf("%s", g.vertex[path[i]]);
        if (path[i + 1] != -1 && g.matrix[path[i]][path[i + 1]] < max_dis)
            printf("->");
    }
    printf("\n");
}

int Diameter(Graph g)
{
    int n = g.N;
    // initialize distance
    int **dist = (int **)malloc(sizeof(int *) * n);
    for (int i = 0; i < n; i++)
    {
        dist[i] = (int *)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++)
            dist[i][j] = g.matrix[i][j];
    }
    // Floyd-Warshall
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
    int diameter = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (dist[i][j] < max_dis && dist[i][j] > diameter)
                diameter = dist[i][j];
        }
    }
    // free
    for (int i = 0; i < n; i++)
        free(dist[i]);
    free(dist);
    return diameter;
}

int Radius(Graph g)
{
    int n = g.N;
    int **dist = (int **)malloc(sizeof(int *) * n);
    for (int i = 0; i < n; i++)
    {
        dist[i] = (int *)malloc(sizeof(int) * n);
        for (int j = 0; j < n; j++)
            dist[i][j] = g.matrix[i][j];
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
    int radius = max_dis;
    for (int i = 0; i < n; i++)
    {
        int ecc = 0;
        for (int j = 0; j < n; j++)
        {
            if (dist[i][j] < max_dis && dist[i][j] > ecc)
                ecc = dist[i][j];
        }
        if (ecc < radius)
            radius = ecc;
    }
    for (int i = 0; i < n; i++)
        free(dist[i]);
    free(dist);
    return radius;
}

int main()
{
    int node_num, edge_num;
    scanf("%d %d", &node_num, &edge_num);
    Graph g = createGraph(node_num);
    for (int i = 0; i < node_num; i++)
    {
        sprintf(g.vertex[i], "%d", i);
    }
    for (int i = 0; i < edge_num; i++)
    {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        g.matrix[u][v] = w;
        g.matrix[v][u] = w;
    }
    printf("connected: %d\n", isConnected(g));
    int *degree = (int *)malloc(sizeof(int) * g.N);
    nodeDegree(g, degree);
    printf("degree distribution:\n");
    for (int i = 0; i < g.N; i++)
    {
        printf("node%s:%d,", g.vertex[i], degree[i]);
    }
    printf("\n");
    double c = clusteringCoefficient(g);
    printf("clustering coefficient:%f\n", c);
    if (isConnected(g))
    {
        int *short_path = (int *)malloc(sizeof(int) * g.N);
        // initialize path array with -1
        for (int i = 0; i < g.N; i++)
            short_path[i] = -1;
        int dis = dijkstra(g, 1, 3, short_path);
        printf("the minimum fare between 1 and 3: %d\n", dis);
        printPath(dis, short_path, g);
        free(short_path);
        int d = Diameter(g);
        printf("diameter:%d\n", d);
        int r = Radius(g);
        printf("radius:%d\n", r);
    }
    return 0;
}
