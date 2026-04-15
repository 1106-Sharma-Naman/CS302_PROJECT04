# Project 4: OS Priority Scheduler
**Author:** Naman Sharma
**Course:** CS 302 — Data Structures
**Date:** Spring 2026

---

## Item Types

| Type | Domain | Priority Scale |
|------|--------|----------------|
| `Process` | CPU scheduler | 1 = background task, 10 = kernel/interrupt-level urgency |
| `NetworkPacket` | Router queue | 1 = background traffic, 10 = real-time critical signal |
| `PrintJob` | Print spooler | 1 = bulk/low-urgency job, 10 = deadline-critical document |

---

## Build Instructions

```bash
make        # Build the executable
make run    # Build and run
make clean  # Remove compiled files
```

---

## Sample Output

```
============================================
  SECTION A: Process Priority Queue
============================================

--- A1. Initial State ---
isEmpty(): true
getSize(): 0

--- A2. Adding 5 Items ---
Added: [Process] id=1 name=kernel_init priority=9
Added: [Process] id=2 name=user_shell priority=5
Added: [Process] id=3 name=disk_sync priority=3
Added: [Process] id=4 name=net_handler priority=7
Added: [Process] id=5 name=garbage_collect priority=1
getSize(): 5

--- A3. Peek — Highest Priority Item ---
peek(): [Process] id=1 name=kernel_init priority=9

--- A4. Remove 2 Items (should be highest-priority first) ---
Removing: [Process] id=1 name=kernel_init priority=9
Removing: [Process] id=4 name=net_handler priority=7
getSize(): 3
```

---

## Known Issues

Everything works correctly. All three item types (Process, NetworkPacket, PrintJob) pass the full priority queue demo and heapSort demo with items emerging in correct priority order.
