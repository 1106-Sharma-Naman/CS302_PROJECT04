# Project 4 Rubric: OS Priority Scheduler (Heap & Priority Queue)
**Total: 100 points**

| Section | Points |
|---------|-------:|
| [1. Project Structure & Build](#1-project-structure--build-10-points) | 10 |
| [2. Item Types](#2-item-types-15-points--5-pts-each) | 15 |
| [3. `ArrayMaxHeap<T>`](#3-arraymaxheapt-30-points) | 30 |
| [4. `PriorityQueue<T>`](#4-priorityqueuet-5-points) | 5 |
| [5. `heapSort<T>()`](#5-heapsortt-10-points) | 10 |
| [6. Driver & Correctness Checklist](#6-driver--correctness-checklist-5-points) | 5 |
| [7. Memory Management](#7-memory-management-5-points) | 5 |
| [8. ADT Design Document](#8-adt-design-document-5-points) | 5 |
| [9. Coding Standards](#9-coding-standards-10-points) | 10 |
| [10. Design Decisions & Submission](#10-design-decisions--submission-5-points) | 5 |
| **Total** | **100** |

---

## 1. Project Structure & Build (10 points)

**Makefile (4 pts)**
- Builds successfully using `make`
- Uses required flags (`-std=c++17 -Wall -Wextra -pedantic`)
- `make clean` removes all generated files including `.o` files
- `make run` builds and runs the program

**Directory Structure (3 pts)**
- All `.h` files in `include/`
- All `.cpp` files in `src/`
- All compiled `.o` files and the executable output to `build/` (not to project root or `src/`)

**File Organization (3 pts)**
- Proper `.h` / `.cpp` separation for all three item type classes
- `ArrayMaxHeap.h` contains the complete template (declaration and definition)
- `PriorityQueue.h` contains the complete template (declaration and definition)
- `heapSort.h` contains the complete template function
- `PriorityQueue<T>` has-a `ArrayMaxHeap<T>` (composition, not inheritance)
- Interface files (`HeapInterface.h`, `PriorityQueueInterface.h`, `Comparable.h`, `EmptyHeapException.h`) included unmodified

---

## 2. Item Types (15 points — 5 pts each)

Three item types required (Process is provided as a scaffold; you choose two more). Each must:

- Contain private fields `name_` (string), `id_` (int), and `priority_` (int) with exactly those names **(1 pt)**
- Inherit from `Comparable<T>` and implement `operator<` and `operator==` comparing by `priority_` (if `a < b`, then `b` has higher priority) **(2 pts)**
- Implement `operator<<` for display **(1 pt)**
- Have all accessors marked `const` **(1 pt)**

All three item types are evaluated independently. A missing type earns 0 pts for that section.

---

## 3. `ArrayMaxHeap<T>` (30 points)

This is the core of the project.

**Template Integrity (2 pts)**
- `ArrayMaxHeap<T>` compiles and works correctly for all three item types — no hardcoded item type anywhere **(2 pts)**

**`add()` — Insert & Trickle Up (10 pts)**
- New item placed at the next available index **(2 pts)**
- Trickle-up loop correctly restores the heap property by comparing with parent **(6 pts)**
- Returns `false` (or handles gracefully) when heap is at capacity **(2 pts)**

**`remove()` — Remove Root & Trickle Down (10 pts)**
- Root replaced with last item; `itemCount_` decremented **(3 pts)**
- Calls `heapRebuild(0)`, which delegates to `trickleDown()` — heap property correctly restored **(5 pts)**
- Returns `false` gracefully on an empty heap **(2 pts)**

**Remaining Interface Methods (8 pts)**
- `peekTop()` returns `items_[0]`; throws `EmptyHeapException` if empty **(2 pts)**
- `isEmpty()` returns correct result **(1 pt)**
- `getNumberOfNodes()` returns correct count **(1 pt)**
- `getHeight()` returns 0 for empty, floor(log2(n))+1 for n > 0 **(2 pts)**
- `clear()` resets the heap **(2 pts)**

---

## 4. `PriorityQueue<T>` (5 points)

**Interface Conformance (2 pts)**
- Inherits from `PriorityQueueInterface<T>` with correct syntax **(1 pt)**
- Has-a `ArrayMaxHeap<T>` as a private member (composition) **(1 pt)**

**Method Implementation (2 pts)**
- `add()`, `remove()`, `isEmpty()`, `getSize()` each forward correctly to heap **(1 pt)**
- `peek()` calls `heap_.peekTop()` and catches `EmptyHeapException`, re-throwing with a priority-queue-specific message string (same exception type) **(1 pt)**

**Constructor (1 pt)**
- Constructor accepts a capacity parameter and passes it through to `ArrayMaxHeap<T>` **(1 pt)**

---

## 5. `heapSort<T>()` (10 points)

- **`trickleDown()` (4 pts):** standalone free function correctly restores the max-heap property for a semiheap — identifies larger child, swaps when `parent < child`, recurses or loops until heap property holds **(4 pts)**
- **Build phase (3 pts):** correctly transforms the input array into a max-heap by calling `trickleDown` from index `n/2 - 1` down to `0` **(3 pts)**
- **Sort phase (3 pts):** repeatedly swaps root with last unsorted element and calls `trickleDown` on the shrinking range **(3 pts)**

Partial credit awarded per component. Each part is graded independently — a correct `trickleDown` earns its 4 pts even if the sort phases are broken.

---

## 6. Driver & Correctness Checklist (5 points)

The following sequence must be demonstrated with clearly labeled output for **each of the three item types** (5 pts total across all checks and types).

- [ ] Add 5 items; `peek()` returns the highest-priority item
- [ ] `remove()` twice; items emerge in correct priority order
- [ ] Add 3 more items, at least one with higher priority than current top
- [ ] `peek()` confirms new highest-priority item is now at top
- [ ] Remove all remaining items; confirm full priority order throughout
- [ ] `isEmpty()` returns true after all items removed
- [ ] `getSize()` (on the priority queue) accurate after each operation
- [ ] `heapSort()` on a plain array of 6 items; unsorted input printed before, sorted output printed after

All output must be clearly labeled by item type and section. Unlabeled output receives no credit for checklist items.

---

## 7. Memory Management (5 points)

- `ArrayMaxHeap` destructor calls `delete[]` on the dynamically allocated `items_` array **(3 pts)**
- No memory leaks detected (verified by running with valgrind or equivalent) **(2 pts)**

---

## 8. ADT Design Document (5 points)

`ADT_Design.md` must include:

- Clear statement of purpose — what problem the heap and priority queue solve **(1 pt)**
- Logical data model described abstractly — no mention of arrays, indices, or memory layout **(1 pt)**
- All interface operations documented with behavior and preconditions **(2 pts)**
- Heap invariant explicitly stated; behavior on empty heap described **(1 pt)**

---

## 9. Coding Standards (10 points)

All five CS 302 coding standards must be followed throughout the project. See `coding_standards.md`.

**Naming Conventions (2 pts)**
- Classes use `PascalCase`; functions and variables use `camelCase`; constants use `ALL_CAPS`
- Names are self-documenting

**Indentation and Bracing (2 pts)**
- Consistent 3- or 4-space indentation throughout
- Braces always used, even for single-line bodies
- Open and close braces on their own lines

**Comments (2 pts)**
- Every class has a header comment
- Every public method has a header comment
- Inline comments explain *why*, not *what*

**`const` Correctness (2 pts)**
- All accessor methods marked `const`
- All non-mutating reference parameters marked `const`

**Header Guards (2 pts)**
- Every `.h` file has a proper `#ifndef` / `#define` / `#endif` guard
- Guard names match filenames

---

## 10. Design Decisions & Submission (5 points)

**`Design_Decisions.md` (3 pts)**
- Item type choices explained — why you chose those two additional types (beyond Process) **(1 pt)**
- Priority scale defined for all three types — what each value means in that domain **(1 pt)**
- `operator<` rationale and `trickleDown` design — explain how `operator<` enables max-heap ordering, why the trickle-down algorithm is implemented as a standalone free function shared by both `heapRebuild` and `heapSort`, and what would go wrong if it were duplicated. Edge case handling also documented **(1 pt)**

**`README.md` (1 pt)**
- Project title and author, build instructions, item types chosen with descriptions, sample output snippet, and known issues (or confirmation that everything works)

**Submission (1 pt)**
- ZIP named correctly (`project_04_lastname.zip`)
- No compiled files, `build/` directory, or IDE artifacts included
- `make clean` run before submission

---

# Grading Philosophy

This project emphasizes **invariant maintenance and generic design**.

The heap property must hold after every `add` and every `remove`. The three-queue demo exists specifically to prove the implementation is generic — any type-specific code in `ArrayMaxHeap` will surface immediately when a second or third item type fails.

`heapRebuild` is the heart of the project — it connects your heap to the standalone `trickleDown` algorithm. A correct `trickleDown` makes `remove`, `heapRebuild`, and `heapSort` all work. An incorrect one breaks everything that depends on it — partial credit will be awarded per operation, but cascading failures will limit the total.

Code that does not follow the CS 302 Coding Standards will lose points regardless of whether the program compiles and runs correctly.
