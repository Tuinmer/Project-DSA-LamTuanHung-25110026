# Self-Reflection

## Lâm Tuấn Hưng (25110026)

**What I did:** implemented Kahn's algorithm and DFS for topological sort, built the Queue and Graph structures, created the 18-course prerequisite graph and test cases, measured runtime, and wrote the reports.

**What I understood:**

- It is possible for a topological sort to have more than one valid outcome, for example if more than one node has an in-degree of zero the starting point can be different which make a complete different order.
- The Kahn algorithm will always use the FIFO queue structure whereas the DFS method uses LIFO and after which provide a reverse of the actual order.
- An adjacency list uses up to O(V+E) amount of memory and time whereas an adjacency matrix would use up to O(V^2), which can be an obstacle in large test.
- Using a try-catch block will be able to catch any CycleError and report it without breaking the overall application.
- Both the algorithm have the time complexity of O(V+E) and have almost the exact same exucution time.

**AI usage:** Used DeepSeek to suggest test sets (`large.txt`, `allDup.txt`) and how to present timing tables.
