# CS 302 – Project 4
## OS Priority Scheduler (Heap & Priority Queue)

**Assigned:** Tuesday, April 1
**Due:** Thursday, April 17

---

## Overview

In this project, you will design and implement an **OS Priority Scheduler**: a system that manages queued tasks and always processes the highest-priority task first.

The focus of this project is on the **heap data structure** and its role as the engine behind an efficient priority queue. You will:

- Implement a templated max-heap backed by an array (`ArrayMaxHeap<T>`)
- Implement a priority queue that uses your heap internally (`PriorityQueue<T>`)
- Implement a standalone heap sort function (`heapSort<T>()`)
- Demonstrate that your generic implementation works correctly across **three different item types**
- Build and compile your project using a **Makefile**

---

## How This Builds on Previous Projects

### From Projects 1–3

The structural expectations you have built up over the semester continue here:

- Multi-file C++ with `.h` and `.cpp` separation
- Interface-driven design
- Makefile builds
- Coding standards

### From Project 2

Project 2 introduced a key idea: ordering policy determines which item is served next. In Project 2, ordering was based on **arrival time** — FIFO or LIFO.

Project 4 asks a different question:

> What if the *most important* item should be served first, regardless of when it arrived?

Same concept of a managed queue. Fundamentally different ordering criterion. The difference is in the structure, not the theme.

### From Project 3

Project 3 introduced the `Comparable<T>` interface and the has-a composition pattern. Both return here:

- Your item types must satisfy `Comparable<T>` (same interface, provided again)
- Your `PriorityQueue<T>` **has-a** `ArrayMaxHeap<T>` — it does not inherit from it

The key new idea in Project 4 is the **heap invariant**: a partial ordering property that is cheaper to maintain than full sort order, and sufficient to guarantee O(1) access to the maximum item.

---

## Conceptual Grounding

A **max-heap** is a complete binary tree in which every node's value is greater than or equal to its children's values. This guarantees:

- The maximum item is always at the root — O(1) access
- Insert maintains the heap property by trickling up — O(log n)
- Remove replaces the root with the last item and trickles down — O(log n)

Because a heap is always **complete**, it maps cleanly onto a zero-indexed array with no wasted space and no pointers:

- Node at index `i` has its left child at `2i + 1`, right child at `2i + 2`
- Node at index `i` has its parent at `(i - 1) / 2`

Your `ArrayMaxHeap<T>` uses this array representation directly. There are no nodes, no pointers, no dynamic allocation beyond the array itself.

---

## Item Types

**`Process` is provided** as a partially implemented example. You will complete its implementation, then **choose two more** from the remaining four types:

| Type | Domain | What priority represents |
|------|--------|--------------------------|
| `Process` | CPU scheduler | Urgency level of the process *(provided)* |
| `NetworkPacket` | Router queue | Quality of Service (QoS) class |
| `DiskRequest` | I/O scheduler | Urgency of the disk access request |
| `Interrupt` | Hardware interrupt handler | Interrupt priority level |
| `PrintJob` | Print spooler | Job priority or deadline urgency |

`Process` is scaffolded for you in `include/Process.h` and `src/Process.cpp` — the class is declared, constructors and accessors are implemented, and the operators are left as TODOs. Use it as a pattern when building your two additional types.

You must choose your two additional types and document your priority definitions before writing any code.

### Item Type Requirements

Each item type you implement must:

1. Contain exactly these three private fields with these names and types:
   - `string name_` — a descriptive name for the item
   - `int id_` — a unique numeric identifier
   - `int priority_` — the numeric priority value (higher = more urgent)

2. Inherit from `Comparable<YourType>` and implement:
   - `operator<` — compare by `priority_`. The heap uses this operator to order items: if `a < b`, then `b` has higher priority and should be closer to the root.
   - `operator==` — compare by `priority_`. Required by the `Comparable<T>` interface for completeness, even though the heap and priority queue do not use it directly. This is priority-equality, not identity: two items with the same priority are considered equal even if their other fields differ.

3. Implement `operator<<` for display output

4. Provide a default constructor that initializes all fields to default values — C++ requires this whenever an array of objects is created, which both the heap and heapSort rely on (see `Process` for the pattern)

5. Document in `Design_Decisions.md` what the priority scale means for that type — what does priority 1 represent? What does priority 10 represent?

---

## Architecture

```
Comparable<T>                   (provided — do not modify)
      |
      └── YourItemType          (Process provided; you implement two more)

HeapInterface<T>                (provided — do not modify)
      |
      └── ArrayMaxHeap<T>       (you implement)

PriorityQueueInterface<T>       (provided — do not modify)
      |
      └── PriorityQueue<T>      (you implement)
               |
               has-a ArrayMaxHeap<T>

heapSort<T>(T[], int)           (you implement — standalone template function)
```

`PriorityQueue<T>` is a thin wrapper. Every method is one line that calls the corresponding method on its internal `ArrayMaxHeap<T>`. If that pattern sounds familiar, it should — it is the same relationship `MusicLibrary` had with `BST<Song>` in Project 3.

---

## The Provided Interfaces

### `HeapInterface<T>`

Modeled directly on the textbook's `HeapInterface` (Chapter 17, Listing 17-1).

```cpp
template<class T>
class HeapInterface
{
public:
    virtual ~HeapInterface() {}

    /** Returns true if the heap contains no items. */
    virtual bool isEmpty() const = 0;

    /** Returns the number of items in the heap. */
    virtual int getNumberOfNodes() const = 0;

    /** Returns the height of the heap. */
    virtual int getHeight() const = 0;

    /** Returns the item at the root (the maximum item).
        @pre The heap is not empty. */
    virtual T peekTop() const = 0;

    /** Inserts a new item into the heap.
        @return True if successful, false otherwise. */
    virtual bool add(const T& newData) = 0;

    /** Removes the root item from the heap.
        @return True if successful, false otherwise. */
    virtual bool remove() = 0;

    /** Removes all items from the heap. */
    virtual void clear() = 0;
};
```

### `PriorityQueueInterface<T>`

```cpp
template<class T>
class PriorityQueueInterface
{
public:
    virtual ~PriorityQueueInterface() {}

    /** Returns true if the priority queue contains no items. */
    virtual bool isEmpty() const = 0;

    /** Adds a new item to the priority queue.
        @return True if successful, false otherwise. */
    virtual bool add(const T& newEntry) = 0;

    /** Removes the highest-priority item.
        @return True if successful, false otherwise. */
    virtual bool remove() = 0;

    /** Returns the highest-priority item without removing it.
        @pre The priority queue is not empty. */
    virtual T peek() const = 0;
};
```

---

## `ArrayMaxHeap<T>`

This is the core of the project. `ArrayMaxHeap<T>` inherits from `HeapInterface<T>` and must implement all seven interface methods.

The scaffold in `ArrayMaxHeap.h` provides:
- The class declaration with `items_`, `itemCount_`, and `maxCapacity_`

You must fill in the TODOs for the constructor, destructor, `heapRebuild()`, and all interface methods.

### Key Operations

**`add(newData)`** — Insert at the next available position (end of the array) and trickle up until the heap property is restored. Trickle-up is implemented inline in `add()` — there is no separate `trickleUp()` function. The loop compares the new item with its parent at `(i-1)/2` and swaps while the parent is less than the child.

**`remove()`** — Replace the root with the last item, decrement the count, and trickle down until the heap property is restored.

**`peekTop()`** — Return `items_[0]`. Throw `EmptyHeapException` if the heap is empty.

**`getHeight()`** — Return the height of the heap. An empty heap has height 0. A heap with one node has height 1. In general, height = floor(log2(n)) + 1 for n > 0.

**`heapRebuild(index)`** — Protected helper that delegates to the standalone `trickleDown()` function in `heapSort.h`. The scaffold provides the signature and a TODO — your implementation should be a single line that calls `trickleDown()` with the right arguments. The `remove()` method calls `heapRebuild(0)` to restore the heap property after replacing the root.

### Template Implementation Note

Because `ArrayMaxHeap<T>`, `PriorityQueue<T>`, and `heapSort<T>()` are all templates, their implementations must be visible to the compiler at the point of use. The scaffolds place all template code in `.h` files (header-only). This is already set up for you — just fill in the TODOs in the existing `.h` files.

---

## `PriorityQueue<T>`

The scaffold in `PriorityQueue.h` provides the class declaration with a private `ArrayMaxHeap<T> heap_` member and the constructor. You must fill in the TODOs.

Every method is a one-liner that forwards the call to `heap_`. `peek()` calls `heap_.peekTop()` and catches any `EmptyHeapException`, re-throwing it with a message that says "priority queue" instead of "heap" (same exception type, different message string).

`getSize()` returns `heap_.getNumberOfNodes()`. This is not part of `PriorityQueueInterface` but is needed by the driver to display the queue's count during testing.

---

## `heapSort<T>()`

Implement a standalone template function with this signature:

```cpp
template<class T>
void heapSort(T arr[], int size);
```

Heap sort works in two phases:
1. **Build phase** — transform the array into a max-heap by calling `trickleDown` on each non-leaf node, starting from the last parent index (`size/2 - 1`) down to index 0
2. **Sort phase** — repeatedly swap the root (maximum) with the last unsorted element and rebuild the heap on the shrinking unsorted portion

The result is the array sorted in ascending order.

The scaffold in `heapSort.h` provides two function signatures:

- **`trickleDown(arr, index, size)`** — the standalone helper that restores the heap property on a plain array. This is the same algorithm that `ArrayMaxHeap::heapRebuild()` delegates to. You implement it once here, and both `heapSort` and `ArrayMaxHeap` use it.
- **`heapSort(arr, size)`** — calls `trickleDown` in both phases.

Use `operator<` to compare items. Since `operator<` gives you "less than," the max-heap trickle-down should swap a parent with its larger child when the parent is less than that child (i.e., `parent < child` is true).

---

## Required Driver Sequence

The driver will exercise each of your three item types using the **same sequence**. For each type:

```
Section header — clearly identify which item type is being tested

--- Priority Queue Demo ---
1. Create a PriorityQueue with a capacity of 10
2. Add 5 items with distinct priority values
3. peek() — print the result and confirm it is the highest-priority item
4. remove() twice — print what was removed each time; confirm priority order
5. Add 3 more items — at least one must have a higher priority than the current top
6. peek() — confirm the new highest-priority item is now at the top
7. remove() all remaining items — print each one; confirm they emerge in priority order

--- Heap Sort Demo ---
8. Declare a plain array of 6 items of this type (different from the queue items)
9. Print the array in its original unsorted order
10. Call heapSort() on the array
11. Print the array in its sorted order — confirm ascending priority order
```

The driver is scaffolded and provided — follow the step labels in `driver.cpp` (A1–A8, B1–B8, C1–C8), which break this sequence into labeled sections. You fill in the items and confirm the output is correct.

### Example Output (Section A, steps A1–A3)

Your output format should look similar to this:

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
```

Your item names, IDs, and priorities will differ — this just shows the expected format and labeling.

---

## Directory Structure

```
project_04/
├── include/
│   ├── Comparable.h               (provided — do not modify)
│   ├── HeapInterface.h            (provided — do not modify)
│   ├── PriorityQueueInterface.h   (provided — do not modify)
│   ├── EmptyHeapException.h     (provided — do not modify)
│   ├── ArrayMaxHeap.h             (provided scaffold — fill in TODOs)
│   ├── PriorityQueue.h            (provided scaffold — fill in TODOs)
│   ├── heapSort.h                 (provided scaffold — fill in TODOs)
│   ├── Process.h                  (provided — do not modify)
│   └── [YourTwoItemTypes].h       (you implement — two files)
├── src/
│   ├── driver.cpp                 (provided scaffold — fill in TODOs)
│   ├── Process.cpp                (provided scaffold — fill in TODOs)
│   └── [YourTwoItemTypes].cpp     (you implement — two files)
├── build/
├── Makefile
├── ADT_Design.md
├── Design_Decisions.md
└── README.md
```

---

## Files and Build Requirements

**Provided to you** (do not modify interfaces):
- `include/Comparable.h` — template interface requiring `operator<` and `operator==`
- `include/HeapInterface.h` — pure abstract heap interface (Chapter 17, Listing 17-1)
- `include/PriorityQueueInterface.h` — pure abstract priority queue interface
- `include/EmptyHeapException.h` — exception thrown by `peekTop()` on an empty heap
- `coding_standards.md`
- `project_04_rubric.md`

**Provided as scaffolds** (fill in the TODOs):
- `include/ArrayMaxHeap.h` — templated max-heap (structure provided; constructor, destructor, `heapRebuild`, and methods are TODOs)
- `include/PriorityQueue.h` — priority queue wrapper (structure provided, methods are TODOs)
- `include/heapSort.h` — `trickleDown()` and `heapSort()` (signatures provided, bodies are TODOs)
- `include/Process.h` / `src/Process.cpp` — example item type (declared and partially implemented, operators are TODOs)
- `src/driver.cpp` — test driver (Section A scaffolded for Process, Sections B and C are TODOs)
- `Makefile` — builds Process by default; uncomment your two additional types
- `README.md` — fill in project title, author, item types, sample output, and known issues
- `ADT_Design.md` — section headers provided, fill in content
- `Design_Decisions.md` — section headers provided, fill in content

**You must create:**
- `include/[TypeB].h`, `src/[TypeB].cpp` — your first chosen item type
- `include/[TypeC].h`, `src/[TypeC].cpp` — your second chosen item type

### Build Requirements

```bash
make        # Builds the executable
make clean  # Removes build artifacts
make run    # Builds and runs the program
```

Compiler flags must include:

```bash
-std=c++17 -Wall -Wextra -pedantic
```

---

## Written Documentation

### `ADT_Design.md`

Write this before you write any code. It must include:

1. **Purpose** — what problem the priority queue and heap solve, and why a sorted list is insufficient
2. **Logical data model** — describe the heap abstractly; no mention of arrays, indices, or memory
3. **Operations** — document the behavior and preconditions of `add`, `remove`, `peekTop`, `isEmpty`
4. **Heap invariant** — state the max-heap property explicitly and explain how `add` and `remove` maintain it

### `Design_Decisions.md`

1. **Item type choices** — which two additional types you chose (beyond Process) and why
2. **Priority scale for each type** — for all three types (including Process), what does each priority value mean in that domain? What is low priority? What is high priority?
3. **`operator<` rationale** — explain once how `operator<` enables max-heap ordering and why comparing by `priority_` is sufficient
4. **`trickleDown` design** — explain why the trickle-down algorithm is a standalone free function shared by both `heapRebuild` and `heapSort`, and what would go wrong if it were duplicated
5. **Edge cases** — how your implementation handles an empty heap, a full heap, and duplicate priorities

### `README.md`

1. **Project title and author** — your name, the course, and the project number
2. **Build instructions** — how to compile and run the program (`make`, `make run`, `make clean`)
3. **Item types chosen** — list all three types (Process + your two) with a one-sentence description of each
4. **Sample output** — paste a representative snippet of your program's output (does not need to be complete — just enough to show it works)
5. **Known issues** — anything that doesn't work or that you would improve given more time. If everything works, say so.

---

## Correctness Checklist (Required)

The following must be demonstrated with clearly labeled output for **each of your three item types**:

- [ ] Add 5 items; `peek()` returns the highest-priority item
- [ ] `remove()` twice; items emerge in correct priority order
- [ ] Add 3 more items including one with higher priority than the current top; `peek()` returns the new top
- [ ] Remove all remaining items; confirm full priority order
- [ ] `heapSort()` on a plain array produces correct ascending order
- [ ] `isEmpty()` returns true on an empty queue
- [ ] `getSize()` reflects correct count after operations

---

## Coding Standards

The CS 302 Coding Standards apply to this project in full. See `coding_standards.md`.

---

## File Submission Instructions

Submit **one ZIP file** named exactly:

```
project_04_lastname.zip
```

Include:
- `include/` directory with all `.h` files
- `src/` directory with all `.cpp` files
- `Makefile`
- `ADT_Design.md`
- `Design_Decisions.md`
- `README.md`

Do **not** include the `build/` directory, compiled files, or IDE artifacts.

Before submitting:
1. Run `make clean`
2. Verify `make` builds successfully
3. Verify the program runs correctly and output is clearly labeled

---

## Recommended Implementation Order

Do not try to build everything at once. Work through these steps in order, testing as you go:

1. **Complete `Process`** — implement `operator<`, `operator==`, and `operator<<` in `Process.cpp`. You need a working item type before you can test anything else.
2. **`ArrayMaxHeap::add()` and `peekTop()`** — implement the constructor, `add` (with trickle-up), `peekTop`, `isEmpty`, and `getNumberOfNodes`. Test by adding a few Process items and peeking.
3. **`trickleDown()` in `heapSort.h`** — implement the standalone trickle-down function. You need this before `remove` will work.
4. **`ArrayMaxHeap::remove()`** — implement `remove`, which calls `heapRebuild(0)`. Test by adding items, removing them, and confirming they come out in priority order.
5. **`PriorityQueue`** — fill in the one-liner forwarding methods. Test Section A of the driver.
6. **`heapSort()`** — implement both phases. Test the A8 heapSort demo.
7. **Two additional item types** — build them following the Process pattern, then fill in Sections B and C of the driver.
8. **Written documentation** — complete `ADT_Design.md`, `Design_Decisions.md`, and `README.md`.

---

## Final Notes

This project emphasizes **invariant maintenance and generic design**.

The heap property is your responsibility to uphold on every `add` and every `remove`. The three-queue demo exists specifically to prove your implementation is generic — if you hard-code anything type-specific in `ArrayMaxHeap`, at least two of your queues will break.

Ask questions on Canvas — post publicly so everyone benefits.

Go Team.
