#include "pch.h"
#include <windows.h>
#include <tchar.h>


DWORD GetControlSum(PBYTE pMem, DWORD dwCount) {
    DWORD dwCS = 0;
    DWORD dwFull = dwCount / 4;
    PDWORD p32Mem = (PDWORD)pMem;
    for (DWORD i = 0; i < dwFull; ++i) dwCS += p32Mem[i];
    DWORD dwNotFull = dwCount % 4;
    if (dwNotFull) {
        pMem += dwFull * 4;
        DWORD dwNumber = 0;
        memcpy(&dwNumber, pMem, dwNotFull);
        dwCS += dwNumber;
    }
    return dwCS;
}

BOOL VerifySelfControlSum() {
    TCHAR szDllPath[MAX_PATH];

    if (GetModuleFileName(GetModuleHandle(_T("MyLibrary.dll")), szDllPath, MAX_PATH) == 0) {
        return FALSE;
    }

    HANDLE hFile = CreateFile(szDllPath, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (hFile == INVALID_HANDLE_VALUE) return FALSE;

    DWORD dwFileSize = GetFileSize(hFile, 0);
    if (dwFileSize == INVALID_FILE_SIZE || dwFileSize < sizeof(DWORD)) {
        CloseHandle(hFile);
        return FALSE;
    }

    DWORD dwDataSize = dwFileSize - sizeof(DWORD);
    PBYTE pMem = new BYTE[dwFileSize];
    DWORD dwBytesRead;

    if (!ReadFile(hFile, pMem, dwFileSize, &dwBytesRead, 0) || dwBytesRead != dwFileSize) {
        delete[] pMem;
        CloseHandle(hFile);
        return FALSE;
    }
    CloseHandle(hFile);

    DWORD dwSavedCS = *(DWORD*)(pMem + dwDataSize);

    DWORD dwCalcCS = GetControlSum(pMem, dwDataSize);

    delete[] pMem;

    return (dwSavedCS == dwCalcCS);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD ul_reason_for_call, LPVOID lpReserved) {
    switch (ul_reason_for_call) {
    case DLL_PROCESS_ATTACH:
        if (!VerifySelfControlSum()) {
            MessageBox(NULL, _T("Критична помилка: Контрольна сума DLL пошкоджена або не підписана!"),
                _T("Помилка цілісності"), MB_OK | MB_ICONERROR);
            return FALSE;
        }
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

extern "C" __declspec(dllexport) void HelloWorld() {
    MessageBox(NULL, _T("DLL успішно завантажено та перевірено!"), _T("Успіх"), MB_OK | MB_ICONINFORMATION);
}