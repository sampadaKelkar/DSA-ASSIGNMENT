/*
Author : Sampada Kelkar
Date: 15/12/2025
Purpose :  This program demonstrates the use of a Sorted Singly Linked List ADT.
        It provides a menu-driven interface to perform the following operations:
            1. Create a new list
            2. Insert elements in sorted order
            3. Delete an element
            4. Retrieve (search) an element
            5. Traverse (display) the list
            6. Destroy the list
            7. Exit the program

        The actual list operations are implemented in:
            - sList.h (ADT specification)
            - sList.c (ADT implementation)
*/

#include<stdio.h>
#include<stdlib.h>
#include "slist.h"

int main(){
    sListType sList = NULL; //head pointer
    int listCreated = 0;
    int ch;
    int value;
    int result;

    do{
        printf("\n==========SORTED SINGLY LINKED LIST==========\n");
        printf("1.Create a linked list:\n");
        printf("2.Insert an element :\n");
        printf("3.Delete an element :\n");
        printf("4.Retrieve an element :\n");
        printf("5.Traverse/Display the list :\n");
        printf("6.Destroy the list :\n");
        printf("7.Exit\n");
        printf("Enter your choice : ");
        scanf("%d",&ch);

        switch(ch){
            case 1: //create a list
            if(listCreated){
                printf("list already exist. Destroy it first");
                break;
            }else{
                sList=createList();
                listCreated=1;
                printf("List created successfully.\n");
            } break;
        case 2: //insert element
        if(!listCreated){
            printf("Error :List doesn't exist. Create a list first.\n");
            break;
        }
        printf("Enter an element to insert:");
        scanf("%d",&value);
        sList=insertElement(sList,value);
        printf("element is inserted successfully.\n");
        break;

        case 3 : //delete element
        if(!listCreated){
            printf("Error: list doesn't exist. Create a list first");
            break;
        }
        printf("Enter an element to delete:");
        scanf("%d",&value);
        sList=deleteElement(sList,value);
        printf("element is deleted successfully");
        break;

        case 4: //retrieve element/search 
        if(!listCreated){
            printf("Error: list doesn't exist. Create a list first");
            break;
        }
        printf("enter element to search:");
        scanf("%d",&value);
        result=retrieveElement(sList,value);
        if(result == -1){
            printf("Element %d not found in the list.\n",value);
        }
        else{
            printf("Element %d found in the list.\n",result);
        }
        break;

        case 5: //traverse list
        if(!listCreated){
            printf("Error: list doesn't exist. Create a list first");
            break;
        }
        printf("Elements in the list are:\n");
        traverseList(sList);
        break;

        case 6: //destroy list
        if(!listCreated){
            printf("Error: list doesn't exist. Create a list first");
            break;
        }
        sList=destroyList(sList);
        listCreated=0;
        printf("List destroyed successfully.\n");
        break;

        case 7: //exit
        printf("Exiting program. Goodbye!\n");
        break;

        default:
        printf("Invalid choice. Please try again.\n");
    }
} while(ch !=7);
    // Final cleanup before program ends
    if (listCreated) {
        sList = destroyList(sList);
    }

    return 0;

}
