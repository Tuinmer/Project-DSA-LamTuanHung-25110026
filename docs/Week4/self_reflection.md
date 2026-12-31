# Self-Reflection

## Lâm Tuấn Hưng (25110026)

**What I did:** implemented Kahn's algorithm and DFS for topological sort, built the Queue and Graph structures, created the 18-course prerequisite graph and test cases, measured runtime, and wrote the reports.

**What I understood:**

- It is possible for a topological sort to have more than one valid outcome. For example, if more than one node has an in-degree of zero, the starting point can be different which can result in a completely different order.
- Kahn's algorithm in this project uses a FIFO queue structure whereas DFS uses recursion which follows the LIFO principle.
- An adjacency list takes up O(V+E) memory whereas an adjacency matrix takes up O(V^2), which can be a problem when dealing with large tests.
- Using a try-catch block allows the program to catch CycleError and print out the error without crashing the whole application.
- Both algorithms have the time complexity of O(V+E) and based on the large test result, they have almost the same execution time.
- In Kahn's algorithm, when the in-degree of a node becomes zero, it means that all of its dependencies have been resolved so it can be added to the queue.
- In DFS, a node is added to the finishOrder after all of its children are finished, which is why we need to reverse the finishOrder at the end.
- Kahn detects a cycle when the number of processed nodes is smaller than V, whereas DFS detects a cycle when it encounters a node that is still being visited (state = 1).
- In the 18-course graph, each edge u -> v means that course u must be completed before course v, for example Data Structures must be completed before Algorithms.
- In Test/small.txt, Kahn's result starts with node 4 whereas DFS's result starts with node 5. Even though the two results are quite different, both of them are valid since they satisfy all 6 edges in the graph.

**AI usage:** Used DeepSeek to suggest test sets (large.txt, allDup.txt) and how to present timing tables.