# DLL Hijacking Simulation Lab

End-to-end lab to demonstrate **DLL Hijacking (T1574.001)** using a vulnerable network scanner (`myapp.exe`) that loads `mylib.dll` without verification, vs a secure version (`mysecapp.exe`) with path validation, checksum verification, and integrity checks.

***

## Requirements

1. **MSYS2 Application Kit**  
    - Download: [https://www.msys2.org/](https://www.msys2.org/)  
    - Used to build 32-bit DLL/EXE (universal Windows compatibility).

2. **DLL Hijacking Simulation Files**
    - Repo: `https://github.com/Sorathiya-Viral/CEHLAB/`
    - Contains: `myapp.cpp`, `mylib.cpp`, `mysecapp.cpp`, `myseclib.cpp`

***

## MSYS2 Configuration

1. Download & install MSYS2 from the official site. ( If you already have skip it )
2. Open `msys2.exe`.
3. Execute:

    - `pacman -Syu`
    - `pacman -Su`
    - `pacman -S --needed base-devel mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-pkg-config`
    - `pacman -S --needed base-devel mingw-w64-i686-toolchain mingw-w64-i686-cmake mingw-w64-i686-pkg-config`
    - `exit`

4. Open `mingw32.exe` (32‑bit toolchain shell).
5. Check compiler:

    - `gcc --version`

6. If a version is printed, your build environment is ready.


## Build Commands (Universal 32-bit)

1. Prepare target folder

    - Create folder: `C:\Program Files\myApp\`  
    - Ensure your user has write permission to this folder.

2. Copy source files into `C:\Program Files\myApp\`

    - `myvuln.c`
    - `vulnserver.c`

3. Open `mingw32.exe` (from MSYS2), `cd` into `C:\Program Files\myApp\`, then compile:

    - Build vulnerable DLL (32‑bit):
    
    `g++ -m32 -shared -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\mylib.dll" mylib.cpp -lws2_32`

    - Build vulnserver (32‑bit):

    `g++ -m32 -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\myapp.exe" myapp.cpp -lws2_32`

    - Build Original DLL (32‑bit):
    
    `g++ -m32 -shared -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\mylib.dll" myseclib.cpp -lws2_32 -lcrypt32`

    - Build vulnserver (32‑bit):

    `g++ -m32 -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\mysecapp.exe" mysecapp.cpp -lws2_32 -lcrypt32`

4. Confirm output files exist:

    - `C:\Program Files\myApp\mylib.dll` ← Scanner DLL
    - `C:\Program Files\myApp\myapp.exe` ← Vulnerable scanner (NO validation)  
    - `C:\Program Files\myApp\mysecapp.exe` ← Secure scanner (path + checksum checks)
    - `C:\Program Files\myApp\libwinpthread-1.dll` ← Required lib for threading

***

## Attack Simulation Workflow

### Phase 1: Demonstrate Vulnerability (Red Team)

**Goal:** Show how attacker replaces legitimate DLL with malicious one.

1. **Test vulnerable app (no DLL present):**
   
   ```
   myapp.exe
   [Error] mylib.dll missing!
   ```

2. **Deploy malicious DLL (ATTACK):**

    - Compile malicious dll using given commands and then run myapp.exe

3. **Expected ATTACKER SUCCESS:**
   
   ```text
   [HIJACKED!] Fake scan on subnet base 192.168.1, range 1-10, port 135
   192.168.1.1    LIVE!
   192.168.1.2    LIVE!
   .....
   [OK] SCAN COMPLETE ! 2 LIVE HOSTS
   ```
   **PLUS:** MessageBox pops: `[SUCCESS] DLL Hijacking Executed! T1574.001`
   
   **PLUS:** `calc.exe` launches (proof of code execution) ✅ **RED TEAM WIN**

***

### Phase 2: Demonstrate Defense (Blue Team)

**Goal:** Show security controls blocking the attack.

1. **Setup secure environment:**

    - Compile secure versions : `mysecapp.cpp`, `myseclib.cpp` 

2. **Test secure app:**
3. **Expected DEFENSE SUCCESS:**
   
   ```text
   [SECURITY] Verifying DLL integrity...
   [BLOCKED] DLL not in trusted location: mylib.dll [OR]
   [BLOCKED] Checksum mismatch!
   .....
   [BLUE TEAM WIN] All security checks passed!
   ```

4. **Key defenses demonstrated:**
   - ✅ **Trusted Path Check:** `C:\Program Files\MyApp\`
   - ✅ **SHA256 Checksum:** Hardcoded legitimate hash
   - ✅ **Explicit LoadLibrary Path:** No search order hijacking

***

## Attack Vectors Students Should Test

| Attack Method | Vulnerable (`myapp.exe`) | Secure (`mysecapp.exe`) | Status |
|---------------|-------------------------|------------------------|--------|
| **Working Directory** | `mylib.dll` next to EXE | ❌ Blocked (path check) | 🔴 Vulnerable |
| **System32 Drop** | ❌ Won't load (search order) | ❌ Won't load (path/hash) | 🟢 Secure |
| **ProgramData Drop** | ✅ Hijack works | ❌ Blocked (path check) | 🔴 Vulnerable |
| **Hash Tampering** | ✅ Hijack works | ❌ Checksum fails | 🟢 Secure |
| **Trusted Path Drop** | ✅ Hijack works | ❌ Checksum fails | 🔴 Vulnerable |

***

## Learning Objectives

1. **Red Team:** DLL search order hijacking (working directory > System32 > etc.)
2. **Blue Team:** Defense-in-depth (path restriction + integrity verification)
3. **MITRE ATT&CK:** T1574.001 - Hijack Execution Flow: DLL Search Order
4. **Detection:** Monitor `LoadLibrary` calls, unexpected `calc.exe`, file creation in app directories

***

## Troubleshooting

| Issue | Solution |
|-------|----------|
| `0xc000007b` | Use **exact** compilation commands with `-static -m32` |
| `mylib.dll missing` | Copy `mylib.dll` to same folder as `myapp.exe` |
| `checksum mismatch` | Expected! Secure app **blocks** malicious DLLs |
| `gcc: command not found` | Install MSYS2 toolchain packages |

***

## Portability Notes

- **All binaries are 32-bit** → Run on Windows 7/8/10/11 (x86 **and** x64 via WOW64)
- **Static linking** → No runtime dependencies (works anywhere)
- **Checksum is hardcoded** → Students must generate legitimate `myseclib.dll` hash for their build