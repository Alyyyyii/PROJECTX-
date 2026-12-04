# Live demonstration

Build the executable from [the repository instructions](../README.md) and start a fresh instance before each scenario. The two scenarios below use the same inputs as the verified tests in [Tests.md](../Tests.md). The input files replay a scenario in PowerShell. During the live discussion, enter the choices on the team's laptop and explain the changes as they occur.

## Scenario 1 — FIFO assignment and busy-technician recovery

1. Use `10` to add Sam Taylor in Desktop Support. This creates technician `1`.
2. Use `1` twice. Create Zane Rider's Printer jam ticket in Hardware, then Amy Reed's No wireless connection ticket in Network. Option `9` shows `1001 -> 1002`.
3. Use `4` with technician `1`. Show ticket `1001` with `2` and technician `1` with `11`. The ticket is In Progress and the technician is Busy.
4. Try `4` with technician `1` again. Show the rejection, option `9` still listing `1002`, and option `18` with three history records.
5. Use `5` to resolve `1001`, then `11` to show the technician Available. Use `4` again with technician `1`. Show `1002` in progress, the empty queue under `9`, and the latest assignment under `15`.

[Replay input](fifo-assignment.txt) · [Recorded output](../Screenshots/01-fifo-assignment.png)

## Scenario 2 — Sorting without changing dispatch order

1. Start a fresh instance. Create Zane Rider's Printer jam ticket, Amy Reed's No wireless connection ticket, and Amy Reed's Password reset ticket. Use the categories Hardware, Network, and Access respectively.
2. Show options `9` and `7`. The queue and the BST's inorder view both show IDs `1001, 1002, 1003`.
3. Show option `17`. The display puts Amy's tickets `1002` and `1003` first, followed by Zane's `1001`. Explain that a tie in the requester name is resolved by the smaller ticket ID.
4. Repeat options `7` and `9` to show their original order. Explain that the sort rearranges a temporary copy of the tickets.

[Replay input](sorted-view.txt) · [Recorded output](../Screenshots/02-sorted-view.png)

## What each member should be ready to explain

| Topic | Explanation |
| --- | --- |
| Structure ownership | A BST node holds the full ticket, a queue node holds a waiting ID, a list node holds a technician, and a stack node holds a copy of an update. |
| Input and ticket states | Creation validates fields and creates an Open ticket. Assignment moves it to In Progress. Resolution frees the technician and marks the ticket Resolved. |
| Safe failure | An unavailable or missing technician leaves the front ticket and the history unchanged. Busy technicians cannot be deleted. |
| History | Peek reads the stack top. Pop removes that record, while the BST keeps the current ticket state. |
| Complexity | Enqueue scans waiting IDs for duplicates. Increasing ticket IDs can skew the BST. Bubble Sort has quadratic worst-case time. |
| Handoff | Bring the tested laptop and one printed copy of the exact PDF submitted online. Each member should know the integrated workflow and be able to locate their contributor section. |
