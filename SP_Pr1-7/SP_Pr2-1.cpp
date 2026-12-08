// SP_Pr1-7.cpp : Определяет точку входа для приложения.
//
#include <windows.h>
#include <commdlg.h>

//#pragma comment(lib, "comdlg32.lib")

#include "framework.h"
#include "SP_Pr1-7.h"


#define MAX_LOADSTRING 100

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна

HANDLE ProcHandle[4] = {nullptr, nullptr, nullptr, nullptr}; // для дескрипторов процессов;
DWORD ProcId[4] = {0, 0, 0, 0}; // для идентификаторов процессов;
HANDLE ThreadHandle[4] = { nullptr, nullptr, nullptr, nullptr}; // для дескрипторов потоков;
DWORD ThreadId[4] = { 0, 0, 0, 0 }; // для.идентификаторов потоков;
LPCTSTR ProcImage[4] = { nullptr, TEXT("C:\\Windows\\notepad.exe"), TEXT("C:\\Windows\\notepad.exe"), TEXT("C:\\Windows\\System32\\calc.exe") }; // для указателей строк, идентифицирущих файлы запускаемых программ;
TCHAR CmdParam[4][260]; // для строк c параметрами запускаемых программ.

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    DlgInfo(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Разместите код здесь.

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_SPPR17, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_SPPR17));

    MSG msg;

    // Цикл основного сообщения:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_SPPR17));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_SPPR17);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   return TRUE;
}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Разобрать выбор в меню:
            switch (wmId)
            {
            case IDM_PROC_NOTE: 
            {
                SECURITY_ATTRIBUTES sap, sat;

                sap.nLength = sizeof(SECURITY_ATTRIBUTES);
                sap.lpSecurityDescriptor = nullptr;
                sap.bInheritHandle = FALSE;

                sat.nLength = sizeof(SECURITY_ATTRIBUTES);
                sat.lpSecurityDescriptor = nullptr;
                sat.bInheritHandle = FALSE;

                STARTUPINFO si;
                ZeroMemory(&si, sizeof(STARTUPINFO));
                si.cb = sizeof(STARTUPINFO);

                PROCESS_INFORMATION pi;

                // LPCTSTR lpszImageName = TEXT("C:\\Windows\\notepad.exe");
                CreateProcess(//lpszImageName, 
                    ProcImage[1], NULL, &sap, &sat, FALSE, 0, nullptr, nullptr, &si, &pi);
               /* HANDLE*/ 
                    ProcHandle[1] = pi.hProcess;                
                    ProcId[1] = pi.dwProcessId;               
                    ThreadHandle[1] = pi.hThread;                
                    ThreadId[1] = pi.dwThreadId;
                    lstrcpy(CmdParam[2], L" D:\\R1_UTF-16_LE.txt");

                CloseHandle(pi.hProcess);
                CloseHandle(pi.hThread);
            } 
            break;
            case IDM_PROC_TEXT:
            {
                WCHAR lpszFileSpec[256] = { 0 };
                
                HANDLE hFile = NULL;

                //Иницализация OPENFILENAME
                OPENFILENAME ofn;
                ZeroMemory(&ofn, sizeof(OPENFILENAMEW));
                ofn.lStructSize = sizeof(OPENFILENAMEW);
                ofn.hwndOwner = hWnd;  // hwnd – дескриптор окна–влвдельца
                ofn.lpstrFile = lpszFileSpec;               
                ofn.nMaxFile = 256;

                // Формирование массива строк шаблонов фильтра

                ofn.lpstrFilter = L"All\0*.*\0Text\0*.TXT\0";
                ofn.nFilterIndex = 1; // Индекс для текущего шаблона фильтра
                ofn.lpstrFileTitle = NULL; // Без заголовка
                ofn.nMaxFileTitle = 0;
                ofn.lpstrInitialDir = NULL; // В качестве начального текущий каталог
                ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

                /*Отображение диалогового окна*/

                if (GetOpenFileName(&ofn))
                {
                    // Калі файл выбраны, рыхтуем камандны радок для Нататніка
                    // Дадаем прабел перад шляхам
                    wsprintf(CmdParam[2], L" %s", lpszFileSpec);

                    STARTUPINFO si;
                    PROCESS_INFORMATION pi;
                    ZeroMemory(&si, sizeof(si));
                    si.cb = sizeof(si);

                    // 5. Запуск працэсу 
                    if (CreateProcess(ProcImage[2], CmdParam[2], NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi))
                    {
                        ProcHandle[2] = pi.hProcess;
                        ProcId[2] = pi.dwProcessId;
                        ThreadHandle[2] = pi.hThread;
                        ThreadId[2] = pi.dwThreadId;
                    }
                }       
                                               
            }
            break;
            case ID_TESTPROC:
            {
                wchar_t cmd[] = L"TestProc.exe";
                STARTUPINFO si;
                PROCESS_INFORMATION pi;
                ZeroMemory(&si, sizeof(si));
                si.cb = sizeof(si);

                si.dwFlags = STARTF_USEPOSITION | STARTF_USESIZE | STARTF_USESHOWWINDOW;

                // Задаем памеры і становішча 
                si.dwX = 100;          // Адступ злева
                si.dwY = 100;          // Адступ зверху
                si.dwXSize = 600;      // Шырыня
                si.dwYSize = 400;      // Вышыня
                si.wShowWindow = SW_SHOWNORMAL; // Рэжым адлюстравання


                // 5. Запуск працэсу 
                if (!CreateProcess(NULL, cmd, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi)) {
                    // Калі памылка засталася, паглядзім код памылкі праз GetLastError
                    DWORD error = GetLastError();
                    wchar_t errorMsg[100];
                    swprintf(errorMsg, 100, L"Памылка %d: Праверце, ці ляжыць TestProc.exe у папцы з праектам!", error);
                    MessageBox(hWnd, errorMsg, L"Памылка запуску", MB_OK | MB_ICONERROR);
                }
                else {
                    CloseHandle(pi.hProcess);
                    CloseHandle(pi.hThread);
                }
               
            }
            break;
            case ID_NOTEPAD_WAIT:
            {
                const wchar_t* myFile = L"D:\\R1.txt";
                wchar_t cmdLine[MAX_PATH];
                swprintf(cmdLine, MAX_PATH, L"notepad.exe %s", myFile);
                                  
                STARTUPINFO si;
                ZeroMemory(&si, sizeof(STARTUPINFO));
                si.cb = sizeof(STARTUPINFO);

                PROCESS_INFORMATION pi;
               
                if (!CreateProcess(ProcImage[1], cmdLine, NULL, NULL, FALSE, 0, nullptr, nullptr, &si, &pi))
                {
                    DWORD error = GetLastError();
                    wchar_t errorMsg[100];
                    swprintf(errorMsg, 100, L"Памылка %d!", error);
                    MessageBox(hWnd, errorMsg, L"Памылка запуску", MB_OK | MB_ICONERROR);
                   
                }
                else
                {
                    WaitForSingleObject(pi.hProcess, INFINITE);
                    MessageBox(hWnd, L"Блокнот закрыты. Зараз прачытаем файл!", L"Інфа", MB_OK);

                    // 5. Чытаем файл 
                    HANDLE hFile = CreateFile(myFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

                    if (hFile != INVALID_HANDLE_VALUE)
                    {
                        char fileBuffer[1024]; // Масіў на 1024 звычайныя сімвалы
                        
                        DWORD bytesRead = 0;                        

                        // Чытаем тэкст з файла ў наш буфер
                        if  (!ReadFile(hFile, fileBuffer, 1023, &bytesRead, NULL));
                        {
                            // Ставім "нуль" у канцы тэксту, каб MessageBox ведаў, дзе канец радка
                            fileBuffer[bytesRead] = '\0';

                            MessageBoxA(hWnd, fileBuffer, "Змесціва файла", MB_OK);

                        }
                        CloseHandle(hFile); // Абавязкова закрываем файл
                    }
                    else
                    {
                        MessageBox(hWnd, L"Не ўдалося адкрыць файл!", L"Памылка", MB_OK);
                    }
                }
               

            }
            break;
            case IDM_PROC_CALC:
            {
                STARTUPINFO si;
                ZeroMemory(&si, sizeof(STARTUPINFO));
                si.cb = sizeof(STARTUPINFO);
                PROCESS_INFORMATION pi;
                            
                
                CreateProcess(//lpszImageName, 
                    ProcImage[3], nullptr, nullptr, nullptr, FALSE, 0, nullptr, nullptr, &si, &pi);

                ProcHandle[3] = pi.hProcess;
                ProcId[3] = pi.dwProcessId;
                ThreadHandle[3] = pi.hThread;
                ThreadId[3] = pi.dwThreadId;

            } 
            break;
            case IDM_PROC_CLOSE:
            {
                TerminateProcess(ProcHandle[1], 33);
                TerminateProcess(ProcHandle[2], 55);
                TerminateProcess(ProcHandle[3], 77);
            } 
            break;
            case IDM_INFO_CURRENT:
            {
                DialogBoxParam((HINSTANCE)GetWindowLong(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_DIALOG1), hWnd, (DLGPROC)DlgInfo, 0);
            } 
            break;
            case IDM_INFO_NOTE:
            { 
                DialogBoxParam((HINSTANCE)GetWindowLong(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_DIALOG1), hWnd, (DLGPROC)DlgInfo, 1);
            } 
            break;
            case IDM_INFO_TEXT:
            { 
                DialogBoxParam((HINSTANCE)GetWindowLong(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_DIALOG1), hWnd, (DLGPROC)DlgInfo, 2);
            } 
            break;
            case IDM_INFO_CALC:
            { 
                DialogBoxParam((HINSTANCE)GetWindowLong(hWnd, GWLP_HINSTANCE), MAKEINTRESOURCE(IDD_DIALOG1), hWnd, (DLGPROC)DlgInfo, 3);
            } 
            break;



            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Добавьте сюда любой код прорисовки, использующий HDC...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}

 /*Обработчик сообщений для окна "DlgInfo".*/
INT_PTR CALLBACK DlgInfo(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{


    switch (message)
    {
    case WM_INITDIALOG:
    {
        int idx = (int)lParam;
        TCHAR buff[512]; // Буфер для тэксту
        DWORD dwExitcode = 333;
        DWORD threadExit = 333;

        // 1. Імя файла І параметры каманднага радка
        // Мы злучаем імя модуля і параметры ў адзін радок
        wsprintf(buff, TEXT("%s %s"), ProcImage[idx], CmdParam[idx]);
        SetDlgItemText(hDlg, IDC_EDIT1, buff);

        // 2. Дэскрыптар і ID працэсу
        wsprintf(buff, TEXT("Handle: %p, ID: %d"), ProcHandle[idx], ProcId[idx]);
        SetDlgItemText(hDlg, IDC_EDIT2, buff);

        // 3. Дэскрыптар і ID першаснага патоку
        wsprintf(buff, TEXT("Handle: %p, ID: %d"), ThreadHandle[idx], ThreadId[idx]);
        SetDlgItemText(hDlg, IDC_EDIT3, buff);

        // 4. Код завяршэння працэсу (GetExitCodeProcess)
       /* DWORD dwExitcode;*/
        if (!GetExitCodeProcess(ProcHandle[lParam], &dwExitcode))
        {
            //Error
            DWORD err = GetLastError();
            wsprintf(buff, TEXT("Памылка %X "), err);
        }
        else if (dwExitcode == STILL_ACTIVE)
            wsprintf(buff, TEXT("Стан — Актыўны"));
        else wsprintf(buff, TEXT("Код завяршэння %d (%X)"), dwExitcode, dwExitcode);
        SetDlgItemText(hDlg, IDC_EDIT4, buff);

        // 5. Код завяршэння патоку (GetExitCodeThread)
       /* DWORD threadExit;*/
        if (!GetExitCodeThread(ThreadHandle[lParam], &threadExit))
        {
            //Error
            DWORD err = GetLastError();
            wsprintf(buff, TEXT("Памылка %X "), err);
        }
        else if (threadExit == STILL_ACTIVE)
            wsprintf(buff, TEXT("Стан — Актыўны"));
        else wsprintf(buff, TEXT("Код завяршэння %d (%X)"), threadExit, threadExit);
        SetDlgItemText(hDlg, IDC_EDIT5, buff);

        // 6. Ідэнтыфікатар класа прыярытэту (GetPriorityClass)
        DWORD priority = GetPriorityClass(ProcHandle[idx]);
        wsprintf(buff, TEXT("Priority Class ID: 0x%X"), priority);
        SetDlgItemText(hDlg, IDC_EDIT6, buff);

        // 7. Часавыя характарыстыкі (GetProcessTimes)
        FILETIME ftCreate, ftExit, ftKernel, ftUser;
        if (GetProcessTimes(ProcHandle[idx], &ftCreate, &ftExit, &ftKernel, &ftUser))
        {
            ULARGE_INTEGER create, exit, kernel, user;
            create.LowPart = ftCreate.dwLowDateTime; 
            create.HighPart = ftCreate.dwHighDateTime;
            kernel.LowPart = ftKernel.dwLowDateTime; 
            kernel.HighPart = ftKernel.dwHighDateTime;
            user.LowPart = ftUser.dwLowDateTime;     
            user.HighPart = ftUser.dwHighDateTime;

            // Калі працэс яшчэ працуе, бярэм бягучы час для разліку жыцця
            if (dwExitcode == STILL_ACTIVE) {
                SYSTEMTIME st; 
                GetSystemTime(&st);
                SystemTimeToFileTime(&st, &ftExit);
            }
            exit.LowPart = ftExit.dwLowDateTime; 
            exit.HighPart = ftExit.dwHighDateTime;

            ULONGLONG life = (exit.QuadPart - create.QuadPart) / 10000;
            ULONGLONG kTime = kernel.QuadPart / 10000;
            ULONGLONG uTime = user.QuadPart / 10000;
            ULONGLONG idle = life - (kTime + uTime);

            wsprintf(buff, TEXT("Жыццё: %I64u мс\r\nЯдро: %I64u мс\r\nКарыстальнік: %I64u мс\r\nПрастой: %I64u мс"),
                life, kTime, uTime, idle);
            SetDlgItemText(hDlg, IDC_EDIT7, buff);
        }
        else
        {
            wsprintf(buff, TEXT("Памылка GetProcessTimes: %d"), GetLastError());
            SetDlgItemText(hDlg, IDC_EDIT7, buff);

            return (INT_PTR)TRUE;
        }
    }
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
    
}

