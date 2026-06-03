
#include "slist.h"

/* ADT SEPCIFICATIONS FOR FUNCTIONS
   1. Create List 
   Purpose: To create an empty singly linked list.
   Input: None
   Output: Returns a pointer to the head of the newly created empty list.
   Preconditions: None
   Postconditions: An empty list is created with head pointer set to NULL. 

   2. Insert Element
   Purpose: To insert an element at the end of the singly linked list.
   Input: Pointer to the head of the list and a void pointer to the data to be inserted.
   Output: Returns the updated head pointer of the list.
   Preconditions: List must be created before insertion.
   Postconditions: New element is added at the end of the list.

   3. Display List
   Purpose: To display all elements in the singly linked list.
   Input: Pointer to the head of the list and a PrintFunc function pointer to display data.
   Output: None (elements are printed to standard output).
   Preconditions: List must be created before displaying.
   Postconditions: All elements in the list are displayed.

   4. Search Element
   Purpose: To search for an element in the singly linked list.
   Input: Pointer to the head of the list and a void pointer to the data to be searched.
   Output: Returns a pointer to the found element or NULL if not found.
   Preconditions: List must be created before searching.
   Postconditions: The search is performed and result is returned.

   5. Delete Element
   Purpose: To delete an element from the singly linked list.
   Input: Pointer to the head of the list and a void pointer to the data to be deleted.
   Output: Returns the updated head pointer of the list.
   Preconditions: List must be created before deletion.
   Postconditions: Specified element is removed from the list.

   6. Destroy List
   Purpose: To destroy the singly linked list and free allocated memory.
   Input: Pointer to the head of the list.
   Output: None
   Preconditions: List must be created before destruction.
   Postconditions: All memory allocated for the list is freed and list is destroyed.
*/

slisttype createList(void){
   return NULL; //empty list
}

slisttype insertEnd(slisttype list, void *data){
   sNode *newNode=(sNode *)malloc(sizeof(sNode));
   newNode-> data=data;
   newNode->next=NULL;

   if(list==NULL){
      return newNode;
   }
   sNode *temp=list;
  while (temp->next != NULL)
  temp=temp->next;
  
  temp->next = newNode;
  return list;
}

void displayList(slisttype list,PrintFunc print ){
   if(list == NULL){
      printf("list is empty\n");
      return;
   }

   sNode *temp=list;
   while (temp != NULL){
      print(temp->data);
      temp=temp->next;
   }
   printf("\n");
}

sNode* searchElement(slisttype list, void *key, CompareFunc cmp){
   sNode *temp=list;
   while (temp != NULL){
      if(cmp(temp->data,key)==0){
         return temp; //element found
      }
      temp=temp->next;
   }
   return NULL; //element not found
}

slisttype deleteElement(slisttype list, void *key,
                        CompareFunc cmp, FreeFunc freeData) {
    if (list == NULL)
        return NULL;

        sNode *curr = list;
    sNode *prev = NULL;

    while (curr != NULL && cmp(curr->data, key) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL)
        return list;   // Not found

    if (prev == NULL)
        list = curr->next;
    else
        prev->next = curr->next;

    freeData(curr->data);
    free(curr);

    return list;
}

void destroyList(slisttype list, FreeFunc freeData){
   sNode *temp=list;
   sNode *nextNode;

   while (temp != NULL){
      nextNode=temp->next;
      freeData(temp->data);
      free(temp);
      temp=nextNode;
   }
}