# PROJECTX-
PROJECT 45 : IT HELP DESK CS212

## Build and run

Build `PROJ_MAIN.CPP` as the only source file in the executable. It contains the menu, shared declarations, and all team implementations.

- **Visual Studio:** Create an empty C++ project, add `PROJ_MAIN.CPP` as the source file, build the solution, and press **Ctrl+F5**.
- **PowerShell with g++:** Open the repository folder and run the following commands.

```powershell
g++ -std=c++11 PROJ_MAIN.CPP -o HelpDesk.exe
.\HelpDesk.exe
```

## Team code for review

In `PROJ_MAIN.CPP`, Ali's menu lists actions in order. The implementation sections that follow are labeled by contributor. The original files remain available for each member's walkthrough.

| Member | Part | Separate source |
| --- | --- | --- |
| Ali | Main Menu & System Integration | [Main Menu & System Integration.cpp](Main%20Menu%20%26%20System%20Integration.cpp) |
| Mariam | BST & Ticket Records | [TicketBST.cpp](TicketBST.cpp) |
| Mohannad | Queue & Ticket Assignment | [TicketQueue.cpp](TicketQueue.cpp) |
| Adam | Stack & Ticket History | [HistoryStack.cpp](HistoryStack.cpp) |
| Malak | Linked List & Technician Management | [Technicians.cpp](Technicians.cpp) |
| Yehia | Bubble Sort, Testing & Documentation | [Algorithms.cpp](Algorithms.cpp) |
