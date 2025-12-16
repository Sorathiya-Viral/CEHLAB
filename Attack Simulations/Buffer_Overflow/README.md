# Buffer Overflow Simulation

## Requirements

1. MSYS2 Application Kit `https://www.msys2.org/` - Used for source code compilation 
2. Buffer Overflow Simulation Scripts from `https://github.com/Sorathiya-Viral/CEHLAB/` Under `Attack Simulations` Dir

## MSYS2 Configuration

1. Download & Install
2. Open `msys2.exe`
2. Execute..

    - `pacman -Syu`
    - `pacman -Su`
    - `pacman -S --needed base-devel mingw-w64-x86_64-toolchain mingw-w64-x86_64-cmake mingw-w64-x86_64-pkg-config`
    - `pacman -S --needed base-devel mingw-w64-i686-toolchain mingw-w64-i686-cmake mingw-w64-i686-pkg-config`
    - `exit`

3. Open `mingw32.exe`
4. Execute..

    - `gcc --version`

5. If shows version ... Done


## Attack Simulation Steps

1. Compile simulation source programs on any windows target machine 

    - Create myApp folder under `C:\Program Files\` with write permission
    
    - myvuln.c      : `gcc -m32 -shared -o "C:/Program Files/myApp/myvuln.dll" myvuln.c -Wl,--enable-auto-import`
    - vulnserver.c  : `gcc -m32 -o "C:/Program Files/myApp/vulnserver.exe" vulnserver.c -lws2_32`

    - Compiled files location   : `C:\Program Files\myApp\`

2. Execute `vulnserver.exe`
3. Attach `vulnserver.exe` immunity debugger by `File > Attach` and select process `vulnserver.exe` and press `F9/Run Program` to run program
4. Program status showing `Running` at bottom-right of immunity debugger
5. Swith to attacker machine
6. On attacker machine we need `Script` directory with helper scripts inside that dir
7. Replace TARGET_IP with your target machine ip that running vulnserver.exe in all scripts
8. 