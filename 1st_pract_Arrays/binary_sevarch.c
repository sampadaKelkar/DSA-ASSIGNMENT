#include<stdio.h>

int iterative(int arr[], int size, int target){
    int left=0;
    int right=size-1;
    
    while(left<=right){
        int mid=left+(right-left)/2;//to avoid overflow

        if(arr[mid]==target){
            return mid;  // Also: return the index, not target
        }else if(arr[mid]<target){  // Compare arr[mid], not mid
            left=mid+1;
        }  else right=mid-1;
 }
return -1;
}

int main(){
    int i;
    int arr[]={1,2,3,4,5,6,7,8,9,10};
    int size=sizeof(arr)/sizeof(arr[0]);
    int target=99;

    int res=iterative(arr,size,target);
    
    if(res!=-1){
        printf("found %d at %d",target,res);
    }
    else {
        printf("not found");
    }
}

