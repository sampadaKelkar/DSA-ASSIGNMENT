/* ============================================================
   Author : Sampada Kelkar
   Roll No: 2540
   Date   : 10/3/25

   ---- Comparison of Priority Queue Implementations ----
        (Linked List vs Min Heap)

   STRUCTURE:

   1. Linked List Priority Queue:
      - Each node contains:
          data     -> element value
          priority -> priority of element
          next     -> pointer to next node
      - List is maintained in sorted order (ascending priority)

   2. Heap Priority Queue:
      - Array-based binary min-heap
      - Maintains heap property:
          parent priority <= child priority
      - Uses arrays:
          data[]     -> stores elements
          priority[] -> stores priorities
          size       -> current number of elements

   PQElementType is the type of element stored.

   ----------------- OPERATIONS -----------------

   -------- Linked List Priority Queue --------

   1. LinkedListPQ* createLinkedListPQ();
      Purpose     : Create empty linked list priority queue
      Precondition: None
      Input       : None
      Output      : pq (LinkedListPQ*)
      Postcondition: Empty priority queue created

   2. void insertLinkedListPQ(LinkedListPQ* pq, int data, int priority);
      Purpose     : Insert element into priority queue
      Precondition: pq exists
      Input       : data (int), priority (int)
      Output      : None
      Postcondition: Element inserted in sorted order

   3. int extractMinLinkedListPQ(LinkedListPQ* pq);
      Purpose     : Remove element with minimum priority
      Precondition: pq not empty
      Input       : pq
      Output      : element (int)
      Postcondition: Minimum element removed

   4. void destroyLinkedListPQ(LinkedListPQ* pq);
      Purpose     : Free memory of priority queue
      Precondition: pq exists
      Input       : pq
      Output      : None
      Postcondition: Memory freed

   -------- Heap Priority Queue --------

   5. HeapPQ* createHeapPQ();
      Purpose     : Create empty heap priority queue
      Precondition: None
      Input       : None
      Output      : pq (HeapPQ*)
      Postcondition: Heap initialized

   6. void insertHeapPQ(HeapPQ* pq, int data, int priority);
      Purpose     : Insert element into heap
      Precondition: pq exists and not full
      Input       : data (int), priority (int)
      Output      : None
      Postcondition: Element inserted maintaining heap property

   7. int extractMinHeapPQ(HeapPQ* pq);
      Purpose     : Remove minimum element from heap
      Precondition: pq not empty
      Input       : pq
      Output      : element (int)
      Postcondition: Heap property maintained after deletion

   8. void destroyHeapPQ(HeapPQ* pq);
      Purpose     : Free memory of heap
      Precondition: pq exists
      Input       : pq
      Output      : None
      Postcondition: Memory freed

   ============================================================ */

#ifndef PQ_ADT_H
#define PQ_ADT_H

#include <stdio.h>
#include <stdlib.h>

#define MAX 10000

typedef int PQElementType;

/* -------- Linked List Structure -------- */
typedef struct Node {
    PQElementType data;
    int priority;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedListPQ;

/* -------- Heap Structure -------- */
typedef struct {
    PQElementType data[MAX];
    int priority[MAX];
    int size;
} HeapPQ;

/* -------- Function Prototypes -------- */

/* Linked List */
LinkedListPQ* createLinkedListPQ();
void insertLinkedListPQ(LinkedListPQ* pq, int data, int priority);
int extractMinLinkedListPQ(LinkedListPQ* pq);
void destroyLinkedListPQ(LinkedListPQ* pq);

/* Heap */
HeapPQ* createHeapPQ();
void insertHeapPQ(HeapPQ* pq, int data, int priority);
int extractMinHeapPQ(HeapPQ* pq);
void destroyHeapPQ(HeapPQ* pq);

#endif