#include<stdio.h>
long factorial(int n){
 if(n == 0 || n == 1){
    return 1;
 }
else{
    return n*factorial(n-1);
}
}
int main(){
    int num;
    printf("ENTER THE NUMBER:");
    scanf("%d", &num);
    if(num<0){
        printf("Invalid Number!");
    }
        else {
            printf("the factorial of %d! is %ld", num, factorial(num));
        }
}