#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>
#include <chrono>
#define MAXCOUNT 200000
using namespace std;
using namespace std::chrono;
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
vector<int> kahn(const Graph& g);
void addEdge(Graph& g, int src, int dest);
Graph readGraph(istream& in);
void printOrder(const string& title, const vector<int>& order, const unordered_map<int,string>&name, bool showName);
void dfsUtil(int u, const Graph& g, vector<int>& state,vector<int>& order, bool& hasCycle);
vector<int> dfsTopo(const Graph& g);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    auto start_read = high_resolution_clock::now();
    Graph g = readGraph(cin);
    auto stop_read = high_resolution_clock::now();
    auto timeRead = duration<double,milli>(stop_read - start_read);
    unordered_map<int, string> courseNames = {
            {0,  "Discrete Mathematics"},
            {1,  "Calculus 1"},
            {2,  "Intro to Programming"},
            {3,  "Linear Algebra"},
            {4,  "Data Structures"},
            {5,  "Calculus 2"},
            {6,  "Probability & Statistics"},
            {7,  "Algorithms"},
            {8,  "Computer Architecture"},
            {9,  "Database Systems"},
            {10, "Operating Systems"},
            {11, "Computer Networks"},
            {12, "Artificial Intelligence"},
            {13, "Software Engineering"},
            {14, "Machine Learning"},
            {15, "Data Mining"},
            {16, "Project 1"},
            {17, "Project 2 "}
    };
    bool useNames = false;
    if (g.showName ==1)
    {
        useNames = true;
    }
    bool dfsPrint = false;
    bool kahnPrint = false;
    vector<int> orderDfs;
    vector<int> orderKahn;
    //kahn
    auto start_kahn = high_resolution_clock::now();
    try {
        orderKahn = kahn(g);
        kahnPrint = true;
    }
    catch (const CycleError& e) {
        cout << "Kahn ERROR: " << e.message << "\n";
    }
    auto stop_kahn = high_resolution_clock::now();
    auto timeKahn = duration<double,milli>(stop_kahn - start_kahn);
    //dfs
    auto start_dfs = high_resolution_clock::now();
    try {
        orderDfs = dfsTopo(g);
        dfsPrint = true;
    }
    catch (const CycleError& e) {
        cout << "DFS  ERROR: " << e.message << "\n";
    }
    auto stop_dfs = high_resolution_clock::now();
    auto timeDFS = duration<double,milli>(stop_dfs-start_dfs);
    if(kahnPrint)
    {
        printOrder("Kahn:  ", orderKahn, courseNames, useNames);
    }
    if(dfsPrint)
    {
        printOrder("DFS:  ", orderDfs, courseNames, useNames);
    }
    
    cout << "-------Time-----------\n";
    cout << "Read Graph: " << timeRead.count() << " ms\n";
    cout << "Kahn algorithm: " << timeKahn.count() << " ms\n";
    cout << "DFS algorithm: " << timeDFS.count() << " ms\n";
    return 0;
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
Graph readGraph(istream& in) {
    Graph g;
    int n, m;
    int showName;
    if (!(in >>showName>> n >> m)) {
        g.n = 0;
        return g;
    }
    g.showName = showName;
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


void printOrder(const string& title, const vector<int>& order, const unordered_map<int, string>& names, bool showName)
{
    cout << title << "[";
    for (long long unsigned int i = 0; i < order.size(); i++) {
        int id = order[i];
        if (showName)
            cout << names.at(id);
        else
            cout << id;
        if(i+1 < order.size())
        {
            cout<<", ";
        }
    }
    cout << "]\n";
}


