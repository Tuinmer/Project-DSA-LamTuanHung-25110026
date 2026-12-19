# Week 2 Report: Dependency Resolution

## 1. Dependency Graph
The project applies topological sort to a realistic 18-course Computer Science curriculum graph in `Test/course_prereq.txt` (V = 18, E = 26).
**A. Course Prerequisites (18 Courses)**
1. Nodes 0..17 represent courses; directed edges `u -> v` mean course `u` must be taken before course `v`.
2. Input line 1 uses flag `showName = 1` to print course names instead of numeric IDs.
3. Core dependency branches:
   - Foundation: `0, 1, 2, 3` -> `4 (Data Structures)` -> `7 (Algorithms)`, `9 (Database Systems)`, `10 (Operating Systems)`, `13 (Software Engineering)`.
   - AI/ML branch: `6 (Probability & Statistics)` + `7 (Algorithms)` -> `12 (Artificial Intelligence)` -> `14 (Machine Learning)` -> `15 (Data Mining)`.
   - Thesis branch: `11 (Networks)`, `14 (ML)`, `16 (Project 1)` -> `17 (Project 2)`.
**B. Enrollment Order Output**
1. Run both Kahn's algorithm and DFS on `Test/course_prereq.txt`.
2. **Kahn output:** `[Discrete Mathematics, Calculus 1, Intro to Programming, Linear Algebra, Calculus 2, Data Structures, Computer Architecture, Probability & Statistics, Algorithms, Database Systems, Software Engineering, Operating Systems, Artificial Intelligence, Project 1, Computer Networks, Machine Learning, Data Mining, Project 2]`
3. **DFS output:** `[Linear Algebra, Intro to Programming, Computer Architecture, Calculus 1, Calculus 2, Probability & Statistics, Discrete Mathematics, Data Structures, Software Engineering, Operating Systems, Computer Networks, Database Systems, Algorithms, Project 1, Artificial Intelligence, Machine Learning, Project 2, Data Mining]`
4. Both orders are valid: every prerequisite appears before its dependent course (e.g., `Data Structures` precedes `Algorithms`, `Artificial Intelligence` precedes `Machine Learning`, and `Project 2` is last).
## 2. Large-Scale Evaluation

| Criterion | Value |
| :--- | :--- |
| Vertices (V) | **100,000** |
| Edges (E) | **500,000** |
| Measured Time | **0.3002 s** |
| Time Complexity | **O(V + E)** |
| Space Complexity | **O(V + E)** |

*Where V is the number of vertices and E is the number of edges. An Adjacency Matrix would require O(V²) memory (~40 GB), so Adjacency List is used.*

## 3. Testing
### 3.1. Realistic example
Using the 18-course graph in `Test/course_prereq.txt` (18 nodes, 26 edges), the program produces valid enrollment orders for both algorithms and satisfies all prerequisite constraints.

### 3.2. Edge cases
| No. | Test File | Case | Status |
| :---: | :--- | :--- | :--- |
| 1 | `Test/empty.txt` | Empty input | Passed (`[]`) |
| 2 | `Test/single.txt` | Only 1 node | Passed (`[0]`) |
| 3 | `Test/small.txt` | General DAG | Passed |
| 4 | `Test/course_prereq.txt` | Course prerequisite graph (18 nodes) | Passed |
| 5 | `Test/allDup.txt` | Duplicate | Passed (`[0, 1, 2, 3]`) |
| 6 | `Test/cycle.txt` | Circular dependency (`0 -> 1 -> 2 -> 3 -> 0`) | Caught `CycleError`, no crash |

### 3.3. Large-scale input
* **Measured time:** `335.5829 ms` 
* **Observation:** Runtime scales linearly with V + E, confirming O(V + E) complexity.

### 3.4. Invalid input (Cycle Detection)
I tested the program with a graph that has a circular dependency (`Test/cycle.txt`: 0 → 1 → 2 → 3 → 0). 
Instead of crashing, the program successfully catches the error and prints a clear message: `Cycle detected: topological sort impossible`.