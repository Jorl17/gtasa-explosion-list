/* AppRecipes.ExplosionList.asi 1.0.0: keeps the explosion list of GTA San Andreas 1.0 US at its original address.
 *
 * The game has its 16 explosions in a fixed array at 0xC88950 (CExplosion::aExplosions). With Explosions set in Open
 * Limit Adjuster, the array is somewhere else and the memory at 0xC88950 stays empty. Mods that read the original
 * address, such as Explosion Shockwave, Proper Shaders and Alek's DualSense SA, then never see an explosion.
 *
 * After the game updates its explosions, once per frame, we copy the first 16 to the original address. The game takes
 * the first free place for a new explosion, so an explosion is only missing from the copy when 16 others are active.
 * We read the address of the real array from the game code in every frame, because it can change when the array grows.
 *
 * AppRecipes.ExplosionList.log, next to the .asi, has one line at the start and one for each new address. */

#include <windows.h>
#include "plugin_log.h"
#include <stdint.h>
#include <string.h>

#define ORIGINAL_LIST 0xC88950u
#define LIST_SIZE (16u * 0x7Cu)
#define ADD_LIST 0x736ACFu    /* add esi, <address of the array>, in CExplosion::AddExplosion */
#define UPDATE_CALL 0x73A365u /* call CExplosion::Update, in CWeapon::UpdateWeapons */

static char g_log_path[MAX_PATH];
static void(__cdecl *g_update)(void);
static uint32_t g_seen = ORIGINAL_LIST; /* the last address we found in the game code */
static uint32_t g_list = ORIGINAL_LIST; /* the array we copy from, or the original for no copy */

static void log_line(const char *format, ...) {
    va_list args;
    va_start(args, format);
    plugin_log_v(g_log_path, format, args);
    va_end(args);
}

static int readable(uint32_t at, uint32_t size) {
    MEMORY_BASIC_INFORMATION info;
    if (!VirtualQuery((const void *)at, &info, sizeof info) || info.State != MEM_COMMIT) return 0;
    if (info.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return 0;
    return at + size <= (uint32_t)(uintptr_t)info.BaseAddress + info.RegionSize;
}

static void __cdecl update_and_copy(void) {
    g_update();
    const uint8_t *code = (const uint8_t *)ADD_LIST;
    uint32_t list;
    memcpy(&list, code + 2, 4);
    if (list != g_seen) {
        int known = code[0] == 0x81 && code[1] == 0xC6 && readable(list, LIST_SIZE);
        log_line(known ? "The explosion list is at %08X." : "The explosion list at %08X cannot be read: not copying.", list);
        g_seen = list;
        g_list = known ? list : ORIGINAL_LIST;
    }
    if (g_list != ORIGINAL_LIST) memcpy((void *)ORIGINAL_LIST, (const void *)g_list, LIST_SIZE);
}

static void install(void) {
    uint8_t *call = (uint8_t *)UPDATE_CALL;
    int32_t distance;
    DWORD old;
    if (*call != 0xE8 || !VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old)) {
        log_line("1.0.0 off: the code of the game is different at this place.");
        return;
    }
    memcpy(&distance, call + 1, 4);
    g_update = (void(__cdecl *)(void))(UPDATE_CALL + 5 + (uint32_t)distance);
    distance = (int32_t)((uint32_t)(uintptr_t)update_and_copy - (UPDATE_CALL + 5));
    memcpy(call + 1, &distance, 4);
    VirtualProtect(call, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), call, 5);
    log_line("1.0.0 on.");
}

BOOL WINAPI DllMain(HINSTANCE module, DWORD reason, LPVOID reserved) {
    (void)reserved;
    if (reason == DLL_PROCESS_ATTACH) {
        GetModuleFileNameA(module, g_log_path, sizeof g_log_path - 4);
        char *dot = strrchr(g_log_path, '.');
        strcpy(dot ? dot : g_log_path + strlen(g_log_path), ".log");
        install();
    }
    return TRUE;
}
