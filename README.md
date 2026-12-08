# SP_Pr2-1 — Кіраванне працэсамі і патокамі ў Win32 API

*[Беларуская](#беларуская) | [English](#english)*

---

## Беларуская

Навучальны дэсктопны праект на мове **C++** з выкарыстаннем **Win32 API** (Visual Studio, лабараторная работа № 2–1), прысвечаны стварэнню, сінхранізацыі, маніторынгу і завяршэнню даччыных працэсаў у Windows.

### Функцыянал праграмы

#### 1. Запуск і кіраванне працэсамі (`CreateProcess` / `TerminateProcess`)
* **Нататнік (`IDM_PROC_NOTE`):** запуск стандартнага `notepad.exe` з захаваннем дэскрыптараў і ідэнтыфікатараў працэсу і галоўнага патоку.
* **Нататнік з выбарам файла (`IDM_PROC_TEXT`):** выклік стандартнага дыялога адкрыцця файла (`GetOpenFileName`) і перадача шляху да абранага `.txt` файла ў камандным радку для `notepad.exe`.
* **Калькулятар (`IDM_PROC_CALC`):** запуск сістэмнага калькулятара `calc.exe`.
* **Даччынае акно з зададзенымі параметрамі (`ID_TESTPROC`):** запуск уласнага дапаможнага прыкладання `TestProc.exe` з наладай пазіцыі (`100×100`) і памераў акна (`600×400`) праз структуру `STARTUPINFO`.
* **Сінхранізаванае чаканне і чытанне файла (`ID_NOTEPAD_WAIT`):** запуск `notepad.exe` з файлам `D:\R1.txt`, прыпыненне працы галоўнага акна да моманту закрыцця Нататніка (`WaitForSingleObject`), а затым чытанне і вывад змесціва адрэдагаванага файла праз `CreateFile` і `ReadFile`.
* **Прымусовае завяршэнне (`IDM_PROC_CLOSE`):** закрыццё ўсіх запушчаных даччыных працэсаў праз `TerminateProcess` з перадачай карыстальніцкіх кодаў вяртання (`33`, `55`, `77`).

#### 2. Дыялог маніторынгу працэсаў (`DlgInfo`)
Мадальнае дыялогавае акно (`DialogBoxParam`), якое адлюстроўвае падрабязную сістэмную інфармацыю пра бягучы або любы з запушчаных даччыных працэсаў:
* шлях да выканальнага файла і параметры каманднага радка;
* дэскрыптары (`HANDLE`) і ідэнтыфікатары (`PID` / `TID`) працэсу і першаснага патоку;
* стан працэсу і патоку або код іх завяршэння (`GetExitCodeProcess`, `GetExitCodeThread`);
* клас прыярытэту працэсу (`GetPriorityClass`);
* часавыя характарыстыкі (`GetProcessTimes`): агульны час жыцця, час у рэжыме ядра, час у рэжыме карыстальніка і час прастою ў мілісекундах.

### Структура рашэння
* **`SP_Pr2-1/`** — галоўны праект кіравання працэсамі і дыялогам маніторынгу.
* **`TestProc/`** — дапаможнае Win32 GUI-прыкладанне, якое запускаецца з галоўнай праграмы з зададзенымі памерамі і каардынатамі акна.

### Тэхналогіі і патрабаванні
* **Мова:** C++
* **API:** Windows API (Process and Thread Functions, File I/O, Common Dialogs)
* **Асяроддзе распрацоўкі:** Microsoft Visual Studio (Windows SDK 10.0)
* **Платформы зборкі:** `x64`, `Win32` (`Debug` / `Release`)

### Зборка і запуск
1. Клануйце рэпазіторый або спампуйце архіў з кодам.
2. Адкрыйце файл рашэння (`.sln`) у **Visual Studio**.
3. Збярыце абодва праекты (`SP_Pr2-1` і `TestProc`), каб `TestProc.exe` быў даступны пры запуску.
4. Націсніце `Ctrl + F5` для запуску галоўнага прыкладання.

---

## English

An educational **C++** desktop project built with the **Win32 API** in Visual Studio (Lab Work #2–1), demonstrating creation, synchronization, monitoring, and termination of child processes in Windows.

### Features Overview

#### 1. Process Creation & Management (`CreateProcess` / `TerminateProcess`)
* **Notepad (`IDM_PROC_NOTE`):** launches `notepad.exe` while storing process and primary thread handles and IDs.
* **Notepad with File Selection (`IDM_PROC_TEXT`):** opens the standard file dialog (`GetOpenFileName`) and passes the selected `.txt` file path as a command-line argument to `notepad.exe`.
* **Calculator (`IDM_PROC_CALC`):** launches the Windows Calculator (`calc.exe`).
* **Custom Child Process (`ID_TESTPROC`):** launches the helper application `TestProc.exe` with custom window position (`100×100`) and dimensions (`600×400`) configured via `STARTUPINFO`.
* **Process Synchronization & File Reading (`ID_NOTEPAD_WAIT`):** opens `D:\R1.txt` in `notepad.exe`, blocks execution until the editor closes (`WaitForSingleObject`), and then reads and displays the updated file content using `CreateFile` and `ReadFile`.
* **Process Termination (`IDM_PROC_CLOSE`):** terminates all spawned child processes via `TerminateProcess` with custom exit codes (`33`, `55`, `77`).

#### 2. Process Inspection Dialog (`DlgInfo`)
A modal dialog box (`DialogBoxParam`) displaying detailed runtime diagnostics for the current or any spawned child process:
* executable module path and command-line arguments;
* process and primary thread handles (`HANDLE`) and identifiers (`PID` / `TID`);
* active status or exit codes (`GetExitCodeProcess`, `GetExitCodeThread`);
* process priority class (`GetPriorityClass`);
* execution timing breakdown (`GetProcessTimes`): total lifetime, kernel mode time, user mode time, and idle time in milliseconds.

### Solution Structure
* **`SP_Pr2-1/`** — Main process management and inspection application.
* **`TestProc/`** — Helper Win32 GUI executable launched as a child process with custom window geometry.

### Tech Stack & Requirements
* **Language:** C++
* **API:** Windows API (Process & Thread Functions, File I/O, Common Dialogs)
* **IDE:** Microsoft Visual Studio (Windows SDK 10.0)
* **Build Platforms:** `x64`, `Win32` (`Debug` / `Release`)

### Build & Run
1. Clone the repository or download the source archive.
2. Open the `.sln` solution file in **Visual Studio**.
3. Build the entire solution (`Ctrl + Shift + B`) so both `SP_Pr2-1` and `TestProc.exe` are compiled.
4. Press `Ctrl + F5` to run the main application.
