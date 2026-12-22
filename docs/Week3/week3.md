# Week 3 Report:

## 1.Why Kahn and DFS produce difference but both valid ordering
A directed acrylic graph can have multiple valid topological orders. As long as in every edge `u->v` there is already a `u` in the sort before `v`, this mean that no matter the order of the topological sort if this happend then the order is valid. The reason for both the Kahn and DFS algorithm to produce difference order, is because both of them have difference principle that they follow so they produce difference order.

Using `Test/small.txt`:
Edges are `5->2`, `5->0`, `4->0`, `4->1`, `2->3`, `3->1`.
Initial `indeg` = [2,2,1,1,0,0]
** Reuse handtrace from week 2
## Kahn Algorithm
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

## DFS Algorithm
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

## Why both are valid:
Checking all 6 edges (`4->0`, `4->1`, `5->0`, `5->2`, `2->3`, `3->1`),both outputs satisfy every constraint: `4` is always before `0` and `1`; `5` is always before `0` and `2`; `2` is always before `3`; `3` is always before `1` . Therefore, both Kahn and DFS produce valid topological orders. The only difference is the swapping of independent vertices like `4` and `5`.
