#include "slist.h"
#include <string.h>   // for memcpy

slist create_slist(size_t size, cmp_func cmp, print_func print)
{
    slist sl = (slist)malloc(sizeof(struct slist));
    if (sl == NULL)
        return NULL;

    sl->head = NULL;
    sl->size = size;
    sl->cmp = cmp;
    sl->print = print;

    return sl;
}

slist destroylist(slist sl)
{
    node *temp;

    while (sl->head != NULL)
    {
        temp = sl->head;
        sl->head = sl->head->next;
        free(temp->data);
        free(temp);
    }

    free(sl);
    return NULL;
}

void insert_element(slist sl, const void *data)
{
    node *newnode = (node *)malloc(sizeof(node));
    newnode->data = malloc(sl->size);

    memcpy(newnode->data, data, sl->size);
    newnode->next = NULL;

    /* insert at beginning */
    if (sl->head == NULL || sl->cmp(data, sl->head->data) < 0)
    {
        newnode->next = sl->head;
        sl->head = newnode;
        return;
    }

    /* find sorted position */
    node *cur = sl->head;
    while (cur->next != NULL && sl->cmp(data, cur->next->data) > 0)
    {
        cur = cur->next;
    }

    newnode->next = cur->next;
    cur->next = newnode;
}

void delete_element(slist sl, void *key)
{
    node *cur = sl->head;
    node *prev = NULL;

    while (cur != NULL)
    {
        if (sl->cmp(key, cur->data) == 0)
        {
            if (prev == NULL)
                sl->head = cur->next;
            else
                prev->next = cur->next;

            free(cur->data);
            free(cur);
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void *search_element(slist sl, const void *key)
{
    node *cur = sl->head;

    while (cur != NULL)
    {
        if (sl->cmp(key, cur->data) == 0)
            return cur->data;
        cur = cur->next;
    }
    return NULL;
}

void display_list(slist sl)
{
    node *cur = sl->head;

    while (cur != NULL)
    {
        sl->print(cur->data);   // prints data
        printf(" -> ");
        cur = cur->next;
    }
    printf("NULL\n");
}
