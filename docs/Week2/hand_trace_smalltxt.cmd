# Hand-Trace: Kahn's Algorithm & DFS
**Test file:** `Test/small.txt`  
**Graph:** 6 vertices (`0..5`), 6 directed edges  
**Flag:** `showName = 0` (print numeric IDs)
## 1. Input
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
## 2. Graph Representation

| Vertex `u` | Adjacency List `adj[u]` | Initial `indeg[u]` | Incoming Edges |
| :---: | :--- | :---: | :--- |
| 0 | `[]` | 2 | `5 -> 0`, `4 -> 0` |
| 1 | `[]` | 2 | `4 -> 1`, `3 -> 1` |
| 2 | `[3]` | 1 | `5 -> 2` |
| 3 | `[1]` | 1 | `2 -> 3` |
| 4 | `[0, 1]` | 0 | — |
| 5 | `[2, 0]` | 0 | — |
**Initial `indeg` array:** `[2, 2, 1, 1, 0, 0]`
---
## 3. Kahn's Algorithm Hand-Trace
| Step | Queue Before | Pop `u` | Order After | Decreased `indeg[v]` | Newly Enqueued | Queue After |
| :---: | :--- | :---: | :--- | :--- | :---: | :--- |
| 1 | `[4, 5]` | 4 | `[4]` | `indeg[0]=1`, `indeg[1]=1` | — | `[5]` |
| 2 | `[5]` | 5 | `[4, 5]` | `indeg[2]=0`, `indeg[0]=0` | 2, 0 | `[2, 0]` |
| 3 | `[2, 0]` | 2 | `[4, 5, 2]` | `indeg[3]=0` | 3 | `[0, 3]` |
| 4 | `[0, 3]` | 0 | `[4, 5, 2, 0]` | — | — | `[3]` |
| 5 | `[3]` | 3 | `[4, 5, 2, 0, 3]` | `indeg[1]=0` | 1 | `[1]` |
| 6 | `[1]` | 1 | `[4, 5, 2, 0, 3, 1]` | — | — | `[]` |
- `order.size() = 6 == V` → No cycle.
- **Kahn result:** `[4, 5, 2, 0, 3, 1]`
---
## 4. DFS Hand-Trace (3 Colors)
Color : `0 ` (unvisited), `1 ` (visiting), `2 ` (finished)
| Step | Action | Call Stack | `state[0..5]` | `finishOrder` |
| :---: | :--- | :--- | :--- | :--- |
| 1 | Start DFS at `0`: no children → BLACK | `[]` | `[2, 0, 0, 0, 0, 0]` | `[0]` |
| 2 | Start DFS at `1`: no children → BLACK | `[]` | `[2, 2, 0, 0, 0, 0]` | `[0, 1]` |
| 3 | Start DFS at `2`: visit child `3` | `[2]` | `[2, 2, 1, 1, 0, 0]` | `[0, 1]` |
| 4 | At `3`: child `1` is BLACK (skip) → `3` BLACK | `[2]` | `[2, 2, 1, 2, 0, 0]` | `[0, 1, 3]` |
| 5 | Back to `2`: done → `2` BLACK | `[]` | `[2, 2, 2, 2, 0, 0]` | `[0, 1, 3, 2]` |
| 6 | Start DFS at `4`: children `0, 1` BLACK → `4` BLACK | `[]` | `[2, 2, 2, 2, 2, 0]` | `[0, 1, 3, 2, 4]` |
| 7 | Start DFS at `5`: children `2, 0` BLACK → `5` BLACK | `[]` | `[2, 2, 2, 2, 2, 2]` | `[0, 1, 3, 2, 4, 5]` |
- No visiting neighbor encountered → `hasCycle = false`.
- **Reverse `finishOrder`:** `[5, 4, 2, 3, 1, 0]`
- **DFS result:** `[5, 4, 2, 3, 1, 0]`
---

## 5. Program Output vs. Hand-Trace

Command:
```powershell
cmd /c ".\topo.exe < Test\small.txt"
```

Output:
```text
Kahn: [4, 5, 2, 0, 3, 1]
DFS:  [5, 4, 2, 3, 1, 0]
```
->Both outputs match the hand-trace exactly.