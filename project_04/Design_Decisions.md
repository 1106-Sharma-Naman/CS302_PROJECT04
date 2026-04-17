# Design Decisions

## Item Type Choices

//By-NAMAN SHARMA

Beyond the provided `Process` type, I chose **NetworkPacket** and **PrintJob**.

I chose `NetworkPacket` because network routers are a classic real-world example of a priority queue — traffic like VoIP calls needs to be forwarded before background file downloads, regardless of which arrived first. This maps cleanly onto a numeric QoS priority field.

I chose `PrintJob` because print spoolers are another textbook example: an urgent memo should print before a batch of bulk flyers, even if the memo was submitted later. The deadline-urgency model makes the priority field intuitive and easy to reason about.

## Priority Scales

**Process (CPU scheduler)**
- Priority 1–2: low-urgency background tasks (e.g garbage collection, log writers)
- Priority 3–5: normal user processes (e.g shell, file sync)
- Priority 6–8: important system services (e.g network handler, scheduler)
- Priority 9–10: highest-urgency kernel or interrupt-level processes

**NetworkPacket (router queue)**
- Priority 1–2: background traffic (bulk downloads, software updates)
- Priority 3–5: normal traffic (email, web browsing)
- Priority 6–8: real-time media (video streaming, VoIP)
- Priority 9–10: critical real-time or emergency signals

**PrintJob (print spooler)**
- Priority 1–2: bulk/low-urgency jobs (flyers, drafts, test pages)
- Priority 3–5: normal office documents (invoices, newsletters)
- Priority 6–8: important documents (contracts, reports)
- Priority 9–10: deadline-critical or urgent jobs (memos, time-sensitive contracts)

## operator< Rationale

`operator<` compares two items by their `priority_` field. If `a < b` is true, it means `b` has higher priority and should be closer to the root in a max-heap. The heap's trickle-up and trickle-down algorithms swap a child with its parent (or a parent with its child) whenever the parent is "less than" the child — which in our case means the child has higher priority and should move up. Comparing just by `priority_` is sufficient because that is the only field that determines scheduling order; name and id are just labels and do not affect urgency.

## trickleDown Design

`trickleDown` is written as a standalone free function in `heapSort.h` rather than as a private method of `ArrayMaxHeap`. This way it can be used in two places — `ArrayMaxHeap::heapRebuild()` calls it on the `items_` array, and `heapSort()` calls it on a plain external array — without duplicating the algorithm. If the algorithm were copied into both places and a bug was found, we would have to fix it in two spots, and they could drift out of sync. A single shared function can avoid that entirely.

## Edge Cases

- **Empty heap**: `peekTop()` throws `EmptyHeapException` so the caller is forced to handle it. `remove() returns `false` immediately if the heap is empty, so it is safe to call on an empty heap without crashing.
- **Full heap**: `add()` checks if `itemCount_ >= maxCapacity_` before inserting and returns `false` if the heap is already at capacity. No overflow occurs.
- **Duplicate priorities**: The heap property still holds, a parent just needs to be greater than or equal to its children. Items with equal priority can appear in any relative order among themselves, which is fine since they are considered equal by `operator==`. The heap will still give one of them first, and the other will follow, just without a guaranteed tie-breaking order.

