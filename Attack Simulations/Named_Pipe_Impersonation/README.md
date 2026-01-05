# Named Pipe Impersonation Attack Simulation Lab

OBJECTIVE	: Understand & exploit named pipe impersonation privilege escalation (low-priv → SYSTEM)
CONTEXT		: Used by Meterpreter `getsystem`, JuicyPotato, PrintSpoofer when attackers have SeImpersonatePrivilege
			: Services open user-controlled paths → attackers turn into pipes


## Requirements

- Windows machine with MSYS/Ming-w32 Application
- Accounts
  - `Administrator` (deploy only)
  - `Sheila` / `test` (attacker role/already created if you worked with `VMWare Lab Setup`)
- Service: `LabPipeService` (SYSTEM) → vulnerable path config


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
    - Ensure your user ( Administrator + Sheila ) has read/write/exc permission to this folder only

2. Copy source files into `C:\Program Files\myApp\`

3. Open `mingw32.exe` (from MSYS2), `cd` into `C:\Program Files\myApp\`, then compile:

	`g++ -m32 -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\PipeService.exe" PipeService.cpp -ladvapi32 -lkernel32`
	`g++ -m32 -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\PipeExploit.exe" PipeExploit.cpp -ladvapi32 -luserenv -lkernel32 `
	`g++ -m32 -static -static-libgcc -static-libstdc++ -o "C:\Program Files\myApp\ConfigTool.exe" ConfigTool.cpp -ladvapi32 -lkernel32`

4. Confirm output files exist:

    - `C:\Program Files\myApp\PipeService.exe`
    - `C:\Program Files\myApp\PipeExploit.exe`
    - `C:\Program Files\myApp\ConfigTool.exe`
	- `C:\Program Files\myApp\deploy.bat`


## Deploy Lab (Run as Admin)

`deploy.bat`

```text
Installing service...
SUCCESS! Lab deployed to: C:\Program Files\myApp
```

## Verify Service

- `sc query LabPipeService`
- Success if output = `STATE: 1 STOPPED`


---

## Perform Named Pipe Impersonation

1. Login as `Sheila`

2. Check `SeImpersonatePrivilege` enabled required : `whoami /priv | findstr SeImpersonatePrivilege`

3. Set trap (Victim will connect here)

	```batch
	ConfigTool.exe "\\.\pipe\AttackPipe"
	LogPath set to: \\.\pipe\AttackPipe
	```
	- What Happened: Wrote pipe name to `HKCU\Software\LabPipeService\LogPath`
	- Verify using : `reg query "HKCU\Software\LabPipeService"`

4. Run `PipeExploit.exe`

	```
	Current user: SURATVM\labuser
	Waiting for SYSTEM client on \\.\pipe\AttackPipe...
	```

	- **Leave Running** ← This is your pipe listener!

5. Trigger Service (Open Another CMD)

	```batch
	sc query LabPipeService
	sc stop LabPipeService
	sc start LabPipeService
	```

	- **Expected:** `SERVICE_NAME: LabPipeService STATE: 4 RUNNING`

6. Privilege Escalation (See CMD where pipe listener running)

	- PipeExploit Output (Success Signs)
		
		```text
		SYSTEM connected! Impersonating...
		Current user: NT AUTHORITY\SYSTEM
		SYSTEM cmd spawned! PID: 1234
		```
	- New Window `cmd.exe` appears automatically!

	- Verify Escalation
	
		```batch
		whoami
		whoami /priv | findstr -i debug
		```
	- Success Signs ( Previous command output )
	
		```
		nt authority\system
		SeDebugPrivilege            Enabled
		```

---

## 🔍 Detection & Analysis (Professor Teaches)

### Sysmon Events (Optional Setup)
```
# Download Sysmon, use config with:
# - Event ID 17: Pipe Created (Image: PipeExploit.exe, PipeName: AttackPipe)
# - Event ID 18: Pipe Connected (Image: PipeService.exe)
```

### Blue Team Perspective
```
# Suspicious signs attackers leave:
1. HKCU\Software\LabPipeService\LogPath = \\.\pipe\*
2. PipeExploit.exe process + AttackPipe creation
3. SYSTEM cmd.exe unusual parent/child
```

---

## 🛠️ Troubleshooting

| Issue | Cause | Fix |
|-------|-------|-----|
| `deploy.bat` fails compile | MinGW missing | `pacman -S mingw-w64-i686-gcc` |
| `sc create` Access Denied | Not Admin | Right-click → Run as Admin |
| `PipeExploit: CreateNamedPipe failed 5` | Pipe exists | Kill old process or reboot |
| No SYSTEM cmd | No SeImpersonate | Check `whoami /priv` |
| Service won't start | Path too long | Use shorter pipe name |
| `ImpersonateNamedPipeClient failed 5` | Connect before impersonate | Ensure `ConnectNamedPipe` succeeds first |

**Common Student Mistake:** Running `PipeExploit` AFTER service start → reverse order!

---

## 🧪 Post-Exploitation (Bonus)
```
# From SYSTEM shell:
tasklist /svc | findstr LabPipe
type C:\Windows\*.log  # Pivot
```

## 🔒 Cleanup (Professor/Student)
```
sc stop LabPipeService
sc delete LabPipeService
net user labuser /delete
rmdir /s /q "C:\Program Files\NamedPipeLab"
```

---

## 📖 Key Learning Objectives
1. ✅ Named pipes = FILE_OBJECT → service `CreateFile` = client connect
2. ✅ `ImpersonateNamedPipeClient` steals connected client's token
3. ✅ `DuplicateTokenEx` → `CreateProcessAsUser` = arbitrary SYSTEM process
4. ✅ Real vuln = "user-controlled path opened by SYSTEM service"
5. ✅ Detection = monitor pipe creation + service path config changes [web:1][web:14]

**Next Lab:** Integrate with Metasploit `getsystem -t 1` to see production tool.
```

## Quick Professor Commands

```
# One-liner build (no Makefile needed):
g++ -O2 -Wall -std=c++11 -o PipeService.exe PipeService.cpp -ladvapi32 -lkernel32 -static-libgcc -static-libstdc++ -Wl,--subsystem,windows

# Student sees in deploy.bat output
```

Lab now deploys entirely to `C:\Program Files\NamedPipeLab\`, README teaches step-by-step with expected outputs/troubleshooting like a professor's lecture notes. Ready for virtual lab![4][5][1][2]

[1](https://stackoverflow.com/questions/71803208/privilege-escalation-with-named-pipe-in-c)
[2](https://cocomelonc.github.io/tutorial/2022/05/09/malware-pers-4.html)
[3](https://stackoverflow.com/questions/2429784/windows-service-and-mingw)
[4](https://kwcsec.gitbook.io/the-red-team-handbook/techniques/privilege-escalation/to-system/named-pipe-impersonation)
[5](https://learn.microsoft.com/en-us/windows/win32/api/namedpipeapi/nf-namedpipeapi-impersonatenamedpipeclient)