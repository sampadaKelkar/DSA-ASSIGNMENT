#include<stdio.h>

struct Student{
    int id;
    float marks;
    char name[20];
};

int  main(){
    struct Student s1={101,80.8,"ABC"};
    struct Student s2={102,85.8,"XYZ"};

    struct Student *arr[2]={&s1, &s2};
    struct Student **ptr=arr;

    printf("Student 1:Roll No = %d , Marks:%.2f name: %s\n",s1.id,s1.marks,s1.name);
    printf("Student 2:Roll No = %d , Marks:%.2f name: %s",s2.id,s2.marks,s2.name);
}