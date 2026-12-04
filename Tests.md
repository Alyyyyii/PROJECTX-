# IT Help Desk System — Test Cases and Results

Executed on December 4, 2026, using the [GitHub source revision da9949c](https://github.com/Alyyyyii/PROJECTX-/blob/da9949c503c95d0e3685a85650802e2ddf171125/PROJ_MAIN.CPP). The standalone C++ source compiled on Windows with GCC 16.2.0 using `-std=c++11 -Wall -Wextra -Wpedantic -Werror`. All 30 console scenarios exited successfully. The seven direct checks called the same source functions and passed.

Each arrow means the next input line in a fresh run. `EOF` means the input stream ended. The setup sequences below expand exactly where they appear in the test inputs.

| Setup | Input lines |
| --- | --- |
| ZANE | `1 → Zane Rider → Printer jam → Hardware` |
| AMY | `1 → Amy Reed → No wireless connection → Network` |
| AMY2 | `1 → Amy Reed → Password reset → Access` |
| TECH | `10 → Sam Taylor → Desktop Support` |
| EDIT | `3 → 1001 → Zane Rider → Printer jams when warming up → Hardware` |

## Menu options

| ID | Input in order | Expected result | Actual output observed | Outcome |
| --- | --- | --- | --- | --- |
| M00 | `0` | The application exits normally. | `Goodbye.` | Pass |
| M01 | `ZANE → 9 → 15 → 0` | Create ticket 1001, place it in the waiting queue, log creation. | `Created ticket 1001.`<br>`Waiting queue (1): 1001`<br>`Latest record: Ticket 1001 - Created` | Pass |
| M02 | `ZANE → 2 → 1001 → 0` | Find ticket 1001 with its name and Open status. | `Ticket ID   : 1001`<br>`User Name   : Zane Rider`<br>`Status      : Open` | Pass |
| M03 | `ZANE → EDIT → 2 → 1001 → 15 → 0` | Change only the descriptive fields of ticket 1001 and log the edit. | `Ticket edited.`<br>`Description : Printer jams when warming up`<br>`Status      : Open`<br>`Latest record: Ticket 1001 - Edited` | Pass |
| M04 | `ZANE → TECH → 4 → 1 → 2 → 1001 → 11 → 1 → 9 → 0` | Assign the front ticket and mark technician 1 busy. | `Next ticket assigned.`<br>`Status      : In Progress`<br>`Technician  : 1`<br>`Availability: Busy`<br>`Waiting queue is empty.` | Pass |
| M05 | `ZANE → TECH → 4 → 1 → 5 → 1001 → 2 → 1001 → 11 → 1 → 0` | Resolve the assigned ticket, keep its assigned ID, and free the technician. | `Ticket resolved.`<br>`Status      : Resolved`<br>`Technician  : 1`<br>`Availability: Available` | Pass |
| M06 | `ZANE → TECH → 4 → 1 → 5 → 1001 → 6 → 1001 → 2 → 1001 → 15 → 0` | Delete the resolved ticket from the BST and record the deletion. | `Ticket deleted.`<br>`Ticket not found.`<br>`Latest record: Ticket 1001 - Deleted` | Pass |
| M07 | `ZANE → AMY → 7 → 0` | Inorder traversal lists increasing ticket IDs. | `Ticket ID   : 1001`<br>`Ticket ID   : 1002` | Pass |
| M08 | `ZANE → AMY → 8 → 0` | Preorder traversal lists the root 1001 followed by its right child 1002. | `Ticket ID   : 1001`<br>`Ticket ID   : 1002` | Pass |
| M09 | `ZANE → AMY → 9 → 0` | Show both waiting IDs in insertion order. | `Waiting queue (2): 1001 -> 1002` | Pass |
| M10 | `TECH → 18 → 0` | Add technician 1 and increment the technician count once. | `Added technician 1.`<br>`Technicians: 1` | Pass |
| M11 | `TECH → 11 → 1 → 0` | Find the technician and show name, specialization, and availability. | `Technician ID: 1`<br>`Name: Sam Taylor`<br>`Specialization: Desktop Support`<br>`Availability: Available` | Pass |
| M12 | `TECH → 12 → 1 → 11 → 1 → 0` | Remove the available technician so search no longer finds the record. | `Technician deleted.`<br>`Technician not found.` | Pass |
| M13 | `TECH → 10 → Casey Jones → Network Support → 13 → 0` | Show both technicians in linked-list order. | `Technicians:`<br>`ID: 1`<br>`Name: Sam Taylor`<br>`ID: 2`<br>`Name: Casey Jones` | Pass |
| M14 | `ZANE → EDIT → 14 → 0` | Display both updates in newest-first order. | `===== Ticket History =====`<br>`Action: Edited`<br>`Action: Created` | Pass |
| M15 | `ZANE → 15 → 15 → 0` | Peeking twice gives the same record. | `Latest record: Ticket 1001 - Created`<br>`Latest record: Ticket 1001 - Created`<br>`Latest record: Ticket 1001 - Created` appeared 2 times. | Pass |
| M16 | `ZANE → 16 → 15 → 2 → 1001 → 0` | Pop removes the history entry. The ticket itself still exists. | `Removed record: Ticket 1001 - Created`<br>`History is empty.`<br>`Ticket ID   : 1001` | Pass |
| M17 | `ZANE → AMY → AMY2 → 17 → 0` | Sort by user name and then ticket ID for ties. | `Ticket ID   : 1002`<br>`User Name   : Amy Reed`<br>`Ticket ID   : 1003`<br>`User Name   : Amy Reed`<br>`Ticket ID   : 1001`<br>`User Name   : Zane Rider` | Pass |
| M18 | `ZANE → TECH → 18 → 0` | Return one ticket, one waiting ID, one technician, and one history entry. | `Tickets: 1`<br>`Waiting tickets: 1`<br>`Technicians: 1`<br>`History records: 1` | Pass |

## Integrated scenarios

| ID | Input in order | Expected result | Actual output observed | Outcome |
| --- | --- | --- | --- | --- |
| F01 | [Demo/fifo-assignment.txt](Demo/fifo-assignment.txt) | Assign in FIFO order. Reject the busy technician without changing the queue or history. Resolve 1001, free the technician, then assign 1002 successfully. | `Waiting queue (2): 1001 -> 1002`<br>`Next ticket assigned.`<br>`Ticket ID   : 1001`<br>`Status      : In Progress`<br>`Availability: Busy`<br>`Assignment requires a waiting ticket and an available technician.`<br>`Waiting queue (1): 1002`<br>`Tickets: 2`<br>`Waiting tickets: 1`<br>`Technicians: 1`<br>`History records: 3`<br>`Ticket resolved.`<br>`Availability: Available`<br>`Next ticket assigned.`<br>`Ticket ID   : 1002`<br>`Status      : In Progress`<br>`Waiting queue is empty.`<br>`Latest record: Ticket 1002 - Assigned to technician 1`<br>`Tickets: 2`<br>`Waiting tickets: 0`<br>`Technicians: 1`<br>`History records: 5` | Pass |
| F02 | [Demo/sorted-view.txt](Demo/sorted-view.txt) | Display tickets by name and ID without reordering the source BST or waiting queue. | `Waiting queue (3): 1001 -> 1002 -> 1003`<br>`Ticket ID   : 1001`<br>`Ticket ID   : 1002`<br>`Ticket ID   : 1003`<br>`Ticket ID   : 1002`<br>`User Name   : Amy Reed`<br>`Ticket ID   : 1003`<br>`User Name   : Amy Reed`<br>`Ticket ID   : 1001`<br>`User Name   : Zane Rider`<br>`Ticket ID   : 1001`<br>`Ticket ID   : 1002`<br>`Ticket ID   : 1003`<br>`Waiting queue (3): 1001 -> 1002 -> 1003`<br>`Tickets: 3`<br>`Waiting tickets: 3`<br>`Technicians: 0`<br>`History records: 3` | Pass |
| F03 | `abc → 2.5 → 9 → TECH → ZANE → EDIT → 4 → 1 → 5 → 1001 → 6 → 1001 → 14 → 15 → 16 → 15 → 18 → 0` | Recover from malformed inputs, then show the newest-first history of the ticket lifecycle. Peek leaves the newest entry, pop removes it, and the next peek shows the prior record. | `Enter a whole number from 0 to 18.`<br>`Enter a whole number from 0 to 18.`<br>`Waiting queue is empty.`<br>`Ticket deleted.`<br>`Action: Deleted`<br>`Action: Resolved`<br>`Action: Assigned to technician 1`<br>`Action: Edited`<br>`Action: Created`<br>`Latest record: Ticket 1001 - Deleted`<br>`Removed record: Ticket 1001 - Deleted`<br>`Latest record: Ticket 1001 - Resolved`<br>`Tickets: 0`<br>`Waiting tickets: 0`<br>`Technicians: 1`<br>`History records: 4`<br>`Enter a whole number from 0 to 18.` appeared 2 times. | Pass |

The PNGs show selected lines captured from the running application with redirected input. Repeated menu output and other lines outside each scenario's focus are omitted.

- [FIFO, busy technician, and reassignment](Screenshots/01-fifo-assignment.png)
- [Sorted display and preserved queue order](Screenshots/02-sorted-view.png)
- [Invalid input recovery and LIFO history](Screenshots/03-history-validation.png)

## Edge cases

| ID | Input in order | Expected result | Actual output observed | Outcome |
| --- | --- | --- | --- | --- |
| E01 | `abc → 1x → 2.5 → -1 → 19 → 2147483648 → 18 → 0` | Reject six malformed, out-of-range, or overflowing choices, then recover. | `Enter a whole number from 0 to 18.`<br>`Tickets: 0`<br>`Waiting tickets: 0`<br>`Technicians: 0`<br>`History records: 0`<br>`Enter a whole number from 0 to 18.` appeared 6 times. | Pass |
| E02 | `2 → 0 → abc → 1 2 → 2147483648 → 999 → 0` | Reject four invalid IDs, accept valid missing ID 999, and report no ticket. | `Enter a whole number from 1 to 2147483647.`<br>`Ticket not found.`<br>`Enter a whole number from 1 to 2147483647.` appeared 4 times. | Pass |
| E03 | `1 → two spaces → ␠␠Zane Rider␠␠ → tab → Paper feed has jammed → Hardware → 2 → 1001 → 0` | Reject blank fields, preserve a name with surrounding spaces and a multiword description. | `Enter a non-blank value.`<br>`Enter a non-blank value.`<br>`Created ticket 1001.`<br>`User Name   :   Zane Rider  `<br>`Description : Paper feed has jammed`<br>`Enter a non-blank value.` appeared 2 times. | Pass |
| E04 | `7 → 8 → 9 → 13 → 14 → 15 → 16 → 17 → 18 → 0` | All empty displays and history operations are safe; counts stay zero. | `No tickets to display.`<br>`No tickets to display.`<br>`Waiting queue is empty.`<br>`No technicians found.`<br>`History is empty.`<br>`History is empty.`<br>`History is empty.`<br>`Tickets: 0`<br>`Waiting tickets: 0`<br>`Technicians: 0`<br>`History records: 0` | Pass |
| E05 | `ZANE → 4 → 99 → 5 → 1001 → 6 → 1001 → 12 → 99 → 18 → 0` | Reject assignment to missing technician, resolution/deletion of Open ticket, and missing technician deletion. Leave queue and history counts unchanged. | `Assignment requires a waiting ticket and an available technician.`<br>`Resolution requires an in-progress ticket with a busy technician.`<br>`Deletion requires a resolved ticket.`<br>`Deletion requires an available technician.`<br>`Tickets: 1`<br>`Waiting tickets: 1`<br>`Technicians: 0`<br>`History records: 1` | Pass |
| E06 | `ZANE → TECH → 4 → 1 → EDIT → 12 → 1 → 18 → 0` | Reject edit after assignment and deletion of a busy technician. Leave counts unchanged. | `Edit requires an existing open ticket.`<br>`Deletion requires an available technician.`<br>`Tickets: 1`<br>`Waiting tickets: 0`<br>`Technicians: 1`<br>`History records: 2` | Pass |
| E07 | `1 → Only One Field → EOF` | Exit successfully before any incomplete ticket is created. | `Description: Goodbye.`<br>`Created ticket` did not appear. | Pass |
| E08 | `ZANE → 3 → 1001 → Only Changed Name → EOF` | Exit successfully without editing when input ends part-way through the edit. | `Created ticket 1001.`<br>`Description: Goodbye.`<br>`Ticket edited.` did not appear. | Pass |

## Direct data-structure checks

| ID | Input | Expected result | Actual result | Outcome |
| --- | --- | --- | --- | --- |
| D01 | Insert IDs 20, 10, 30, 25, 35, then duplicate 20 and invalid 0. | Keep five records and preserve the original root data. | BST rejects duplicate and invalid IDs, keeping five records. | Pass |
| D02 | Delete root 20 with two children, delete absent 20 again, copy with capacity 2 and 0. | Copy the whole successor record, reduce count once, and respect array capacity. | Two-child root replaced by full ticket 25, count 4. Capacity-2 copy returned IDs 10 and 25. | Pass |
| D03 | Peek/dequeue empty queue, enqueue 5, 5, 0, dequeue 5, enqueue 8. | Keep the out value on empty failure. Ignore duplicates and invalid IDs. Reset and reuse front/rear. | Queue ignores duplicate and invalid IDs, preserves empty outputs, resets and reuses front/rear. | Pass |
| D04 | Add technicians 1 and 2, try duplicate ID and blank name, mark 1 busy, try removal, free and remove 1. | Reject invalid additions and busy removal. The second technician remains after removing the head. | Technician list rejects duplicate/blank records and busy deletion. Head deletion retains technician 2. | Pass |
| D05 | Try empty peek/pop. Push record 5 then 8, peek, pop, and peek again. | Keep output unchanged on empty operations. Peek does not remove. Pop gives LIFO order. | Empty history leaves outputs untouched. Peek and pop returned ID 8 before ID 5. | Pass |
| D06 | Sort Zane (ID 3), Amy (ID 2), Amy (ID 1). | Show IDs 1, 2, 3 by name then ID. | Bubble sort returned ID order 1, 2, 3 after sorting Amy (tie by ID), Amy, Zane. | Pass |
| D07 | Call all four clear functions with populated structures. | Set every head/top/front/rear/root pointer to null and every count to zero. | All four clear operations reset pointers and counts. | Pass |

## Replay the two demonstration scripts

After building `HelpDesk.exe`, run one scenario per fresh process from the repository folder.

```powershell
Get-Content .\Demo\fifo-assignment.txt | .\HelpDesk.exe
Get-Content .\Demo\sorted-view.txt | .\HelpDesk.exe
```
