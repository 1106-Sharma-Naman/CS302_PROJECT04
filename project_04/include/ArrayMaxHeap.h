// CS 302 – Project 4: OS Priority Scheduler
//
// Array-backed max-heap class template.
// Inherits from HeapInterface<T>.
//
// DESIGN NOTE:
//   heapRebuild() delegates to the standalone trickleDown() function
//   in heapSort.h.  This means the trickle-down algorithm is written
//   once and shared between ArrayMaxHeap and heapSort — no duplication.

#ifndef ARRAY_MAX_HEAP_H
#define ARRAY_MAX_HEAP_H

#include "HeapInterface.h"
#include "EmptyHeapException.h"
#include "heapSort.h"       // provides trickleDown()
#include <cmath>            // for log2 in getHeight()

template<class T>
class ArrayMaxHeap : public HeapInterface<T>
{
private:
    T* items_;              // Dynamically allocated heap array
    int itemCount_;        
    int maxCapacity_;       // Maximum capacity

protected:
    // ---------------------------------------------------------
    // heapRebuild
    //
    // Restores the heap property for the semiheap rooted at index.
    // Delegates to the standalone trickleDown() so the algorithm
    // is written only once.
    // ---------------------------------------------------------
    void heapRebuild(int index)
    {
        // Call the standalone trickleDown() function (from heapSort.h)
        //   on the items_ array, starting at index, over itemCount_ elements.
        //   This is one line — do not rewrite the trickle-down algorithm here.
        trickleDown(items_, index, itemCount_);
    }

public:
    // ---------------------------------------------------------
    // Constructor
    //   Allocates the internal array and initializes member variables.
    // ---------------------------------------------------------
    ArrayMaxHeap(int capacity)
    {
        // 1. Allocate a dynamic array of size capacity using new T[capacity]
        //    and assign it to items_.
        items_ = new T[capacity];

        // 2. Set itemCount_ to 0.
        itemCount_ = 0;

        // 3. Set maxCapacity_ to capacity.
        maxCapacity_ = capacity;
    }

    // ---------------------------------------------------------
    // Destructor
    //   Frees the dynamically allocated array.
    // ---------------------------------------------------------
    ~ArrayMaxHeap()
    {
        // Free the items_ array using delete[].
        delete[] items_;
    }

    // ---------------------------------------------------------
    // Copying is disabled. ArrayMaxHeap owns a raw pointer and
    // does not implement deep copy semantics. Declaring these
    // as deleted prevents accidental shallow copies that would
    // cause double-free errors.
    // ---------------------------------------------------------
    ArrayMaxHeap(const ArrayMaxHeap&) = delete;
    ArrayMaxHeap& operator=(const ArrayMaxHeap&) = delete;

    // ---------------------------------------------------------
    // isEmpty
    // ---------------------------------------------------------
    bool isEmpty() const override
    {
        // heap is empty when there are no items
        return itemCount_ == 0;
    }

    // ---------------------------------------------------------
    // getNumberOfNodes
    // ---------------------------------------------------------
    int getNumberOfNodes() const override
    {
        // just return how many items are currently stored
        return itemCount_;
    }

    // ---------------------------------------------------------
    // getHeight
    //   Empty heap: 0.  Otherwise: floor(log2(n)) + 1.
    // ---------------------------------------------------------
    int getHeight() const override
    {
        // empty heap has height 0
        if (itemCount_ == 0)
            return 0;

        // keep halving n and count how many times we do it
        // this gives us floor(log2(n)) + 1
        int height = 0;
        int n = itemCount_;
        while (n > 0)
        {
            height++;
            n = n / 2;
        }
        return height;
    }

    // ---------------------------------------------------------
    // peekTop
    //   @pre Heap is not empty.
    //   @throws EmptyHeapException if the heap is empty.
    // ---------------------------------------------------------
    T peekTop() const override
    {
        // If empty, throw EmptyHeapException("peekTop() called on empty heap");
        if (isEmpty())
            throw EmptyHeapException("peekTop() called on empty heap");

        // Otherwise, return items_[0] — the root is always the max
        return items_[0];
    }

    // ---------------------------------------------------------
    // add
    //   Inserts newData at the end and trickles up.
    //   Returns false if the heap is at capacity.
    // ---------------------------------------------------------
    bool add(const T& newData) override
    {
        // 1. If at capacity, return false.
        if (itemCount_ >= maxCapacity_)
            return false;

        // 2. Place newData at items_[itemCount_].
        items_[itemCount_] = newData;

        // Note: save itemCount_ to a variable before the loop —
        //   you need it as the starting index, and itemCount_ should
        //   not change until step 4.
        int i = itemCount_;

        // 3. Trickle up: starting at index itemCount_, compare with
        //    parent at (i-1)/2, swap if the new item has higher
        //    priority (parent < child), and move up. Repeat until
        //    the item reaches the root or its parent is not smaller.
        while (i > 0 && items_[(i - 1) / 2] < items_[i])
        {
            // swap the item with its parent
            T temp = items_[i];
            items_[i] = items_[(i - 1) / 2];
            items_[(i - 1) / 2] = temp;

            // move up to the parent index
            i = (i - 1) / 2;
        }

        // 4. Increment itemCount_.
        itemCount_++;

        // 5. Return true.
        return true;
    }

    // ---------------------------------------------------------
    // remove
    //   Replaces root with last item and calls heapRebuild(0).
    //   Returns false if the heap is empty.
    // ---------------------------------------------------------
    bool remove() override
    {
        // 1. If empty, return false.
        if (isEmpty())
            return false;

        // 2. Replace items_[0] with items_[itemCount_ - 1].
        items_[0] = items_[itemCount_ - 1];

        // 3. Decrement itemCount_.
        itemCount_--;

        // 4. Call heapRebuild(0) to restore the heap property.
        heapRebuild(0);

        // 5. Return true.
        return true;
    }

    // ---------------------------------------------------------
    // clear
    // ---------------------------------------------------------
    void clear() override
    {
        // 1. Overwrite each occupied slot with a default-constructed T
        //    to erase stale data (best practice — don't leave old values
        //    sitting in memory after a logical delete).
        for (int i = 0; i < itemCount_; i++)
        {
            items_[i] = T();
        }

        // 2. Reset the item count to 0.
        itemCount_ = 0;
    }
};

#endif
