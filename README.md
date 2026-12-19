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
| Described algorithms, complexity, and designed basic test cases | [docs/week1.md](docs/week1.md), [Test/](Test/) |

### Week 2
| Task | File |
| :--- | :--- |
| Hand-traced Kahn & DFS on `Test/small.txt` | [docs/Week2/hand_trace.md](docs/Week2/hand_trace_smalltxt.md) |
| Seperate Kahn algorithm, DFS and main to seperate file | [src/](src/)|
| Created 18-course prerequisite graph and enrollment order, print result | [Test/course_prereq.txt](Test/course_prereq.txt), [docs/test_evidence.txt](docs/test_evidence.txt)|
| Added course name display (`showName` flag) | [main.cpp](src/main.cpp)|
| Created large-scale test and measured runtime | [Test/large.txt](Test/large.txt), [docs/week2.md](docs/week2.md)|
| Wrote Week 2 report and updated AI usage log | [docs/Week2/week2.md](docs/Week2/week2.md), [docs/Week2/AI_Usage_Log_Week2.md](docs/Week2/AI_Usage_Log_Week2.md)| 


*(How to run:`Get-Content Test\small.txt | .\topo.exe`) (for other test change small.txt into cycle.txt, empty.txt or others)*
*(Time check for large test: `Measure-Command { Get-Content Test\large.txt | .\topo.exe }`)*
