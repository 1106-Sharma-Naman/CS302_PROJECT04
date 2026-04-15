# ADT Design: Heap and Priority Queue

## Purpose

A priority queue solves the problem of always serving the most important item first, regardless of when it arrived. A sorted list could do this too, but it is expensive — inserting into a sorted list takes O(n) time because you have to shift elements to keep everything in order. The heap gives us a smarter trade-off: we only maintain a partial ordering (the heap property), which is just enough to guarantee the maximum is always at the top. This means we get O(log n) insert and remove, and O(1) access to the maximum, without ever fully sorting the data.

## Logical Data Model

A max-heap is a complete binary tree where every node holds a value that is greater than or equal to the values of both its children. "Complete" means all levels are fully filled except possibly the last, which is filled from left to right. Because the tree is always complete, there are no gaps — you can map it directly onto an array with no wasted space and no pointers needed.

Abstractly, the heap is just a collection of items with one special guarantee: the item at the root is always the largest (highest priority) item in the entire collection.

## Operations

- **add(item)**: Places the new item into the collection and restores the heap property. Precondition: the heap is not full. The maximum item accessible via peekTop may change if the new item has the highest priority so far.

- **remove()**: Removes the item at the root (the maximum). Precondition: the heap is not empty. After removal, the next-highest item becomes the new root.

- **peekTop()**: Returns the maximum item without removing it. Precondition: the heap is not empty. The heap is unchanged after this operation.

- **isEmpty()**: Returns true if there are no items in the heap, false otherwise. No preconditions.

## Heap Invariant

The max-heap property states: for every node in the tree, the value stored at that node is greater than or equal to the values stored at both of its children. This means the maximum item is always at the root.

**How add() maintains it:** The new item is placed at the end of the array (next available position). This may violate the heap property at that spot, so we "trickle up" — compare the new item with its parent and swap them if the new item is larger. We keep moving up until the item is smaller than its parent or reaches the root. Each swap fixes the violation one level at a time.

**How remove() maintains it:** The root is replaced with the last item in the array (which shrinks the heap by one). This new root may be smaller than its children, violating the property, so we "trickle down" — compare the item with its larger child and swap if the child is bigger. We keep moving down until the item is larger than both children or reaches a leaf.

