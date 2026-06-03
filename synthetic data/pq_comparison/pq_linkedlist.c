#include "pq_adt.h"

LinkedListPQ* createLinkedListPQ()
{
    LinkedListPQ* pq = malloc(sizeof(LinkedListPQ));
    pq->head = NULL;
    return pq;
}

void insertLinkedListPQ(LinkedListPQ* pq, int data, int priority)
{
    Node* n = malloc(sizeof(Node));
    n->data = data;
    n->priority = priority;

    if (!pq->head || priority < pq->head->priority) {
        n->next = pq->head;
        pq->head = n;
        return;
    }

    Node* temp = pq->head;
    while (temp->next && temp->next->priority <= priority)
        temp = temp->next;

    n->next = temp->next;
    temp->next = n;
}

int extractMinLinkedListPQ(LinkedListPQ* pq)
{
    if (!pq->head) return -1;

    Node* temp = pq->head;
    int val = temp->data;
    pq->head = temp->next;
    free(temp);

    return val;
}

void destroyLinkedListPQ(LinkedListPQ* pq)
{
    while (pq->head)
        extractMinLinkedListPQ(pq);
    free(pq);
}