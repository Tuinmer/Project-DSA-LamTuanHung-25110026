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
    int showName;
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
    for (int u = 0; u < g.n; u++)
        if (state[u] == 0)
            dfsUtil(u, g, state, finishOrder, hasCycle);
    if (hasCycle)
        throw CycleError{"Cycle detected: topological sort impossible" };
    reverse(finishOrder.begin(), finishOrder.end());
    return finishOrder;
}