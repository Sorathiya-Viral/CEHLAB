#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int buffer(char str[]){
    char buff[12];
    strcpy(buff,str);
    return 1;
}

int main(int args , char **argv){
    buffer("Here is buffer saved text by main function to buffer function !");
    // After Overflow ...
    printf("Hey , i'm here !\n");
    return 1;
}
