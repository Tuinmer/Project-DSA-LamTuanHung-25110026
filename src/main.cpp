#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#define MAXCOUNT 200000
using namespace std;
typedef struct {
    int data[MAXCOUNT];
    int front;
    int rear;
    int count;
}Queue;
typedef struct {
    int data[MAXCOUNT];
    int top;
}Stack;
typedef struct {
    int n;
    vector<vector<int>> adj;
    vector<int> indeg;
}Graph;
struct CycleError {
    string message;
};

void initQueue(Queue* q);
void initStack(Stack* s);
bool isFullQueue(Queue* q);
bool isEmptyQueue(Queue* q);
bool enqueue(Queue* q, int value);
bool dequeue(Queue* q, int* outValue);
vector<int> kahn(const Graph& g);
void addEdge(Graph& g, int src, int dest);
Graph readGraph(istream& in);
void dfsUtil(int u, const Graph& g, vector<int>& state,vector<int>& order, bool& hasCycle);
vector<int> dfsTopo(const Graph& g);
int main() {
    int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Graph g = readGraph(cin);

    // ---- Kahn ----
    try {
        vector<int> order = kahn(g);
        cout << "Kahn: [";
        for (size_t i = 0; i < order.size(); ++i)
            cout << order[i] << (i + 1 < order.size() ? ", " : "");
        cout << "]\n";
    }
    catch (const CycleError& e) {
        cout << "Kahn ERROR: " << e.message << "\n";
    }

    // ---- DFS ----
    try {
        vector<int> order = dfsTopo(g);
        cout << "DFS:  [";
        for (size_t i = 0; i < order.size(); ++i)
            cout << order[i] << (i + 1 < order.size() ? ", " : "");
        cout << "]\n";
    }
    catch (const CycleError& e) {
        cout << "DFS  ERROR: " << e.message << "\n";
    }

    return 0;
}
}
void initQueue(Queue* q)
{
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}
void initStack(Stack* s)
{
    s->top = -1;
}
bool isFullQueue(Queue* q)
{
    return q->count == MAXCOUNT;
}
bool isEmptyQueue(Queue* q)
{
    return q->count == 0;
}
bool enqueue(Queue* q, int value)
{
    if (isFullQueue(q))
    {
        cout << "Queue overflow";
        return false;
    }
    q->data[q->rear] = value;
    q->rear = (q->rear + 1) % MAXCOUNT;
    q->count++;
    return true;
}
bool dequeue(Queue* q, int* outValue)
{
    if (isEmptyQueue(q))
    {
        cout << "Queue underflow";
        return false;
    }
    *outValue = q->data[q->front];
    q->front = (q->front + 1) % MAXCOUNT;
    q->count--;
    return true;
}
void addEdge(Graph& g, int src, int dest)
{
    g.adj[src].push_back(dest);  
    g.indeg[dest]++;              
}
//KAHN ALGORITHM (BFS + INDEGREE COUNTING)
vector<int> kahn(const Graph& g)
{
    vector<int> order;
    vector<int> indeg = g.indeg;
    Queue q;
    initQueue(&q);
    for (int i = 0;i < g.n;i++)
    {
        if (g.indeg[i] == 0)
        {
            enqueue(&q, i);
        }
    }
    while (!isEmptyQueue(&q))
    {
        int n;
        dequeue(&q, &n);
        order.push_back(n);
        for (int v : g.adj[n])
        {
            indeg[v]--;
            if (indeg[v] == 0)
            {
                enqueue(&q, v);
            }
        }
    }
    if ((int)order.size() != g.n)
    {
        throw CycleError{ "Error cycle detected, topological sort impossible" };
    }
    return order;
}

Graph readGraph(istream& in) {
    Graph g;
    int n, m;
    if (!(in >> n >> m)) {
        g.n = 0;
        return g;
    }
    g.n = n;
    g.adj.assign(n, {});
    g.indeg.assign(n, 0);
    for (int i = 0; i < m; ++i) {
        int u, v;
        in >> u >> v;
        addEdge(g, u, v);
    }
    return g;
} //USED AI TO GENERATE 

//DFS
void dfsUtil(int u, const Graph& g, vector<int>& state, vector<int>& order, bool& hasCycle)
{
    state[u] = 1;    //state: 1:is visiting     0:hasn't visited      2:Finish visiting, ignore
    for (int v : g.adj[u])
    {
        if (state[v] == 0)
        {
            dfsUtil(v, g, state, order, hasCycle);
        }
        else if (state[v] == 1)
        {
            hasCycle = true;
        }
    }
    state[u] = 2;
    order.push_back(u);
}
vector<int> dfsTopo(const Graph& g)
{
    vector<int> state(g.n, 0);       
    vector<int> finishOrder;
    finishOrder.reserve(g.n);
    bool hasCycle = false;

    for (int u = 0; u < g.n; ++u)
        if (state[u] == 0)
            dfsUtil(u, g, state, finishOrder, hasCycle);
    if (hasCycle)
        throw CycleError{"Cycle detected: topological sort impossible" };
    reverse(finishOrder.begin(), finishOrder.end());
    return finishOrder;
}

