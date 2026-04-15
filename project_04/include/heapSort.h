// heapSort.h
// CS 302 – Project 4: OS Priority Scheduler
//
// Standalone trickle-down helper and heapSort template function.
//
// DESIGN NOTE:
//   trickleDown() is a free function that operates on any plain array.
//   Both heapSort() (below) and ArrayMaxHeap::heapRebuild() call it,
//   so the trickle-down algorithm is written exactly once.
//
//   This is the key design insight of the project: extract the algorithm
//   into a reusable free function rather than duplicating it.

#ifndef HEAP_SORT_H
#define HEAP_SORT_H

// -----------------------------------------------------------------
// trickleDown
//
// Restores the max-heap property for a semiheap rooted at `index`.
// A semiheap is a complete binary tree whose root may violate the
// heap property, but whose left and right subtrees are valid heaps.
//
// Uses operator< to compare items.  If parent < child, the child
// has higher priority and should be swapped upward (toward the root).
//
// @param arr   The array representing the heap.
// @param index The root of the semiheap to repair.
// @param size  The number of elements in the heap portion of the array.
// -----------------------------------------------------------------
template<class T>
void trickleDown(T arr[], int index, int size)
{
    // 1. Find the left child (2*index + 1) and right child (2*index + 2).
    int leftChild  = 2 * index + 1;
    int rightChild = 2 * index + 2;

    // 2. If no children exist (left >= size), stop.
    if (leftChild >= size)
        return;

    // 3. Find the larger child — start by assuming left is larger
    int largerChild = leftChild;
    if (rightChild < size && arr[leftChild] < arr[rightChild])
    {
        // right child exists and is bigger, so use it
        largerChild = rightChild;
    }

    // 4. If arr[index] < largerChild, swap them and recurse
    //    on the child's position.
    if (arr[index] < arr[largerChild])
    {
        // swap parent with larger child
        T temp = arr[index];
        arr[index] = arr[largerChild];
        arr[largerChild] = temp;

        // recurse down to where we swapped
        trickleDown(arr, largerChild, size);
    }
    // 5. Otherwise, the heap property holds — stop (just falls off).
}

// -----------------------------------------------------------------
// heapSort
//
// Sorts a plain array in ascending order using the heap sort algorithm.
// Does NOT use ArrayMaxHeap — operates directly on the array.
//
// @param arr  The array to sort.
// @param size The number of elements in the array.
// -----------------------------------------------------------------
template<class T>
void heapSort(T arr[], int size)
{
    // Phase 1 — Build a max-heap.
    //   Call trickleDown for each non-leaf node, starting from the
    //   last parent (size/2 - 1) down to index 0.
    int lastParent = size / 2 - 1;
    for (int i = lastParent; i >= 0; i--)
    {
        trickleDown(arr, i, size);
    }

    // Phase 2 — Sort.
    //   Repeatedly swap arr[0] (the max) with the last unsorted element,
    //   shrink the heap size by 1, and call trickleDown(arr, 0, newSize).
    for (int last = size - 1; last > 0; last--)
    {
        // swap the root (max) with the last unsorted element
        T temp = arr[0];
        arr[0] = arr[last];
        arr[last] = temp;

        // rebuild the heap on the smaller unsorted portion
        trickleDown(arr, 0, last);
    }
}

#endif
