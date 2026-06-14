#include <windows.h>
#include <tchar.h>
#include <stdio.h>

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

int _tmain(int argc, TCHAR* argv[]) {
    if (argc < 2) {
        _tprintf(_T("Використання: SignDLL.exe <шлях_до_dll> [mode: 0-new, 1-update]\n"));
        return 1;
    }

    LPCTSTR fName = argv[1];
    BOOL bUpdateMode = (argc > 2 && _ttoi(argv[2]) == 1);

    HANDLE hFile = CreateFile(fName, GENERIC_READ | GENERIC_WRITE, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0);
    if (hFile == INVALID_HANDLE_VALUE) {
        _tprintf(_T("Помилка: Не вдалося відкрити файл %s\n"), fName);
        return 1;
    }

    DWORD dwSize = GetFileSize(hFile, 0);
    if (dwSize == INVALID_FILE_SIZE || dwSize < 4) {
        CloseHandle(hFile);
        return 1;
    }

    DWORD dwDataSize = bUpdateMode ? (dwSize - sizeof(DWORD)) : dwSize;

    PBYTE pMem = new BYTE[dwDataSize];
    DWORD dwCount;

    if (!ReadFile(hFile, pMem, dwDataSize, &dwCount, 0) || dwCount != dwDataSize) {
        _tprintf(_T("Помилка читання.\n"));
        delete[] pMem;
        CloseHandle(hFile);
        return 1;
    }

    DWORD dwCS = GetControlSum(pMem, dwDataSize);
    delete[] pMem;

    if (bUpdateMode) {
        SetFilePointer(hFile, dwDataSize, 0, FILE_BEGIN);
    }
    else {
        SetFilePointer(hFile, 0, 0, FILE_END);
    }

    if (WriteFile(hFile, &dwCS, sizeof(dwCS), &dwCount, 0)) {
        _tprintf(_T("Контрольну суму [0x%X] успішно записано у файл!\n"), dwCS);
    }
    else {
        _tprintf(_T("Помилка запису.\n"));
    }

    CloseHandle(hFile);
    return 0;
}