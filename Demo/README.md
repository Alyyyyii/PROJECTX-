# Live demonstration

Build the executable from [the repository instructions](../README.md#build-and-run). Start a fresh instance for each scenario. Enter each item separated by `→` on its own line, then pause at the listed screen output to explain what changed. Both walkthroughs use the replay inputs and captured output documented in the [screenshot explanations](../Tests.md#screenshot-explanations).

## Scenario 1 — FIFO assignment and busy-technician recovery

| Step | Enter | What to show |
| --- | --- | --- |
| 1 | `10 → Mohanad → Printer support` | The program adds Mohanad as technician `1`. |
| 2 | `1 → Mariam → Printer is not printing → Printer` | The program creates Mariam's ticket `1001`. |
| 3 | `1 → Adam → No internet connection → Internet`, then `9` | Adam gets ticket `1002`. The queue shows `1001 -> 1002`, with the oldest ticket first. |
| 4 | `4 → 1`, then `2 → 1001`, then `11 → 1` | Ticket `1001` is `In Progress` with technician `1`. Mohanad is `Busy`. |
| 5 | `4 → 1`, then `9`, then `18` | The second assignment is rejected. Ticket `1002` stays in the queue and the history count stays at `3`. |
| 6 | `5 → 1001`, then `11 → 1` | The first ticket is resolved and Mohanad is `Available` again. |
| 7 | `4 → 1`, then `2 → 1002`, `9`, `15`, `18` | Ticket `1002` is now `In Progress` with technician `1`. The queue is empty and the latest history record is the assignment of `1002`. The history count is `5`. |
| 8 | `0` | The session ends with `Goodbye.` |

[Replay input](fifo-assignment.txt) · [Recorded output](../Screenshots/01-fifo-assignment.png)

## Scenario 2 — Sorting without changing dispatch order

| Step | Enter | What to show |
| --- | --- | --- |
| 1 | `1 → Mariam → Printer is not printing → Printer` | Mariam gets ticket `1001`. |
| 2 | `1 → Adam → No internet connection → Internet` | Adam gets ticket `1002`. |
| 3 | `1 → Adam → Forgot my password → Account` | Adam's second ticket gets ID `1003`. |
| 4 | `9`, then `7` | The waiting queue and the BST's inorder view both show IDs `1001, 1002, 1003`. |
| 5 | `17` | The sorted view shows Adam's `1002` and `1003`, then Mariam's `1001`. Adam's two tickets are ordered by ticket ID. |
| 6 | `7`, then `9`, then `18` | The BST and queue still show `1001, 1002, 1003`. All three tickets are waiting. The sorted view used a temporary copy of the tickets. |
| 7 | `0` | The session ends with `Goodbye.` |

[Replay input](sorted-view.txt) · [Recorded output](../Screenshots/02-sorted-view.png)

## Replay in PowerShell

After building `HelpDesk.exe`, open PowerShell in the repository folder. Each command runs a fresh instance.

```powershell
Get-Content .\Demo\fifo-assignment.txt | .\HelpDesk.exe
Get-Content .\Demo\sorted-view.txt | .\HelpDesk.exe
```

## What each member should be ready to explain

| Topic | Explanation |
| --- | --- |
| Structure ownership | A BST node holds the full ticket, a queue node holds a waiting ID, a list node holds a technician, and a stack node holds a copy of an update. |
| Input and ticket states | Creation validates fields and creates an Open ticket. Assignment moves it to In Progress. Resolution frees the technician and marks the ticket Resolved. |
| Safe failure | An unavailable or missing technician leaves the front ticket and the history unchanged. Busy technicians cannot be deleted. |
| History | Peek reads the stack top. Pop removes that record, while the BST keeps the current ticket state. |
| Complexity | Enqueue scans waiting IDs for duplicates. Increasing ticket IDs can skew the BST. Bubble Sort has quadratic worst-case time. |
| Handoff | Bring the tested laptop and one printed copy of the exact PDF submitted online. Each member should know the integrated workflow and be able to locate their contributor section. |
