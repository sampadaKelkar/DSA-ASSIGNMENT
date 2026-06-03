#include "slist.h"  // header file containing structure and type definitions
#include <stdio.h> // for printf()
#include <stdlib.h> // for malloc and freeing memory


sListType createList(){
    return NULL;  //no nodes present initially 
}

/* 2.Function: destroy list 
 purpose : delete all nodes from list and frees memory
 input: sList (head pointer)
 return : null (list is destroyed)
*/
sListType destroyList(sListType sList){
    nodeType *temp; //temp to store the node address

    // traverse list until it becomes empty
    while(sList != NULL){
        temp = sList; //store current node
        sList = sList->next;
        free(temp);
    }
    return NULL;
}

/* 3. Function: insertElement
Purpose : Inserts an element into the list in sorted order
Input   : sList (head), newElement (value to insert)
Return  : Updated head pointer
*/
sListType insertElement(sListType sList,listElementType newElement){
    //allocate memory for new node
    nodeType *newNode=(nodeType *)malloc(sizeof(nodeType));
    newNode->info=newElement;


    /*Case 1:
       - List is empty OR New element is smaller than head element
       → Insert at beginning
    */
   if(sList == NULL || sList->info >= newElement){
     newNode->next = sList; //point new node to old head
     return newNode; //new node is head
   }

   // Case 2: Insert at correct sorted position
   nodeType *curr=sList; //start from head
   //move till correct position is found
   while (curr->next != NULL && curr->next->info < newElement){
    curr=curr->next;
   }
   //insert new node
   newNode->next = curr->next; //point new node to next node
   curr->next =newNode;
   return sList; 
}

/* 4. Function: deleteElement
Purpose : Deletes a specific element from the list
Input   : sList (head), element (value to delete)
Return  : Updated head pointer
*/
sListType deleteElement(sListType sList,listElementType element){
    //if list is empty
    if(sList ==NULL)
        return NULL;
    
    nodeType *curr = sList;
    nodeType *prev =NULL;

    // Case 1:Element is present at head
    
   if(curr->info == element){
    sList=curr->next;
    free(curr);
    return sList;
   }

   //case 2. search for element in remaining list
   while(curr != NULL && curr->info != element){
    prev=curr;
    curr=curr->next;
   }
   //if element is found
   if(curr != NULL){
    prev->next = curr->next;
    free(curr);
   }
   return sList;
}

/* 5. Function: traverseList
Purpose : Displays all elements of the list
Input   : sList (head)
*/
void traverseList(sListType sList){
    nodeType *curr = sList;

    //traverese till end of list
    while(curr != NULL){
        printf("%d- >", curr->info);
        curr=curr->next;
    }
    printf("NULL\n"); //end of list
}

/*6. Function: retrieveElement
Purpose : Searche for a specific element in the list
Input : sList (head), element (value to search)
Return : element if found, otherwise -1
*/
listElementType retrieveElement(sListType sList, listElementType element){
    nodeType *curr = sList;

    while(curr != NULL){
        if(curr->info == element){
            return curr->info; //element found
        }
        curr = curr -> next;
    }
    return -1; //element not found
}