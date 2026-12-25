// H2H Real: keeps m_bEnableH2HReal (player pawn +A28, mask 2) on. F8 toggles.
// Camera hook approach from ThirteenAG's WidescreenFixesPack (FusionFix).
#include <windows.h>
#include <cstdio>
#include <cstdint>
#include <cstring>
#include "MinHook.h"

using SceneNodeFn = void* (__fastcall*)(void*, void*, uintptr_t, void*, float, float, float, int, int, int, float);
static SceneNodeFn original = nullptr;
static char logPath[MAX_PATH];

static void Log(const char* fmt, ...) {
    FILE* f = fopen(logPath, "a");
    if (!f) return;
    va_list args; va_start(args, fmt); vfprintf(f, fmt, args); va_end(args);
    fputc('\n', f); fclose(f);
}

static bool Readable(uintptr_t p, size_t n) { return p > 0x10000 && !IsBadReadPtr((void*)p, n); }

static void* __fastcall Detour(void* node, void* edx, uintptr_t viewport, void* actor,
                               float x, float y, float z, int pitch, int yaw, int roll, float fov) {
    static uintptr_t lastPawn = 0;
    static bool enabled = true, keyWasDown = false;
    if (Readable(viewport + 0x30, 4)) {
        uintptr_t owner = *(uintptr_t*)(viewport + 0x30);
        // only the view built from the player's own camera
        if (Readable(owner, 0x38C) && !memcmp((void*)(owner + 0x94), &x, 4) &&
            !memcmp((void*)(owner + 0x98), &y, 4) && !memcmp((void*)(owner + 0x9C), &z, 4)) {
            uintptr_t pawn = *(uintptr_t*)(owner + 0x388);
            // only touch the player class seen in testing
            if (Readable(pawn, 0xA2C) && *(uint32_t*)pawn == 0x00FFF134) {
                DWORD pid = 0;
                GetWindowThreadProcessId(GetForegroundWindow(), &pid);
                bool down = pid == GetCurrentProcessId() && (GetAsyncKeyState(VK_F8) & 0x8000);
                if (down && !keyWasDown) {
                    enabled = !enabled;
                    Log("H2H Real %s", enabled ? "on" : "off");
                }
                keyWasDown = down;
                uint32_t& flags = *(uint32_t*)(pawn + 0xA28);
                flags = enabled ? (flags | 2u) : (flags & ~2u);
                if (pawn != lastPawn) {
                    lastPawn = pawn;
                    Log("pawn %08X  +A28 %08X", (unsigned)pawn, (unsigned)flags);
                }
            }
        }
    }
    return original(node, edx, viewport, actor, x, y, z, pitch, yaw, roll, fov);
}

static uint8_t* Find(const char* sig) {
    uint8_t* base = (uint8_t*)GetModuleHandleA(nullptr);
    auto nt = (IMAGE_NT_HEADERS*)(base + ((IMAGE_DOS_HEADER*)base)->e_lfanew);
    int bytes[64], n = 0;
    for (const char* p = sig; *p;) {
        if (*p == ' ') { p++; continue; }
        if (*p == '?') { bytes[n++] = -1; p++; continue; }
        bytes[n++] = (int)strtol(p, (char**)&p, 16);
    }
    for (uint8_t* a = base; a < base + nt->OptionalHeader.SizeOfImage;) {
        MEMORY_BASIC_INFORMATION m;
        if (!VirtualQuery(a, &m, sizeof m)) break;
        uint8_t* end = (uint8_t*)m.BaseAddress + m.RegionSize;
        if (m.State == MEM_COMMIT && (m.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)))
            for (uint8_t* c = a; c + n <= end; c++) {
                int i = 0;
                while (i < n && (bytes[i] < 0 || c[i] == bytes[i])) i++;
                if (i == n) return c;
            }
        a = end;
    }
    return nullptr;
}

static DWORD WINAPI Start(void*) {
    Log("plugin loaded");
    // the game's code is only readable after it unpacks itself, so keep trying
    for (int tries = 0; tries < 120; tries++, Sleep(500)) {
        uint8_t* f = Find("55 8B EC 53 56 57 FF 75 08 8B D9 E8 ? ? ? ? 8D BB 60 02 00 00 8D 75 10 A5 A5");
        if (!f) continue;
        if (MH_Initialize() == MH_OK && MH_CreateHook(f, (void*)Detour, (void**)&original) == MH_OK &&
            MH_EnableHook(f) == MH_OK)
            Log("camera hooked at %08X", (unsigned)(uintptr_t)f);
        else
            Log("hook failed");
        return 0;
    }
    Log("camera function not found");
    return 0;
}

BOOL WINAPI DllMain(HINSTANCE self, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(self);
        GetModuleFileNameA(self, logPath, MAX_PATH);
        strcpy(strrchr(logPath, '.'), ".log");
        CloseHandle(CreateThread(nullptr, 0, Start, nullptr, 0, nullptr));
    }
    return TRUE;
}
