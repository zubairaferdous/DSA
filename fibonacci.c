#include<stdio.h>
long fibonacci(int n){
    if(n == 0){
        return 0;
    }
    else if(n == 1){
        return 1;
    }
    else{
        return fibonacci(n-1)+fibonacci(n-2);
    }
}
int main(){
    int num;
    printf("ENTER THE  NUMBER:");
    scanf("%d", &num);
    printf("The fibonacci series:");
    for(int i=0; i<num; i++){
        printf("%ld", fibonacci(i));
    }
    printf("\n");
    return 0;
}