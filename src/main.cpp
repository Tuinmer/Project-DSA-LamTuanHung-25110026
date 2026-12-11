#include <iostream>
#include <vector>
#define MAXCOUNT 100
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
void initQueue(Queue* q)
{
    q->front = 0;
    q->rear = -1;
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
bool dequeue(Queue* q, int *outValue)
{
    if (isEmptyQueue(q))
    {
        cout << "Stack underflow";
        return false;
    }
    *outValue = q->data[((q->front)++) % MAXCOUNT];
    return true;
}
bool isFullStack(Stack* s)
{
    return s->top == MAXCOUNT - 1;
}
bool isEmptyStack(Stack* s)
{
    return s->top == -1;
}
bool pushStack(Stack* s, int value)
{
    if (isFullStack(s))
    {
        cout << "Stack overflow";
        return false;
    }
    s->data[++(s->top)] = value;
    return true;
}
bool popStack(Stack* s, int* outvalue)
{
    if (isEmptyStack(s))
    {
        cout << "Stack underflow";
        return false;
    }
    *outvalue = s->data[(s->top)--];
    return true;
}
bool peapStack(Stack* s, int* outvalue)
{
    if (isEmptyStack(s))
    {
        cout << "Stack underflow";
        return false;
    }
    *outvalue = s->data[s->top];
    return true;
}
bool peapQueue(Queue* q, int* outvalue)
{
    if (isEmptyQueue(q))
    {
        cout << "Queue underflow";
        return false;
    }
    *outvalue = q->data[q->front];
    return true;
}
vector<int> kahn
int main()
{

}
