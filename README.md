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

## Week 3
### Week 3
| Task | File |
| :--- | :--- |
| Added Week 2 actual hours and Week 3 milestone plan | [docs/Week3/week3_report.md](docs/Week3/week3_report.md) |
| Separated timing measurement for Read Graph, Kahn, and DFS in milliseconds | [main.cpp](src/main.cpp) |
| Fixed Kahn timing by optimizing Queue allocation and added `order.reserve` | [kahn.cpp](src/kahn.cpp) |
| Wrote explanation and hand-trace for why Kahn and DFS produce different orders | [docs/Week3/week3_report.md](docs/Week3/week3_report.md) |
| Updated test evidence and large-scale benchmark output | [docs/test_evidence.txt](docs/test_evidence.txt), [docs/large_output.txt](docs/large_output.txt) |
| Completed Self-Explanation for all project requirements | [Self_Explanation.md](Self_Explanation.md) |
| Updated build/run instructions and Week 3 AI usage log | [README.md](README.md), [docs/Week3/AI_Usage_Log_Week3.md](docs/Week3/AI_Usage_Log_Week3.md) |
*(How to run:`Get-Content Test\small.txt | .\topo.exe`) (for other test change small.txt into cycle.txt, empty.txt or others)*
*(Time check for large test: `Measure-Command { Get-Content Test\large.txt | .\topo.exe }`)*
