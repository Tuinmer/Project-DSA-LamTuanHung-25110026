# Week 3 Plan & Week 2 Actual Hours

**Student:** Lam Tuan Hung (25110026)

## 1. Actual Hours Spent in Week 2
- Total: 14 hours
  - Splitting `main.cpp`, `kahn.cpp`, `dfs.cpp` and fixing `struct Graph`/`showName`: 3h
  - Hand-trace `Test/small.txt` and building the 18-course graph: 4h
  - Adding `showName` display, `allDup.txt` test, generating & measuring `large.txt`: 4h
  - Writing Week 2 report, test evidence, and AI log: 3h

## 2. Week 3 Planning
- Day 1: Add Week 2 hours summary and Week 3 plan; separate timing for Read Graph, Kahn, and DFS in milliseconds; fix timing bugs (`stop_dfs` before `printOrder`, optimize Queue allocation in Kahn) 
- Day 2: Write `week3.md`, including hand-trace and explanation for why Kahn and DFS give different (but valid) orders.
- Day 3: Seperating the timing measurement for read graph, kahn and dfs and testing.
- Day 4: Update `README.md` and `AI_Usage_Log_Week3.md`.

## 3. Actual Hours Spent in Week 3
Total: **11 hours**
- Separating the timing measurement for Read Graph, Kahn, and DFS, and changing the display to milliseconds (`chrono` with `duration<double, milli>`): 2.5 hours
- Fixing timing issues: fixing minor bug that make the time wrong like moving `stop_dfs` before `printOrder`, optimizing Kahn Queue allocation (created once at program start instead of inside `kahn()`)`: 2.5 hours
- Writing explanation for why Kahn and DFS produce different (but both valid) orders on `Test/small.txt`: 2 hours
- Re-running all 7 tests (`small`, `cycle`, `empty`, `single`, `allDup`, `course_prereq`, `large`), recording the updated timing tables, and updating `docs/test_evidence.txt` and `docs/large_output.txt`: 1 hours
- Writing the Week 3 report, AI Usage Log Week 3, updating `README.md`, and committing changes daily: 3 hours

