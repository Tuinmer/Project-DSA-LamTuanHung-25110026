# Topological Sort and Dependency Resolution

# Final Project Report 

| Student | Student ID | 
|---|---|---|
| Lâm Tuấn Hưng | 25110026 | 

## Problem Restatement

In a university curriculum, some courses require students to complete other courses before they can enroll in them. For example, students must complete Data Structures before taking Algorithms.

The main objective of this project is to implement Kahn's algorithm and DFS to find a valid enrollment order for 18 courses based on their prerequisites. Both algorithms must also be able to detect circular dependencies, report an error when no valid order exists and explain why different topological orders can still be valid.

## 1. Algorithms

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
1. Use an array `state` to mark nodes: `0` (unvisited/WHITE), `1` (visiting/GRAY), `2` (visited/BLACK).
2. In `dfsTopo`, loop through all vertices; if `state[u] == 0`, call the recursive helper `dfsUtil(u)` (this also handles disconnected graphs).
3. In `dfsUtil(u)`, set `state[u] = 1` and check every neighbor `v`:
   - If `state[v] == 0`, recurse `dfsUtil(v)`.
   - If `state[v] == 1`, we meet a node currently `visiting` → a cycle is detected (`hasCycle = true`).
   - If `state[v] == 2`, ignore it.
4. After visiting all children of `u`, mark it as `visited` (`state[u] = 2`) and push `u` to `finishOrder`.
5. Reverse `finishOrder` at the end: since children are pushed before parents, reversing gives the correct parent-before-child topological order.
6. If `hasCycle` is true, throw `CycleError` instead of crashing.

## 2. Complexity Analysis

| Criterion | Value |
| :--- | :--- |
| Time | **O(V + E)** |
| Space | **O(V + E)** |

*Where V is the number of vertices (nodes) and E is the number of edges.*

## 3. Course Prerequisites and Enrollment Orders

The project applies topological sort to a realistic 18-course Computer Science curriculum graph in `Test/course_prereq.txt` (V = 18, E = 26).

**A. Course Prerequisites (18 Courses)**
1. Nodes 0..17 represent courses; directed edges `u -> v` mean course `u` must be taken before course `v`.
2. Input line 1 uses flag `showName = 1` to print course names instead of numeric IDs.
3. Core dependency branches:
   - Foundation courses: `0, 1, 2, 3` (all have an in-degree of zero).
   - Data structure: `0,2` -> `4 (Data Structures)` -> `7 (Algorithms)`, `9 (Database Systems)`, `10 (Operating Systems)`, `13 (Software Engineering)`.
   - AI/ML branch: `6 (Probability & Statistics)` + `7 (Algorithms)` -> `12 (Artificial Intelligence)` -> `14 (Machine Learning)` -> `15 (Data Mining)`.
   - Thesis branch: `11 (Networks)`, `14 (ML)`, `16 (Project 1)` -> `17 (Project 2)`.

**B. Enrollment Order Output**
1. Run both Kahn's algorithm and DFS on `Test/course_prereq.txt`.
2. **Kahn output:** `[Discrete Mathematics, Calculus 1, Intro to Programming, Linear Algebra, Calculus 2, Data Structures, Computer Architecture, Probability & Statistics, Algorithms, Database Systems, Software Engineering, Operating Systems, Artificial Intelligence, Project 1, Computer Networks, Machine Learning, Data Mining, Project 2]`
3. **DFS output:** `[Linear Algebra, Intro to Programming, Computer Architecture, Calculus 1, Calculus 2, Probability & Statistics, Discrete Mathematics, Data Structures, Software Engineering, Operating Systems, Computer Networks, Database Systems, Algorithms, Project 1, Artificial Intelligence, Machine Learning, Project 2, Data Mining]`

4. Both orders are valid: every prerequisite appears before its dependent course.

## 4. Hand-Trace

**Test file:** `Test/small.txt`  
**Graph:** 6 vertices (`0..5`), 6 directed edges  
**Flag:** `showName = 0` (print numeric IDs)

### 4.1. Input
```text
0
6 6
5 2
5 0
4 0
4 1
2 3
3 1
```
### 4.2. Graph Representation

| Vertex `u` | Adjacency List `adj[u]` | Initial `indeg[u]` | Incoming Edges |
| :---: | :--- | :---: | :--- |
| 0 | `[]` | 2 | `5 -> 0`, `4 -> 0` |
| 1 | `[]` | 2 | `4 -> 1`, `3 -> 1` |
| 2 | `[3]` | 1 | `5 -> 2` |
| 3 | `[1]` | 1 | `2 -> 3` |
| 4 | `[0, 1]` | 0 | — |
| 5 | `[2, 0]` | 0 | — |

**Initial `indeg` array:** `[2, 2, 1, 1, 0, 0]`

### 4.3. Kahn's Algorithm Hand-Trace (Simplified)
Initial `indeg = [2, 2, 1, 1, 0, 0]`, initial Queue `= [4, 5]`, `order = []`.

| Step | Pop `u` | What Happens | `order` after step | Queue after step |
| :---: | :---: | :--- | :--- | :--- |
| 1 | 4 | Decrease `indeg[0]` & `indeg[1]` to 1 → no new ready nodes | `[4]` | `[5]` |
| 2 | 5 | Decrease `indeg[2]` & `indeg[0]` to 0 → push `2, 0` | `[4, 5]` | `[2, 0]` |
| 3 | 2 | Decrease `indeg[3]` to 0 → push `3` | `[4, 5, 2]` | `[0, 3]` |
| 4 | 0 | No outgoing edges → nothing pushed | `[4, 5, 2, 0]` | `[3]` |
| 5 | 3 | Decrease `indeg[1]` to 0 → push `1` | `[4, 5, 2, 0, 3]` | `[1]` |
| 6 | 1 | No outgoing edges → nothing pushed | `[4, 5, 2, 0, 3, 1]` | `[]` |

- Queue becomes empty and `order.size() = 6 == V` → **no cycle**.
- **Kahn result:** `[4, 5, 2, 0, 3, 1]`

### 4.4. DFS Hand-Trace (3 State)
State rule: `0` = unvisited, `1` = visiting, `2` = finished.  

Initial: all nodes are `0`, `finishOrder = []`.
| Step | Start Node | Path & What Happens | `finishOrder` after step |
| :---: | :---: | :--- | :--- |
| 1 | 0 | Visit `0` → no children → mark `0` done | `[0]` |
| 2 | 1 | Visit `1` → no children → mark `1` done | `[0, 1]` |
| 3 | 2 | Visit `2` → go to `3` → `3`'s child `1` is already done → finish `3`, then finish `2` | `[0, 1, 3, 2]` |
| 4 | 3 | `3` is already done → skip | `[0, 1, 3, 2]` |
| 5 | 4 | Visit `4` → children `0, 1` are already done → finish `4` | `[0, 1, 3, 2, 4]` |
| 6 | 5 | Visit `5` → children `2, 0` are already done → finish `5` | `[0, 1, 3, 2, 4, 5]` |
- No node is revisited while `visiting` (state `1`) → **no cycle**.
- `finishOrder` = `[0, 1, 3, 2, 4, 5]`
- Reverse `finishOrder` for the answer → *`[5, 4, 2, 3, 1, 0]`*
-**DFS result:** `[5, 4, 2, 3, 1, 0]`

### 4.5. Program Output vs. Hand-Trace

```text
Program Output:
Kahn: [4, 5, 2, 0, 3, 1]
DFS:  [5, 4, 2, 3, 1, 0]
Handtrace Output:
Kahn: [4, 5, 2, 0, 3, 1]
DFS:  [5, 4, 2, 3, 1, 0]
```

## 5. Why Both Orders Are Valid

A directed acyclic graph can have multiple valid topological orders. As long as in every edge `u->v` there is already a `u` in the sort before `v`, this mean that no matter the order of the topological sort if this happend then the order is valid. The reason for both the Kahn and DFS algorithm to produce difference order, is because both of them have difference approaches that they follow so they produce difference order: with kahn using a FIFO approach with queue while DFS uses recursion which act like a stack LIFO reverses the finish order at the end.

Checking all 6 edges (`4->0`, `4->1`, `5->0`, `5->2`, `2->3`, `3->1`),both outputs satisfy every constraint: `4` is always before `0` and `1`; `5` is always before `0` and `2`; `2` is always before `3`; `3` is always before `1` . Therefore, both Kahn and DFS produce valid topological orders. The only difference is the swapping of independent vertices like `4` and `5`.

## 6. Testing and Experimental Results

### 6.1. Cycle Detection

I tested the program with a graph that has a circular dependency (`Test/cycle.txt`: 0 → 1 → 2 → 3 → 0). 
Instead of crashing, the program successfully catches the error and prints a clear message: `Cycle detected: topological sort impossible`.

### 6.2. Test Results

| No. | Test | V | E | Read Graph (ms) | Kahn (ms) | DFS (ms) | Output / Result |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `small.txt` | 6 | 6 | 0.0623 | 0.0009 | 0.0003 | Kahn: `[4, 5, 2, 0, 3, 1]`, DFS `[5, 4, 2, 3, 1, 0]` |
| 2 | `cycle.txt` | 4 | 4 | 0.0641 | 0.0794 | 0.0060 | Output:`CycleError`|
| 3 | `empty.txt` | 0 | 0 | 0.0518 | 0.0001 | 0.0001 | Kahn:`[]`,DFS: `[]` |
| 4 | `single.txt` | 1 | 0 | 0.0558 | 0.0006 | 0.0003 | Kahn:`[0]`,DFS: `[0]` |
| 5 | `allDup.txt` | 4 | 15 | 0.0533 | 0.0007 | 0.0003 | Kahn:`[0, 1, 2, 3]`,DFS: `[0, 1, 2, 3]` |
| 6 | `course_prereq.txt` | 18 | 26 | 0.0539 | 0.0012 | 0.0006 | Valid order |
| 7 | `large.txt` | 100,000 | 500,000 | 124.53 | 4.4845 | 4.4098 | Valid order |

### 6.3. Observations

- On `Test/large.txt` (100,000 vertices, 500,000 edges), Kahn takes **4.4845 ms** and DFS takes **4.4098 ms**.
- On `Test/small.txt`, both algorithms finish in less than 0.001 ms, matching the hand-trace result.

An Adjacency Matrix would require O(V²) memory (~40 GB), so Adjacency List is used.

## 7. Limitation and future plan

- The Queue currently is limited to 200,000 elements. If a queue contains more elements than this, a queue overflow would occur, thus providing an incorrect cycle detection result.
- DFS uses recursion which mean, when working with graphs containing long dependency chains, may cause a stack overflow.
- The showName method currently works only with 18 predetermined courses. This will require editing the source code if we add more courses.
- This program assumes that the input file has the correct format and all vertex IDs fall into the valid range. In case of invalid input, the program can crash.

## 8. Changes I would have made with 2 more weeks:

If I have another 2 weeks I would like to work with this code longer in order to improve how it deals with big graphs and unexpected inputs in the future. Additionally, I would also run more diverse test cases to observe how both algorithms work in different conditions.

## 9. Hardest part of this project:

The most difficult part of this project was the measurement of the algorithm's execution time. Initially, measuring algorithm times included all processes like reading the graph and showing the output. This made it difficult to compare the two algorithms.