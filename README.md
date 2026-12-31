# Project DSA

## Members

| No. | Full Name | Student ID |
| :---: | :--- | :---: |
| 1 | Lam Tuan Hung | 25110026 |

## Task 
### Week 1
Task | File |
|:--- | :--- |
|Implemented Kahn's Algorithm (BFS + In-degree) | [main.cpp](src/main.cpp) |
| Implemented DFS Algorithm (Finish-time ordering) | [main.cpp](src/main.cpp) |
| Implemented data structures (Graph, Queue) and Cycle Detection | [main.cpp](src/main.cpp) |
| Described algorithms, complexity, and designed basic test cases | [docs/Week1/week1.md](docs/Week1/week1.md), [Test/](Test/) |

### Week 2
| Task | File |
| :--- | :--- |
| Hand-traced Kahn & DFS on `Test/small.txt` | [docs/Week2/hand_trace.md](docs/Week2/hand_trace_smalltxt.md) |
| Seperate Kahn algorithm, DFS and main to seperate file | [src/](src/)|
| Created 18-course prerequisite graph and enrollment order, print result | [Test/course_prereq.txt](Test/course_prereq.txt), [docs/test_evidence.txt](docs/test_evidence.txt)|
| Added course name display (`showName` flag) | [main.cpp](src/main.cpp)|
| Created large-scale test and measured runtime | [Test/large.txt](Test/large.txt), [docs/Week2/week2.md](docs/Week2/week2.md)|
| Wrote Week 2 report and updated AI usage log | [docs/Week2/week2.md](docs/Week2/week2.md), [docs/Week2/Ai_Usage_Log_week2.md](docs/Week2/Ai_Usage_Log_week2.md)| 

### Week 3
| Task | File |
| :--- | :--- |
| Added Week 2 actual hours, Week 3 plan and week3 actual hour |[docs/Week3/planning.md](docs/Week3/planning.md) |
| Separated timing measurement for Read Graph, Kahn, and DFS in milliseconds and optimize kahn for more accurate measurement | [main.cpp](src/main.cpp), [kahn.cpp](src/kahn.cpp) |
| Wrote explanation and hand-trace for why Kahn and DFS produce different orders | [docs/Week3/week3.md](docs/Week3/week3.md) |
| Updated test evidence and large-scale benchmark output | [docs/test_evidence.txt](docs/test_evidence.txt), [docs/Week3/week3.md](docs/Week3/week3.md) |
| Updated build/run instructions and Week 3 AI usage log | [docs/Week3/Ai_Usage_Log_week3.md](docs/Week3/Ai_Usage_Log_week3.md), [README.MD](README.md) |

### Week 4

| Task | File |
| :--- | :--- |
| Completed final report | [Final Report](docs/Week4/final_report.md) |
| Completed self-reflection | [Self Reflection](docs/Week4/self_reflection.md) |
| Added Week 4 planning and actual hours spent on the project | [Planning](docs/Week4/planning.md) |

*(How to build: g++ -std=c++17 -O2 src/main.cpp src/kahn.cpp src/dfs.cpp -o topo.exe)*
*(How to run:`Get-Content Test\small.txt | .\topo.exe`) (for other test change small.txt into cycle.txt, empty.txt or others)*

