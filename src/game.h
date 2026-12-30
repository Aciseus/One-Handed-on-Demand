// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 Aciseus
#pragma once
#include <windows.h>
#include <cstdint>
#include <cstring>

// ---- Mod Loader ----
#define FROM_LOADER extern "C" __declspec(dllimport)
FROM_LOADER void scriptRegister(HMODULE mod, void (*script)());
FROM_LOADER void scriptUnregister(HMODULE mod);
FROM_LOADER void scriptWait(DWORD milliseconds);
FROM_LOADER void unloadHandlerRegister(HMODULE mod, void (*beforeUnload)());
FROM_LOADER void logLine(const char* text);
FROM_LOADER uint32_t getGameVersion();
FROM_LOADER void* getGameBase();
FROM_LOADER BOOL memRead(const void* from, void* to, size_t size);
FROM_LOADER int hookInstall(HMODULE mod, void* function, void* instead, void** before, const void* start, int startSize);
FROM_LOADER BOOL hookRemove(int hook);
FROM_LOADER void nativeInit(uint64_t question);
FROM_LOADER void nativePush64(uint64_t cell);
FROM_LOADER uint64_t* nativeCall();
#undef FROM_LOADER

// ---- Questions To The Game ----
typedef uint32_t Hash;

struct Entity {
    uint64_t cells[2];
    bool valid() const { return (cells[0] | cells[1]) != 0; }
    bool operator==(const Entity& other) const = default;
};
static_assert(sizeof(Entity) == 16);

class Question {
    uint64_t* answer = nullptr;
    static void give(const Entity& e) { nativePush64(e.cells[0]), nativePush64(e.cells[1]); }
    static void give(uint32_t number) { nativePush64(number); }
    static void give(uint64_t* room) { nativePush64(reinterpret_cast<uintptr_t>(room)); }

public:
    template <typename... Given> explicit Question(uint64_t id, const Given&... given) { nativeInit(id), (give(given), ...), answer = nativeCall(); }
    Hash number() const { return answer ? Hash(answer[0]) : 0; }
    bool yes() const { return number() != 0; }
    Entity entity() const { return answer ? Entity{answer[0], answer[1]} : Entity{}; }
};

inline Entity thePlayer() { return Question(0x6471F11FF69D8A77).entity(); }
inline bool exists(const Entity& e) { return Question(0xD1F0E9882BD42914, e).yes(); }
inline bool isDead(const Entity& e) { return Question(0x18AFB44582A4E077, e).yes(); }
inline bool isInVehicle(const Entity& who) { return Question(0xE2DA35F466854298, who, 0u, 0u, 0u).yes(); }
inline bool isArmed(const Entity& who, uint32_t with) { return Question(0xF5C1568E3496F097, who, with).yes(); }
inline Hash groupOf(Hash gun) { return Question(0xAE6600DA1235EB35, gun).number(); }
inline bool isOneHanded(Hash gun) { return Question(0x478505F826AA011B, gun).yes(); }
inline Entity gunObject(const Entity& who) { return Question(0x650F4A03C4C6F56C, who, 0u).entity(); }
inline Entity inLeftHand(const Entity& who) { return Question(0xECDA45FE2912BC38, who).entity(); }
inline Hash gunOfPerson(const Entity& who) { uint64_t gun = 0; Question(0x465FE2ABC5781BB4, who, &gun, 0u, 0u); return Hash(gun); }