// ===============================================================================================================
// Description  : myvuln.c - Vulnerable DLL for buffer overflow labs being used by vulnserver.c
// Category     : Attack Simulations - Buffer Overflow
// Platform     : Windows OS
// Tools        : GCC / MinGW-w32 / MSYS2
// Developer    : Sorathiya Viral(Sileosec)
// Version      : v1.0
// Date         : 3-Jan-2026
// ===============================================================================================================

#include <windows.h>
#include <stdio.h>
#include <string.h>

#define VERSION "1.00"
#define SAFE_INPUT 140

// Simple version output function
__declspec(dllexport) void EssentialFunc1()
{
    printf("Called essential function dll version %s\n", VERSION);
}

// JMP ESP gadget - RAW BYTES (searchable: FF E4)
__declspec(dllexport) void JMP_ESP_Gadget()
{
    unsigned char jmp_esp[] = {0xFF, 0xE4}; // JMP ESP - EXACT OPCODE
}

// EssentialFunc2 - ALL GADGETS as RAW BYTES (mona.py finds them)
__declspec(dllexport) void EssentialFunc2()
{
    unsigned char gadgets2[] = {
        0xFF, 0xE4, // jmp esp
        0xFF, 0x20, // jmp dword ptr [eax]
        0x58,       // pop eax
        0x58,       // pop eax
        0xC3        // ret
    };
}

// EssentialFunc3 - ALL GADGETS as RAW BYTES
__declspec(dllexport) void EssentialFunc3()
{
    unsigned char gadgets3[] = {
        0xFF, 0xE4, // jmp esp
        0xFF, 0x21, // jmp dword ptr [ecx]
        0x5B,       // pop ebx
        0x5B,       // pop ebx
        0xC3        // ret
    };
}

// Vulnerable buffer overflow function (140 bytes)
__declspec(dllexport) void EssentialFunc10(char *Input)
{
    char Buffer2S[SAFE_INPUT];
    strcpy(Buffer2S, Input);
}

// Vulnerable buffer overflow function (60 bytes)
__declspec(dllexport) void EssentialFunc11(char *Input)
{
    char Buffer2S[60];
    strcpy(Buffer2S, Input);
}

// DLL entry point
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