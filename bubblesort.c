#include<stdio.h>
 
int bubblesort(int A[], int n){
    int swapped = 0;
    int temp;
    if(n == 1 || n == 0){
        return -1;
    }
    for(int j = 0; j < n-1; j++){
        if(A[j] > A[j+1]){
         temp = A[j];
         A[j] = A[j+1];
         A[j+1] = temp;
         swapped = 1;
    }
    }
 if(swapped == 0){
  return -1;
 }
    bubblesort(A, n-1);
    return 1;
}
 
  int main(){
    int A[] = {3,23,15,67,9,55};
    int n = sizeof(A)/sizeof(A[0]);
    bubblesort(A, n);
     printf("The sorted array is:");
    for(int j = 0; j <n; j++){
        printf("%d ", A[j]);
}
    return 0;
  }
