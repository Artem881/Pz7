#include <windows.h>
#include <tchar.h>
#include <stdio.h>

typedef void (*PFN_HelloWorld)();

int _tmain() {
    _tprintf(_T("Спроба динамічного завантаження MyLibrary.dll...\n"));

    HMODULE hDll = LoadLibrary(_T("MyLibrary.dll"));

    if (hDll == NULL) {
        _tprintf(_T("Критична помилка: Не вдалося завантажити DLL! Дія DllMain заблокована через невідповідність КС.\n"));
        return 1;
    }

    _tprintf(_T("Бібліотеку успішно завантажено в процес!\n"));

    PFN_HelloWorld pfn = (PFN_HelloWorld)GetProcAddress(hDll, "HelloWorld");
    if (pfn) {
        pfn();
    }

    FreeLibrary(hDll);
    return 0;
}