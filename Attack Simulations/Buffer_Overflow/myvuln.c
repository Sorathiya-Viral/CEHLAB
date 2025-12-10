// myvuln.c - vulnerable DLL with JMP ESP gadget and buffer overflow functions

#include <windows.h>
#include <stdio.h>
#include <string.h>

#define VERSION "1.00"

// Simple version output function
__declspec(dllexport) void EssentialFunc1()
{
    printf("Called essential function dll version %s\n", VERSION);
}

// JMP ESP gadget function to guarantee JMP ESP presence
__declspec(dllexport) void JMP_ESP_Gadget()
{
    __asm__(".byte 0xFF, 0xE4"); // Opcode for JMP ESP
}

// Several JMP reg gadgets similar to essfunc.dll (inline asm)
__declspec(dllexport) void EssentialFunc2()
{
    __asm__("jmp *%esp\n\t"
            "jmp *%eax\n\t"
            "pop %eax\n\t"
            "pop %eax\n\t"
            "ret");
}

__declspec(dllexport) void EssentialFunc3()
{
    __asm__("jmp *%esp\n\t"
            "jmp *%ecx\n\t"
            "pop %ebx\n\t"
            "pop %ebx\n\t"
            "ret");
}

// Vulnerable buffer overflow function for testing
__declspec(dllexport) void EssentialFunc10(char *Input)
{
    char Buffer2S[140];
    strcpy(Buffer2S, Input); // unsafe copy, deliberately vulnerable
}

// Another vulnerable function
__declspec(dllexport) void EssentialFunc11(char *Input)
{
    char Buffer2S[60];
    strcpy(Buffer2S, Input);
}

// DLL entry point, standard
BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved)
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}
