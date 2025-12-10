#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(int args , char **argv){
    char *in = malloc(14);
    char *out = malloc(14);
    
    strcpy(out , "Direct input!");
    strcpy(in , argv[1]);
    
    printf("Input at %p: %s\n",in,in);
    printf("Output at %p: %s\n",out,out);
    printf("\n\n&s\n",out);
    
    // After Overflow ...
    printf("Hey , i'm here !\n");
    return 1;
}
