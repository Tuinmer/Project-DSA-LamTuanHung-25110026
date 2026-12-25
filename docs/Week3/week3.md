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

## 2. Updated Test Results
| No. | Test | V | E | Read Graph (ms) | Kahn (ms) | DFS (ms) | Output / Result |
| :---: | :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| 1 | `small.txt` | 6 | 6 | 0.0623 | 0.0009 | 0.0003 | Kahn: `[4, 5, 2, 0, 3, 1]`, DFS `[5, 4, 2, 3, 1, 0]` |
| 2 | `cycle.txt` | 4 | 4 | 0.0641 | 0.0794 | 0.0060 | Output:`CycleError`|
| 3 | `empty.txt` | 0 | 0 | 0.0518 | 0.0001 | 0.0001 | Kahn:`[]`,DFS: `[]` |
| 4 | `single.txt` | 1 | 0 | 0.0558 | 0.0006 | 0.0003 | Kahn:`[0]`,DFS: `[0]` |
| 5 | `allDup.txt` | 4 | 15 | 0.0533 | 0.0007 | 0.0003 | Kahn:`[0, 1, 2, 3]`,DFS: `[0, 1, 2, 3]` |
| 6 | `course_prereq.txt` | 18 | 26 | 0.0539 | 0.0012 | 0.0006 | Valid order |
| 7 | `large.txt` | 100,000 | 500,000 | 124.53 | 4.4845 | 4.4098 | Valid order |
**Observations:**
- On `Test/large.txt` (100,000 vertices, 500,000 edges), Kahn takes **4.4845 ms** and DFS takes **4.4098 ms**. Both are almost equal and scale linearly with `V + E`, confirming the `O(V + E)` complexity.
- `Read Graph` takes **124.53 ms**, much larger than the algorithms because it parses 500,000 input lines using `cin` and builds adjacency lists dynamically.
- On `Test/small.txt`, both algorithms finish in less than 0.001 ms, matching the hand-trace result.
- On `Test/cycle.txt`, DFS detects the cycle slightly earlier (0.0060 ms) because it stops upon encountering a visiting/GRAY node, while Kahn processes remaining nodes before checking `order.size() != V`.