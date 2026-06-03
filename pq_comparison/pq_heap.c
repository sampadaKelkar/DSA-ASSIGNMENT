#include "pq_adt.h"

HeapPQ* createHeapPQ()
{
    HeapPQ* pq = malloc(sizeof(HeapPQ));
    pq->size = 0;
    return pq;
}

void swap(HeapPQ* pq, int i, int j)
{
    int t = pq->priority[i];
    pq->priority[i] = pq->priority[j];
    pq->priority[j] = t;

    t = pq->data[i];
    pq->data[i] = pq->data[j];
    pq->data[j] = t;
}

void insertHeapPQ(HeapPQ* pq, int data, int priority)
{
    int i = pq->size++;
    pq->data[i] = data;
    pq->priority[i] = priority;

    while (i > 0 && pq->priority[(i-1)/2] > pq->priority[i]) {
        swap(pq, i, (i-1)/2);
        i = (i-1)/2;
    }
}

int extractMinHeapPQ(HeapPQ* pq)
{
    if (pq->size == 0) return -1;

    int val = pq->data[0];
    pq->data[0] = pq->data[--pq->size];
    pq->priority[0] = pq->priority[pq->size];

    int i = 0;
    while (1) {
        int l = 2*i+1, r = 2*i+2, s = i;

        if (l < pq->size && pq->priority[l] < pq->priority[s]) s = l;
        if (r < pq->size && pq->priority[r] < pq->priority[s]) s = r;

        if (s != i) {
            swap(pq, i, s);
            i = s;
        } else break;
    }

    return val;
}

void destroyHeapPQ(HeapPQ* pq)
{
    free(pq);
}