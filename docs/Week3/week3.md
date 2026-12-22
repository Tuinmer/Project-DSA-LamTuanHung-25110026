# Week 3 Report:

## 1.Why Kahn and DFS produce difference but both valid ordering
A directed acrylic graph can have multiple valid topological orders. As long as in every edge `u->v` there is already a `u` in the sort before `v`, this mean that no matter the order of the topological sort if this happend then the order is valid. The reason for both the Kahn and DFS algorithm to produce difference order, is because both of them have difference principle that they follow so they produce difference order.

Using `Test/small.txt`:
Edges are `5->2`, `5->0`, `4->0`, `4->1`, `2->3`, `3->1`.
Initial `indeg` = [2,2,1,1,0,0]
At the beginning, both `4` and `5` have `indeg = 0`, so either can be picked first.

**Kahn:** Uses First in first out queue with BFS style
The initialization loop scans from `0` to `5`, so it first enqueue `4` then `5` -> `Queue = [4,5]`
-Pop `4` -> `order = [4]`; `Queue = [5]`; decrease indeg of `0` and `1` by 1, but both still has indeg of 1.
-Pop `5` -> `order = [4, 5]`;`Queue = [0]`; decrease indeg of `0` and `2` by 1 -> enqueue [2,0] 
-Pop `2` -> 'order = [4,5,2] ;`Queue = [0]`; decrease indeg of `0` and `1` by 1
-Pop `0`


