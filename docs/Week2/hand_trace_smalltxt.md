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
## 3. Kahn's Algorithm Hand-Trace (Simplified)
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
---
## 4. DFS Hand-Trace (3 State)
State rule: `1` = unvisited, `2` = visiting, `3` = finished.  
Initial: all nodes are `1`, `finishOrder = []`.
| Step | Start Node | Path & What Happens | `finishOrder` after step |
| :---: | :---: | :--- | :--- |
| 1 | 0 | Visit `0` → no children → mark `0` done | `[0]` |
| 2 | 1 | Visit `1` → no children → mark `1` done | `[0, 1]` |
| 3 | 2 | Visit `2` → go to `3` → `3`'s child `1` is already done → finish `3`, then finish `2` | `[0, 1, 3, 2]` |
| 4 | 3 | `3` is already done → skip | `[0, 1, 3, 2]` |
| 5 | 4 | Visit `4` → children `0, 1` are already done → finish `4` | `[0, 1, 3, 2, 4]` |
| 6 | 5 | Visit `5` → children `2, 0` are already done → finish `5` | `[0, 1, 3, 2, 4, 5]` |
- No node is revisited while `visiting` (state `2`) → **no cycle**.
- `finishOrder` = `[0, 1, 3, 2, 4, 5]`
- Reverse `finishOrder` for the answer → *`[5, 4, 2, 3, 1, 0]`*
-**DFS result:** `[5, 4, 2, 3, 1, 0]`

## 5. Program Output vs. Hand-Trace
Program Output:
Kahn: [4, 5, 2, 0, 3, 1]
DFS:  [5, 4, 2, 3, 1, 0]
Handtrace Output:
Kahn: [4, 5, 2, 0, 3, 1]
DFS:  [5, 4, 2, 3, 1, 0]
-> Both output are identical to eachother.