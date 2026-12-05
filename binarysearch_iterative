#include<stdio.h>

int binarysearch(int arr[], int n, int x);

int main(){
    int arr[7] = {12,15,34,45,56,66,80};
    int x;
    printf("Enter the num to be searched:");
    scanf("%d", &x);
   int result = binarysearch(arr, 7 , x);
   if(result != -1){
    printf("%d was found at index %d", x, result);
   }
   else{
    printf("Index not found");
   }
}

int binarysearch(int arr[], int n, int x){
    int first = 0, last = n-1;
    while(first <= last){
        int mid = (first + last) / 2;
        if(arr[mid] == x){
            return mid;
        }
        else if(x <= arr[mid]){
            last = mid - 1;
        }
        else{
           first = mid + 1;
        }
    }  
        return -1;
    
}
