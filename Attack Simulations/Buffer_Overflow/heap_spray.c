/* -------------------------------------------------------------
   Heap‑spray demo – Windows version (behaves like the original
   Linux code that used mprotect).
   ------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

int main(int argc, char **argv)
{
    /* ---------- parameters (identical to the Linux demo) ---------- */
    int NOPSize      = 192;                     // length of NOP sled
    int ShellcodeSize = 64;                     // placeholder size
    int PayloadSize  = NOPSize + ShellcodeSize;
    char Payload[PayloadSize];
    char Shellcode[] = "";                      // put real shellcode here if you want

    /* ---------- allocate 100 MiB (RW only) ----------------------- */
    SIZE_T heapSize = 0x6400000;                // 100 MiB
    char *HeapBuf = (char *)VirtualAlloc(
                        NULL,                 // let OS choose address
                        heapSize,
                        MEM_COMMIT | MEM_RESERVE,
                        PAGE_READWRITE);      // RW – we will change it later
    if (!HeapBuf) {
        fprintf(stderr, "VirtualAlloc failed (error %lu)\n", GetLastError());
        return 1;
    }

    /* ---------- make the region RWX (equivalent of mprotect) ---- */
    DWORD oldProtect;
    if (!VirtualProtect(HeapBuf, heapSize,
                        PAGE_EXECUTE_READWRITE, &oldProtect)) {
        fprintf(stderr, "VirtualProtect failed (error %lu)\n", GetLastError());
        VirtualFree(HeapBuf, 0, MEM_RELEASE);
        return 1;
    }

    /* ---------- build the payload (NOP sled + filler) ---------- */
    for (int x = 0; x <= PayloadSize; x++) {
        if (x <= NOPSize)
            Payload[x] = '\x90';                // NOP
        else
            Payload[x] = '\x41';                // 'A' (placeholder)
    }

    /* ---------- spray the heap -------------------------------- */
    for (int x = 0; x < (int)heapSize; x++)
        HeapBuf[x] = Payload[x % PayloadSize + 1];

    /* -------------------------------------------------------------
       The following block is exactly the same as in the original
       source – it is still commented out, but you can uncomment it
       to run the statistical test.
       ------------------------------------------------------------- */
    /*
    srand(time(NULL));
    int *Address;
    int Success = 0, Failure = 0;
    int Attempts = 10000;
    double SuccessRate = 0.0;

    for (int x = 0; x < Attempts; x++) {
        Address = (int *)((((int)HeapBuf + 1 + (rand() % 0x6400000)) + 3) & ~3);
        (*Address == 0x90909090) ? Success++ : Failure++;
    }

    SuccessRate = (double)Success / Attempts * 100;
    printf("Simulating %d attempts to successfully jump into the NOP sled\n", Attempts);
    printf("Successes: %d\n", Success);
    printf("Failures: %d\n", Failure);
    printf("Success Rate: %2.2f%%\n", SuccessRate);
    */

    /* ---------- clean up ---------------------------------------- */
    VirtualFree(HeapBuf, 0, MEM_RELEASE);
    return 0;
}
