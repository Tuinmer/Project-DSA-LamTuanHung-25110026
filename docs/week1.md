# Week 1 Report: Topological Sort

## 1. Algorithm
The project uses 2 algorithms to find the topological order of a Directed Acyclic Graph (DAG):
**A. Kahn's Algorithm (BFS + In-degree counting)**
Steps:
1. Count the `in-degree` (number of incoming edges) for every node.
2. Put all nodes with `in-degree == 0` (no dependencies) into a Queue.
3. Take a node out of the Queue, add it to the result `order`. 
4. Decrease the `in-degree` of its neighbors by 1. If a neighbor's `in-degree` becomes `0`, push it to the Queue.
5. If the final `order` doesn't have enough nodes (size < V), it means there is a cycle.

**B. DFS with Finish-time Ordering**
Steps:
1. Use an array state to mark nodes: 0 (unvisited), 1 (visiting), 2 (visited).
2. Run DFS from each unvisited node.
3. If we meet a node that is currently visting, a cycle is detected because we are already searching in it.
4. After visiting all children of a node, mark it as `visited` (state 2) and push it to an array.
5. Reverse the array at the end to get the correct order.

## 2. Complexity

| Criterion | Value |
| :--- | :--- |
| Time | **O(V + E)** |
| Space | **O(V + E)** |

*Where V is the number of vertices (nodes) and E is the number of edges.*

## 3. Testing

### 3.1. Normal example
Using the graph in `Test/small.txt` (6 nodes, 6 edges), the program works correctly and gives valid orders.
* **Kahn output:** `[4, 5, 2, 0, 3, 1]`
* **DFS output:** `[5, 4, 2, 3, 1, 0]`

### 3.2. Edge cases
| No. | Case | Status |
| :---: | :--- | :--- |
| 1 | Empty input (0 nodes) | Passed |
| 2 | Only 1 node | Passed |
| 3 | Disconnected graph | Passed |

### 3.3. Invalid input (Cycle Detection)
I tested the program with a graph that has a circular dependency (e.g., A → B → C → A). 
Instead of crashing, the program successfully catches the error and prints a clear message: `Cycle detected: topological sort impossible`.