// driver.cpp
// CS 302 – Project 4: OS Priority Scheduler (Heap & Priority Queue)
//
// This driver demonstrates all required functionality of your
// ArrayMaxHeap, PriorityQueue, and heapSort implementations.
//
// INSTRUCTIONS:
//   1. Section A (Process) is scaffolded for you — fill in the TODOs.
//   2. Choose two more item types from: NetworkPacket, DiskRequest,
//      Interrupt, PrintJob. Add their #include lines below.
//   3. Fill in Sections B and C following the same pattern as Section A.
//   4. Do not change the structure or labels of the output sections —
//      grading depends on them.

#include "Process.h"
#include "NetworkPacket.h"
#include "PrintJob.h"

#include "PriorityQueue.h"
#include "heapSort.h"
#include "EmptyHeapException.h"
#include <iostream>
#include <string>

using namespace std;

// -------------------------------------------------------
// Utility: prints a labeled section divider
// -------------------------------------------------------
void printSection(const string& label)
{
    cout << endl;
    cout << "============================================" << endl;
    cout << "  " << label << endl;
    cout << "============================================" << endl;
}

// -------------------------------------------------------
// Utility: prints a labeled sub-divider within a section
// -------------------------------------------------------
void printStep(const string& label)
{
    cout << endl << "--- " << label << " ---" << endl;
}


int main()
{
    // ========================================================
    // SECTION A — Process
    // ========================================================
    // This section is scaffolded for you as a pattern.
    // Fill in each TODO, then replicate the same structure
    // in Sections B and C with your two chosen item types.

    printSection("SECTION A: Process Priority Queue");

    const int QUEUE_A_CAPACITY = 10;

    PriorityQueue<Process> queueA(QUEUE_A_CAPACITY);

    printStep("A1. Initial State");
    cout << "isEmpty(): " << (queueA.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueA.getSize() << endl;


    // --------------------------------------------------------
    // A2. Add 5 items with distinct priority values
    // --------------------------------------------------------
    printStep("A2. Adding 5 Items");

    // create 5 Process items with distinct priority values and add them
    Process p1("kernel_init", 1, 9);
    queueA.add(p1);
    cout << "Added: " << p1 << endl;

    Process p2("user_shell", 2, 5);
    queueA.add(p2);
    cout << "Added: " << p2 << endl;

    Process p3("disk_sync", 3, 3);
    queueA.add(p3);
    cout << "Added: " << p3 << endl;

    Process p4("net_handler", 4, 7);
    queueA.add(p4);
    cout << "Added: " << p4 << endl;

    Process p5("garbage_collect", 5, 1);
    queueA.add(p5);
    cout << "Added: " << p5 << endl;

    cout << "getSize(): " << queueA.getSize() << endl;


    // --------------------------------------------------------
    // A3. Peek — confirm highest priority is at the top
    // --------------------------------------------------------
    printStep("A3. Peek — Highest Priority Item");

    // peek at the top without removing it
    cout << "peek(): " << queueA.peek() << endl;


    // --------------------------------------------------------
    // A4. Remove 2 items — confirm they emerge in priority order
    // --------------------------------------------------------
    printStep("A4. Remove 2 Items (should be highest-priority first)");

    // peek then remove twice to confirm highest-priority comes out first
    cout << "Removing: " << queueA.peek() << endl;
    queueA.remove();
    cout << "Removing: " << queueA.peek() << endl;
    queueA.remove();

    cout << "getSize(): " << queueA.getSize() << endl;


    // --------------------------------------------------------
    // A5. Add 3 more items — at least one with higher priority
    //     than the current top
    // --------------------------------------------------------
    printStep("A5. Adding 3 More Items (including one higher-priority)");

    // add 3 more process items; p6 has priority 10 which beats the current top
    Process p6("sys_interrupt", 6, 10);
    queueA.add(p6);
    cout << "Added: " << p6 << endl;

    Process p7("log_writer", 7, 2);
    queueA.add(p7);
    cout << "Added: " << p7 << endl;

    Process p8("cleanup", 8, 6);
    queueA.add(p8);
    cout << "Added: " << p8 << endl;


    // --------------------------------------------------------
    // A6. Peek — confirm new highest priority is now at top
    // --------------------------------------------------------
    printStep("A6. Peek After New Additions");

    // confirm the new highest-priority item (priority=10) is at the top
    cout << "peek(): " << queueA.peek() << endl;


    // --------------------------------------------------------
    // A7. Remove all remaining items — confirm full priority order
    // --------------------------------------------------------
    printStep("A7. Drain Queue — Confirm Priority Order Throughout");

    // keep removing and printing until the queue is empty
    while (!queueA.isEmpty())
    {
        cout << "Removing: " << queueA.peek() << endl;
        queueA.remove();
    }
    cout << "isEmpty(): " << (queueA.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueA.getSize() << endl;


    // --------------------------------------------------------
    // A8. HeapSort demo — plain array of 6 Process items
    // --------------------------------------------------------
    printStep("A8. HeapSort Demo");

    // declare a plain array of 6 Process items with unsorted priorities
    Process sortArrA[6] = {
        Process("ps_a", 10, 4),
        Process("ps_b", 11, 7),
        Process("ps_c", 12, 1),
        Process("ps_d", 13, 9),
        Process("ps_e", 14, 3),
        Process("ps_f", 15, 6)
    };

    // print the array BEFORE sorting
    cout << "Before heapSort:" << endl;
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrA[i] << endl;
    }

    // call heapSort on the array
    heapSort(sortArrA, 6);

    // print the array AFTER sorting (should be ascending priority order)
    cout << "After heapSort (ascending priority order):" << endl;
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrA[i] << endl;
    }


    // ========================================================
    // SECTION B — NetworkPacket
    // ========================================================
    // NetworkPacket represents router queue traffic.
    // Priority is QoS class: 1 = background, 10 = real-time critical.

    printSection("SECTION B: NetworkPacket Priority Queue");

    const int QUEUE_B_CAPACITY = 10;

    // create the priority queue for NetworkPacket with capacity 10
    PriorityQueue<NetworkPacket> queueB(QUEUE_B_CAPACITY);

    printStep("B1. Initial State");
    cout << "isEmpty(): " << (queueB.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueB.getSize() << endl;

    printStep("B2. Adding 5 Items");
    // create 5 NetworkPacket items with distinct priority values and add them
    NetworkPacket np1("voip_call", 1, 9);
    queueB.add(np1);
    cout << "Added: " << np1 << endl;

    NetworkPacket np2("http_request", 2, 4);
    queueB.add(np2);
    cout << "Added: " << np2 << endl;

    NetworkPacket np3("ftp_transfer", 3, 2);
    queueB.add(np3);
    cout << "Added: " << np3 << endl;

    NetworkPacket np4("video_stream", 4, 7);
    queueB.add(np4);
    cout << "Added: " << np4 << endl;

    NetworkPacket np5("background_sync", 5, 1);
    queueB.add(np5);
    cout << "Added: " << np5 << endl;

    cout << "getSize(): " << queueB.getSize() << endl;

    printStep("B3. Peek — Highest Priority Item");
    // peek at the top without removing it
    cout << "peek(): " << queueB.peek() << endl;

    printStep("B4. Remove 2 Items");
    // peek then remove twice to confirm highest-priority comes out first
    cout << "Removing: " << queueB.peek() << endl;
    queueB.remove();
    cout << "Removing: " << queueB.peek() << endl;
    queueB.remove();
    cout << "getSize(): " << queueB.getSize() << endl;

    printStep("B5. Adding 3 More Items (including one higher-priority)");
    // add 3 more; np6 has priority 10 which beats the current top
    NetworkPacket np6("emergency_signal", 6, 10);
    queueB.add(np6);
    cout << "Added: " << np6 << endl;

    NetworkPacket np7("email_fetch", 7, 3);
    queueB.add(np7);
    cout << "Added: " << np7 << endl;

    NetworkPacket np8("dns_lookup", 8, 6);
    queueB.add(np8);
    cout << "Added: " << np8 << endl;

    printStep("B6. Peek After New Additions");
    // confirm the new highest-priority item (priority=10) is at the top
    cout << "peek(): " << queueB.peek() << endl;

    printStep("B7. Drain Queue — Confirm Priority Order Throughout");
    // keep removing and printing until the queue is empty
    while (!queueB.isEmpty())
    {
        cout << "Removing: " << queueB.peek() << endl;
        queueB.remove();
    }
    cout << "isEmpty(): " << (queueB.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueB.getSize() << endl;

    printStep("B8. HeapSort Demo");
    // declare a plain array of 6 NetworkPacket items with unsorted priorities
    NetworkPacket sortArrB[6] = {
        NetworkPacket("pkt_a", 20, 5),
        NetworkPacket("pkt_b", 21, 2),
        NetworkPacket("pkt_c", 22, 8),
        NetworkPacket("pkt_d", 23, 1),
        NetworkPacket("pkt_e", 24, 6),
        NetworkPacket("pkt_f", 25, 3)
    };

    // print before sorting
    cout << "Before heapSort:" << endl;
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrB[i] << endl;
    }

    // sort the array
    heapSort(sortArrB, 6);

    // print after sorting (should be ascending priority order)
    cout << "After heapSort (ascending priority order):" << endl;
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrB[i] << endl;
    }


    
    // SECTION C — PrintJob
    // ========================================================
    // PrintJob represents print spooler jobs.
    // Priority is urgency/deadline: 1 = bulk/low urgency, 10 = deadline-critical.

    printSection("SECTION C: PrintJob Priority Queue");

    const int QUEUE_C_CAPACITY = 10;

    // create the priority queue for PrintJob with capacity 10
    PriorityQueue<PrintJob> queueC(QUEUE_C_CAPACITY);

    printStep("C1. Initial State");
    cout << "isEmpty(): " << (queueC.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueC.getSize() << endl;

    printStep("C2. Adding 5 Items");
    // create 5 PrintJob items with distinct priority values and add them
    PrintJob pj1("annual_report", 1, 8);
    queueC.add(pj1);
    cout << "Added: " << pj1 << endl;

    PrintJob pj2("test_page", 2, 2);
    queueC.add(pj2);
    cout << "Added: " << pj2 << endl;

    PrintJob pj3("invoice", 3, 5);
    queueC.add(pj3);
    cout << "Added: " << pj3 << endl;

    PrintJob pj4("bulk_flyers", 4, 1);
    queueC.add(pj4);
    cout << "Added: " << pj4 << endl;

    PrintJob pj5("contract", 5, 7);
    queueC.add(pj5);
    cout << "Added: " << pj5 << endl;

    cout << "getSize(): " << queueC.getSize() << endl;

    printStep("C3. Peek — Highest Priority Item");
    // peek at the top without removing it
    cout << "peek(): " << queueC.peek() << endl;

    printStep("C4. Remove 2 Items");
    // peek then remove twice to confirm highest-priority comes out first
    cout << "Removing: " << queueC.peek() << endl;
    queueC.remove();
    cout << "Removing: " << queueC.peek() << endl;
    queueC.remove();
    cout << "getSize(): " << queueC.getSize() << endl;

    printStep("C5. Adding 3 More Items (including one higher-priority)");
    // add 3 more; pj6 has priority 10 which beats the current top
    PrintJob pj6("urgent_memo", 6, 10);
    queueC.add(pj6);
    cout << "Added: " << pj6 << endl;

    PrintJob pj7("newsletter", 7, 3);
    queueC.add(pj7);
    cout << "Added: " << pj7 << endl;

    PrintJob pj8("draft_copy", 8, 4);
    queueC.add(pj8);
    cout << "Added: " << pj8 << endl;

    printStep("C6. Peek After New Additions");
    // confirm the new highest-priority item  is at the top
    cout << "peek(): " << queueC.peek() << endl;

    printStep("C7. Drain Queue — Confirm Priority Order Throughout");
    // keep removing and printing until the queue is empty
    while (!queueC.isEmpty())
    {
        cout << "Removing: " << queueC.peek() << endl;
        queueC.remove();
    }
    cout << "isEmpty(): " << (queueC.isEmpty() ? "true" : "false") << endl;
    cout << "getSize(): " << queueC.getSize() << endl;

    printStep("C8. HeapSort Demo");
    // declare a plain array of 6 PrintJob items with unsorted priorities
    PrintJob sortArrC[6] = {
        PrintJob("job_a", 30, 6),
        PrintJob("job_b", 31, 3),
        PrintJob("job_c", 32, 9),
        PrintJob("job_d", 33, 1),
        PrintJob("job_e", 34, 7),
        PrintJob("job_f", 35, 4)
    };

    // print before sorting
    cout << "Before heapSort:" << endl;
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrC[i] << endl;
    }

 
    heapSort(sortArrC, 6);

    // print after sorting (should be ascending priority order)
    cout << "After heapSort (ascending priority order):\n";
    for (int i = 0; i < 6; i++)
    {
        cout << "  " << sortArrC[i] << endl;
    }


   
    // All checks complete
   
    cout << endl;
    cout << "============================================\n";
    cout << "  All checks complete.\n";
    cout << "============================================\n";

    return 0;
}
