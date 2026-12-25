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
vector<int> kahn(const Graph& g)
{
    vector<int> order;
    vector<int> indeg = g.indeg;
    static Queue q;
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