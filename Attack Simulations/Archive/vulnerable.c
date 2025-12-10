#include <stdio.h>
#include <string.h>

void secret() {
    printf("Exploit success: Secret function executed!\n");
}

void vulnerable() {
    char buffer[64];
    printf("Address of buffer: %p\n", (void*)buffer);
    printf("Address of secret: %p\n", (void*)secret);
    gets(buffer);  // vulnerable to buffer overflow
    printf("Text : %s",buffer);
}

int main() {
    vulnerable();
    return 0;
}
