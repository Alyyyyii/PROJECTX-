# IT Help Desk System

CS212 Data Structures, Project 45

This console program manages IT support tickets and technicians. It stores ticket records in a binary search tree, queues new tickets in arrival order, tracks technicians in a linked list, and records updates in a stack. The sorted view uses Bubble Sort to display a copy of the tickets by user name.

## Build and run

Build [PROJ_MAIN.CPP](PROJ_MAIN.CPP) as the only source file in the application. It contains the menu, shared types, and all team implementations.

### Visual Studio

1. Install Visual Studio with the **Desktop development with C++** workload.
2. Create a C++ **Empty Project**. In **Solution Explorer**, use **Add → Existing Item** to add `PROJ_MAIN.CPP` under **Source Files**.
3. Select **Build → Build Solution**, then press **Ctrl+F5** to run the console application.

### PowerShell with g++

Install a C++ compiler that provides `g++` and make it available on your `PATH`. Open PowerShell in the repository folder and run the following commands.

```powershell
g++ --version
g++ -std=c++11 -Wall -Wextra PROJ_MAIN.CPP -o HelpDesk.exe
.\HelpDesk.exe
```

### Visual Studio Code

Install Microsoft's **C/C++** extension and open the repository folder in Visual Studio Code with `g++` available on `PATH`. Press **Ctrl+Shift+B** to run **Build IT Help Desk**. On Windows, run `.\HelpDesk.exe` in the integrated PowerShell terminal.

## Use the menu

1. Choose `10` to add a technician. Technician IDs start at `1`.
2. Choose `1` to create a ticket. Ticket IDs start at `1001`. Choose `2` to search by ID or `3` to edit an open ticket.
3. Choose `4` and enter an available technician's ID. The oldest waiting ticket is assigned first. Choose `5` to resolve it and free the technician. Choose `6` to delete a resolved ticket.
4. Choose `7` or `8` for the tree views, `9` for the waiting queue, `11`–`13` to manage technicians, or `17` to list tickets by user name.
5. Choose `14` to display history, `15` to read the latest record, or `16` to remove that history record. Choose `18` for record counts or `0` to exit. Records are held in memory for the current session.

## Submission evidence

- [Project Documentation.pdf](Project%20Documentation.pdf)
- [Test cases and results](Tests.md)
- [Screenshots](Screenshots/) and [step-by-step screenshot explanations](Tests.md#screenshot-explanations)
- [Live demonstration guide](Demo/README.md)
- Replay inputs for [ticket assignment](Demo/fifo-assignment.txt) and the [sorted view](Demo/sorted-view.txt)

To replay the ticket assignment demo in PowerShell, build the executable and pipe the input file into a new session.

```powershell
Get-Content .\Demo\fifo-assignment.txt | .\HelpDesk.exe
```

## Team code for review

The original modules are linked below for each member's walkthrough. The corresponding sections in `PROJ_MAIN.CPP` are labeled by contributor.

| Member | Contribution | Original module |
| --- | --- | --- |
| Ali | Main menu and system integration | [Main Menu & System Integration.cpp](Main%20Menu%20%26%20System%20Integration.cpp) |
| Mariam | BST and ticket records | [TicketBST.cpp](TicketBST.cpp) |
| Mohannad | Queue and ticket assignment | [TicketQueue.cpp](TicketQueue.cpp) |
| Adam | Stack and ticket history | [HistoryStack.cpp](HistoryStack.cpp) |
| Malak | Linked list and technician management | [Technicians.cpp](Technicians.cpp) |
| Yehia | Bubble Sort, testing, and documentation | [Algorithms.cpp](Algorithms.cpp) |

The separate modules use the shared [HelpDesk.h](HelpDesk.h) interface.
