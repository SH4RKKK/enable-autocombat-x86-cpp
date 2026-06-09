#include <windows.h>

int HookLengthACX86 = 6;
long long ACX86Address = 0x0; //Target address here
long long ReturnACX86Address = ACX86Address + HookLengthACX86;

bool Hook(void* toHook, void* ourFunct, int len) {
    if (len < 5) {
        return false;
    }

    DWORD curProtection;
    VirtualProtect(toHook, len, PAGE_EXECUTE_READWRITE, &curProtection);

    memset(toHook, 0x90, len);

    DWORD relativeAddress = ((DWORD)ourFunct - (DWORD)toHook) - 5;

    *(BYTE*)toHook = 0xE9;
    *(DWORD*)((DWORD)toHook + 1) = relativeAddress;

    DWORD temp;
    VirtualProtect(toHook, len, curProtection, &temp);

    return true;
}

void __declspec(naked) ASSEMBLEGANG()
{
    __asm
    {
        push ebp
        mov ebp, esp
        sub esp, 0x08
        mov eax, 0xC8
        mov esp, ebp
        pop ebp
        ret 0x0004
        jmp [ReturnACX86Address]
    }
}

DWORD WINAPI MainThread(LPVOID param)
{

    Hook((void*)ACX86Address, ASSEMBLEGANG, HookLengthACX86);

    while (true)
    {
        if (GetAsyncKeyState(VK_NUMPAD9))
        {
            break;
        }
        Sleep(100);
    }

    FreeLibraryAndExitThread((HMODULE)param, 0);

    return 0;
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  dwReason,
                       LPVOID lpReserved
                     )
{
    switch (dwReason)
    {
    case DLL_PROCESS_ATTACH:
        CreateThread(0, 0, MainThread, hModule, 0, 0);
        break;
    }
    return TRUE;
}
