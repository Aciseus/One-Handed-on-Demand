// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 The One Handed Hipfire authors
#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <intrin.h>
#include <iterator>
#include <string>
#include <utility>
#include <vector>
#include "sdk/natives.h"

// ---- What The Mod Knows Of Game Build 1.0.2.1 ----

static const uint32_t kBuild = 1794606036;

struct Target { uintptr_t at; int moved, size; std::array<unsigned char, 29> start; };

// Chooses with how many hands the player holds the gun, once per update.
static const Target kGrip = {0xF40380, 6, 29, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x58, 0x4C, 0x8B, 0x79, 0x08, 0x49, 0x89, 0xD5, 0x44, 0x89, 0xC5, 0x48, 0x89, 0xCE}};
// Answers whether the player fires from the hip while the aim button is held.
static const Target kFromHip = {0x1241980, 7, 22, {0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x20, 0x48, 0x85, 0xC9, 0x74, 0x12, 0x48, 0x89, 0xCE, 0x8B, 0x89, 0x9C, 0x00, 0x00, 0x00, 0xE8}};
// Answers whether a shot without aiming takes the aiming stance and not the one from the hip.
static const Target kToAim = {0x2C7BD90, 6, 28, {0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x8B, 0x41, 0x08, 0x48, 0x89, 0xCE, 0x8B, 0x88, 0x9C, 0x00, 0x00, 0x00, 0xE8, 0x98, 0x2C, 0x1F, 0x02, 0x48, 0x85, 0xC0, 0x74}};
// Answers whether a character number is the player.
static const Target kIsPlayer = {0x5440DC0, 0, 8, {0x56, 0x48, 0x83, 0xEC, 0x20, 0x89, 0xCE, 0xE8}};
// Tells the choice of the pose with how many hands the gun is held, but only in a few weapon states, not while aiming.
static const Target kPose = {0x700390, 6, 29, {0x41, 0x57, 0x41, 0x56, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x60, 0x89, 0xD3, 0xE8, 0xBB, 0x76, 0x6B, 0x04, 0x8B, 0xB8, 0x9C, 0x00, 0x00, 0x00, 0x89, 0xF9}};
// Fills in what one of the game's tables asks about a person, before the answer is looked up in it.
static const Target kAsk = {0x365E920, 6, 29, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00, 0x44, 0x8B, 0xB9, 0x98, 0x00, 0x00, 0x00, 0x41, 0x8D, 0x47, 0xFF}};
// Puts the left hand on the gun.
static const Target kLeftHand = {0x43C2100, 6, 28, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x81, 0xEC, 0x38, 0x02, 0x00, 0x00, 0xC5, 0x78, 0x29, 0xB4, 0x24, 0x20, 0x02, 0x00, 0x00}};
// What the mod asks the game itself: the person of a part, their weapons, the player's data, one bit of a condition, one more condition.
static const uintptr_t kPersonOf = 0x4DB7A60, kWeaponsOf = 0x51CADA0, kPlayerOf = 0x4D9F7C0, kSetBit = 0x53A0550, kAddCondition = 0x5392FB0, kAllAngles = 0x61668D0;
// The arms of a person, and the game's store of tables.
static const uintptr_t kArmsOf = 0x4F12500, kTables = 0xA952388;

// The table that says which poses there are for a gun ("weaponsweeps"). The twelfth thing it asks is what else the hands are doing. For
// "nothing" a rifle, a shotgun or a submachine gun only gets poses with both hands; for "carrying" it gets the ones for one hand.
static const uint32_t kPoseTable = 0xCDF20891, kNothing = 0xE4DF46D5, kCarrying = 0x59AF33BB;
static const unsigned kHandsAsked = 11;

static const uint32_t kOneHanded = 0x621CB850;
static const uint32_t kHold = 0x981F195B;
// Hold, then Aim, AimSupp, AimRelaxed, AimPassive, AimPrimed, two without a known name, ReadyFire, ReadyFireSupp, ReadyAim,
// ReadyAimSupp, AimScope, ReadyFireScope. Not the reload states: those need both hands.
static const struct { uint32_t state; const char* name; } kStates[] = {
    {kHold, "carrying"}, {0xB01E2F36, "aiming"}, {0x685AA5CD, "firing"}, {0x374DA6E4, "aiming, relaxed"}, {0xEB797090, "aiming, passive"},
    {0x9340093C, "aiming, primed"}, {0xD6EA9657, "D6EA9657"}, {0x2739E59B, "2739E59B"}, {0xEC779593, "getting ready to fire"}, {0x414A6D43, "getting ready to fire on"},
    {0x3741840E, "getting ready to aim"}, {0xEA351A7B, "getting ready to aim on"}, {0x1F007C10, "aiming through the scope"}, {0x09239338, "getting ready to fire through the scope"}};

static const Hash kPistol = 0x18D5FA97, kStunGun = 0x29268262, kHeavy = 0xA27A4F9F, kThrown = 0x5C4C5883, kMelee = 0xD49321D4, kSniper = 0xB7BBD827;

// ---- State ----

static HMODULE self;

enum Mode { Normal, OneHand, TwoHands };
struct Bind { DWORD key = 0; bool ctrl = false, shift = false, alt = false; };

static wchar_t ini[MAX_PATH];
static struct Settings {
    Bind key{VK_F3}, normalKey;
    int start = Normal;
    bool whenHandBusy = true, pistolsFromHip = true, pistolsTwoHands = true;
} set;
static Mode mode = Normal;

static std::atomic<bool> oneHand, handFree, fromHip, toAim, carry, aimToo, leaving;
static std::atomic<int> inside;
static std::atomic<unsigned> hipped, aimed, armLeft, posed[std::size(kStates)], asked[std::size(kStates)];
static std::atomic<uint32_t> otherState, otherUse;  // the last state that was left alone while one hand was on; what the hands were doing
struct Inside { Inside() { ++inside; } ~Inside() { --inside; } };

template <typename... A>
static void log(const char* format, A... args) {
    char text[256];
    std::snprintf(text, sizeof text, format, args...);
    logLine(text);
}

static char* game(uintptr_t at) { return static_cast<char*>(getGameBase()) + at; }

static bool known(const Target& f) {
    unsigned char now[sizeof f.start];
    return memRead(game(f.at), now, f.size) && !memcmp(now, f.start.data(), f.size);
}

// ---- Hooks: the loader's, or the mod's own where the loader has none ----

static struct Jump { LONG64* at; LONG64 was, is; } jumps[6];
static int jumpCount, loadersHooks[6], loadersCount;
static SRWLOCK jumpLock = SRWLOCK_INIT;

static char* pageNear(char* at) {
    const intptr_t step = 0x10000, reach = 0x7FF00000 - 0x10000000;
    char* const from = at - uintptr_t(at) % step;
    for (const int way : {-1, 1}) {
        MEMORY_BASIC_INFORMATION i;
        for (char* p = from; (p - from) * way < reach && p > reinterpret_cast<char*>(step) && VirtualQuery(p, &i, sizeof i);) {
            if (i.State == MEM_FREE) {
                if (void* page = VirtualAlloc(p, 4096, MEM_RESERVE | MEM_COMMIT, PAGE_EXECUTE_READWRITE)) return static_cast<char*>(page);
                p += way * step;
            } else {
                char* const end = static_cast<char*>(i.BaseAddress) + i.RegionSize + step - 1;
                p = way < 0 ? static_cast<char*>(i.AllocationBase) - step : end - uintptr_t(end) % step;
            }
        }
    }
    return nullptr;
}

static std::vector<HANDLE> otherThreads() {
    typedef LONG(NTAPI * GetNextThread)(HANDLE process, HANDLE after, ACCESS_MASK access, ULONG attributes, ULONG flags, HANDLE * next);
    static const auto next = reinterpret_cast<GetNextThread>(GetProcAddress(GetModuleHandleW(L"ntdll.dll"), "NtGetNextThread"));
    std::vector<HANDLE> threads;
    HANDLE own = nullptr;
    for (HANDLE t = nullptr; next && next(GetCurrentProcess(), t, THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION, 0, 0, &t) >= 0;)
        if (GetThreadId(t) == GetCurrentThreadId()) own = t;
        else threads.push_back(t);
    if (own) CloseHandle(own);
    return threads;
}

static bool changeStart(const Jump& j) {
    DWORD protection;
    if (!VirtualProtect(j.at, sizeof j.is, PAGE_EXECUTE_READWRITE, &protection)) return false;
    bool done = false, again = true;
    for (int i = 0; i < 200 && again; ++i) {
        if (i) Sleep(1);
        std::vector<HANDLE> threads = otherThreads();
        again = false;
        for (HANDLE& t : threads) {
            if (SuspendThread(t) == DWORD(-1)) { CloseHandle(t), t = nullptr; continue; }
            CONTEXT c;
            c.ContextFlags = CONTEXT_CONTROL;
            again |= !GetThreadContext(t, &c) || (c.Rip > uintptr_t(j.at) && c.Rip < uintptr_t(j.at) + 5);
        }
        if (!again) done = InterlockedCompareExchange64(j.at, j.is, j.was) == j.was;
        for (const HANDLE t : threads) if (t) ResumeThread(t);
        for (const HANDLE t : threads) if (t) CloseHandle(t);
    }
    VirtualProtect(j.at, sizeof j.is, protection, &protection);
    FlushInstructionCache(GetCurrentProcess(), j.at, sizeof j.is);
    return done;
}

static bool jumpInstall(const Target& f, void* with, std::atomic<void*>& original) {
    static char* page;
    static const unsigned char jump[] = {0xFF, 0x25, 0, 0, 0, 0};
    char* const at = game(f.at);
    if (!known(f)) return false;
    bool done = false;
    AcquireSRWLockExclusive(&jumpLock);
    if (!leaving && jumpCount < int(std::size(jumps)) && (page || (page = pageNear(at)))) {
        char* const relay = page + 64 * jumpCount;
        char* const own = relay + 16;
        const char* const back = at + f.moved;
        memcpy(relay, jump, sizeof jump), memcpy(relay + sizeof jump, &with, sizeof with);
        memcpy(own, at, f.moved), memcpy(own + f.moved, jump, sizeof jump), memcpy(own + f.moved + sizeof jump, &back, sizeof back);
        FlushInstructionCache(GetCurrentProcess(), relay, 64);
        const ptrdiff_t distance = relay - (at + 5);
        const int32_t jumped = int32_t(distance);
        Jump& j = jumps[jumpCount];
        j.at = reinterpret_cast<LONG64*>(at);
        memcpy(&j.was, at, sizeof j.was);
        j.is = j.was;
        reinterpret_cast<unsigned char*>(&j.is)[0] = 0xE9, memcpy(reinterpret_cast<char*>(&j.is) + 1, &jumped, sizeof jumped);
        if (jumped == distance) {
            original = own;
            if (changeStart(j)) ++jumpCount, done = true;
        }
    }
    ReleaseSRWLockExclusive(&jumpLock);
    return done;
}

static void hooksRemove() {
    AcquireSRWLockExclusive(&jumpLock);
    while (loadersCount > 0) hookRemove(loadersHooks[--loadersCount]);
    while (jumpCount > 0) {
        const Jump& j = jumps[--jumpCount];
        DWORD protection;
        const bool open = VirtualProtect(j.at, sizeof j.was, PAGE_EXECUTE_READWRITE, &protection);
        HMODULE stays;
        if (!open || InterlockedCompareExchange64(j.at, j.was, j.is) != j.is)
            GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_PIN | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&hooksRemove), &stays);
        if (open) VirtualProtect(j.at, sizeof j.was, protection, &protection);
        FlushInstructionCache(GetCurrentProcess(), j.at, sizeof j.was);
    }
    ReleaseSRWLockExclusive(&jumpLock);
    // The game may still be inside one of the mod's functions: the DLL has to stay until it is out.
    for (int i = 0; i < 300 && inside; ++i) Sleep(10);
    Sleep(50);
}

static bool hook(const Target& f, void* with, std::atomic<void*>& original) {
    void* loaders = nullptr;
    const int id = hookInstall(self, game(f.at), with, &loaders, f.start.data(), f.size);
    if (id > 0 && loaders) return original = loaders, loadersHooks[loadersCount++] = id, true;
    return jumpInstall(f, with, original);
}

template <typename F>
static F own(const std::atomic<void*>& function) {
    void* f;
    while (!(f = function)) SwitchToThread();
    return reinterpret_cast<F>(f);
}

// ---- The Places In The Game ----

static bool isPlayer(const char* person) {
    typedef unsigned char (*IsPlayer)(uint32_t);
    return person && reinterpret_cast<IsPlayer>(game(kIsPlayer.at))(*reinterpret_cast<const uint32_t*>(person + 0x9C));
}

// The place of the weapon state in the list, or -1 where the gun is left to the game.
static int counts(uint32_t state) {
    if (state == kHold) return carry ? 0 : -1;
    for (int i = 1; aimToo && i < int(std::size(kStates)); ++i) if (kStates[i].state == state) return i;
    otherState = state;
    return -1;
}

// The same for the state the player is in now.
static int countsNow(uint32_t who) {
    const char* const player = reinterpret_cast<const char* (*)(uint32_t)>(game(kPlayerOf))(who);
    const char* const state = player ? *reinterpret_cast<const char* const*>(player + 0x1EB0) : nullptr;
    return state ? counts(*reinterpret_cast<const uint32_t*>(state + 0xE8)) : -1;
}

static uint32_t numberOf(const char* person) { return *reinterpret_cast<const uint32_t*>(person + 0x9C); }

typedef uintptr_t (*Grip)(char*, char*, uintptr_t);
static std::atomic<void*> grip;
static uintptr_t gripSeen(char* weapons, char* state, uintptr_t how) {
    const Inside in;
    const uintptr_t result = own<Grip>(grip)(weapons, state, how);
    if (oneHand && state && isPlayer(reinterpret_cast<const char*>(*reinterpret_cast<const uintptr_t*>(weapons + 8) & ~uintptr_t(15))) &&
        counts(*reinterpret_cast<const uint32_t*>(state + 0xE8)) >= 0) {
        *reinterpret_cast<uint32_t*>(weapons + 0x17FC) = kOneHanded;
        *reinterpret_cast<uint32_t*>(weapons + 0x1808) = 2;
    }
    return result;
}

typedef uintptr_t (*FromHip)(const char*);
static std::atomic<void*> hip;
static uintptr_t fromHipSeen(const char* person) {
    const Inside in;
    if (fromHip && isPlayer(person)) return ++hipped, 1;
    return own<FromHip>(hip)(person);
}

typedef uintptr_t (*ToAim)(const char*);
static std::atomic<void*> aim;
static uintptr_t toAimSeen(const char* control) {
    const Inside in;
    const char* const person = *reinterpret_cast<const char* const*>(control + 8);
    // Where the game itself wants a shot from the hip, it stays one.
    if (toAim && isPlayer(person) && !(own<FromHip>(hip)(person) & 0xFF)) return ++aimed, 1;
    return own<ToAim>(aim)(control);
}

// One condition for the choice of the pose, as the game keeps them. Where two contradict each other the higher rank wins. The rank
// is a place in a table of the game with four entries, so there is nothing above 3. The game itself uses 1 and 2 for the hands.
static const int kHighestRank = 3;
struct Condition { float from, to; uint32_t until, kind, source; int rank; uint32_t is[3], more[3]; float weight; };
static_assert(sizeof(Condition) == 0x34);

typedef void (*Pose)(char*, char);
static std::atomic<void*> pose;
static void poseSeen(char* part, char how) {
    const Inside in;
    own<Pose>(pose)(part, how);
    if (!oneHand) return;
    const char* const person = reinterpret_cast<const char* (*)(char*)>(game(kPersonOf))(part);
    if (!isPlayer(person)) return;
    char* const weapons = reinterpret_cast<char* (*)(uint32_t)>(game(kWeaponsOf))(numberOf(person));
    const int at = weapons ? countsNow(numberOf(person)) : -1;
    if (at < 0) return;
    Condition c{};
    memcpy(&c.from, game(kAllAngles), 8);
    c.kind = 6, c.source = 1, c.rank = kHighestRank;
    reinterpret_cast<void (*)(uint32_t*, uint32_t, uint32_t, bool)>(game(kSetBit))(c.is, 4, 0, true);  // the number of hands: one
    reinterpret_cast<void (*)(char*, Condition*, int)>(game(kAddCondition))(weapons + 0x1750, &c, 1);
    ++posed[at];
}

static const char* poseTable() {
    struct Entry { uint32_t name; const char* table; };
    const char* const tables = *reinterpret_cast<const char* const*>(game(kTables));
    const Entry* const e = tables ? *reinterpret_cast<const Entry* const*>(tables + 0x98) : nullptr;
    for (unsigned i = 0; e && i < *reinterpret_cast<const uint16_t*>(tables + 0xA0); ++i) if (e[i].name == kPoseTable && e[i].table) return e[i].table + 0x50;
    return nullptr;
}

struct Asked { uint32_t room, count, is[18]; };
typedef uintptr_t (*Ask)(const char*, const char*, Asked*, char);
static std::atomic<void*> ask;
static uintptr_t askSeen(const char* table, const char* about, Asked* what, char onlyMissing) {
    const Inside in;
    const uintptr_t result = own<Ask>(ask)(table, about, what, onlyMissing);
    if (!handFree || table != poseTable() || what->count <= kHandsAsked) return result;
    const char* const person = *reinterpret_cast<const char* const*>(about + 0x20);
    const int at = isPlayer(person) ? countsNow(numberOf(person)) : -1;
    if (at < 0) return result;
    uint32_t& hands = what->is[kHandsAsked];
    if (hands == kNothing) hands = kCarrying, ++asked[at];
    else if (hands && hands != kCarrying) otherUse = hands;
    return result;
}

typedef uintptr_t (*LeftHand)(const char*, void*);
static std::atomic<void*> leftHand;
static uintptr_t leftHandSeen(const char* person, void* how) {
    const Inside in;
    const LeftHand original = own<LeftHand>(leftHand);
    char* const arms = oneHand && isPlayer(person) && countsNow(numberOf(person)) >= 0 ? reinterpret_cast<char* (*)(uint32_t)>(game(kArmsOf))(numberOf(person)) : nullptr;
    if (!arms) return original(person, how);
    // The game's own switch for "not now": it is asked for at the start of the function, and only for this one call.
    uint32_t& flags = *reinterpret_cast<uint32_t*>(arms + 0x214);
    const uint32_t was = flags & 0x10;
    flags |= 0x10;
    const uintptr_t result = original(person, how);
    if (!was) flags &= ~0x10u;
    return ++armLeft, result;
}

// ---- The Player's Gun ----

enum Gun { None, Small, Long, Sniper };
static bool oneHandedGun;  // the game itself holds it with one hand: pistols, and the small submachine guns
static Hash held, heldGroup;

static Gun gunOf(const Entity& me) {
    if (!me.valid() || !ENTITY::DOES_ENTITY_EXIST(me) || ENTITY::IS_ENTITY_DEAD(me)) return None;
    if (!WEAPON::IS_PED_ARMED(me, 4) || PED::IS_PED_IN_ANY_VEHICLE(me, FALSE, FALSE, FALSE)) return None;
    uint64_t weapon = 0;
    WEAPON::GET_CURRENT_PED_WEAPON(me, reinterpret_cast<Any>(&weapon), 0, FALSE);
    const Hash gun = Hash(weapon), group = gun ? WEAPON::GET_WEAPONTYPE_GROUP(gun) : 0;
    held = gun, heldGroup = group;
    if (!gun || group == kHeavy || group == kThrown || group == kMelee) return None;
    const bool pistol = group == kPistol || group == kStunGun;
    oneHandedGun = pistol || WEAPON::_IS_WEAPON_ONE_HANDED(gun);
    return pistol ? Small : group == kSniper ? Sniper : Long;
}

static bool leftHandBusy(const Entity& me) {
    const Entity held = ENTITY::_0xECDA45FE2912BC38(me);
    return held.valid() && held != WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX(me, 0);
}

// ---- The Key ----

static const struct { const wchar_t* name; DWORD key; } kNames[] = {
    {L"Insert", VK_INSERT}, {L"Delete", VK_DELETE}, {L"Home", VK_HOME}, {L"End", VK_END}, {L"PageUp", VK_PRIOR}, {L"PageDown", VK_NEXT},
    {L"Up", VK_UP}, {L"Down", VK_DOWN}, {L"Left", VK_LEFT}, {L"Right", VK_RIGHT}, {L"Space", VK_SPACE}, {L"Tab", VK_TAB}, {L"CapsLock", VK_CAPITAL},
    {L"Enter", VK_RETURN}, {L"Backspace", VK_BACK}, {L"Pause", VK_PAUSE}, {L"ScrollLock", VK_SCROLL}, {L"NumLock", VK_NUMLOCK},
    {L"NumMultiply", VK_MULTIPLY}, {L"NumAdd", VK_ADD}, {L"NumSubtract", VK_SUBTRACT}, {L"NumDecimal", VK_DECIMAL}, {L"NumDivide", VK_DIVIDE},
    {L"Mouse3", VK_MBUTTON}, {L"Mouse4", VK_XBUTTON1}, {L"Mouse5", VK_XBUTTON2}};

static DWORD keyNamed(const std::wstring& name) {
    for (const auto& n : kNames) if (!_wcsicmp(name.c_str(), n.name)) return n.key;
    if (name.empty()) return 0;
    const wchar_t first = wchar_t(towupper(name[0]));
    wchar_t* end = nullptr;
    if (name.size() == 1) return (first >= L'A' && first <= L'Z') || (first >= L'0' && first <= L'9') ? first : 0;
    if (first == L'0' && towupper(name[1]) == L'X') { const DWORD k = wcstoul(name.c_str(), &end, 16); return !*end && k > VK_RBUTTON && k < 0xFF && k != VK_ESCAPE ? k : 0; }
    if (first == L'F') { const long n = wcstol(name.c_str() + 1, &end, 10); return !*end && n >= 1 && n <= 24 ? VK_F1 + n - 1 : 0; }
    if (!_wcsnicmp(name.c_str(), L"Num", 3) && name.size() == 4 && name[3] >= L'0' && name[3] <= L'9') return VK_NUMPAD0 + name[3] - L'0';
    return 0;
}

// "F3", "Ctrl+G", "Shift + Mouse4". No key: it was not understood, or there is none.
static Bind bindNamed(const std::wstring& text) {
    Bind b;
    for (size_t from = 0; from <= text.size();) {
        const size_t next = text.find(L'+', from), plus = next == std::wstring::npos ? text.size() : next;
        std::wstring part = text.substr(from, plus - from);
        while (!part.empty() && iswspace(part.back())) part.pop_back();
        while (!part.empty() && iswspace(part.front())) part.erase(0, 1);
        if (plus == text.size()) b.key = keyNamed(part);
        else if (!_wcsicmp(part.c_str(), L"Ctrl")) b.ctrl = true;
        else if (!_wcsicmp(part.c_str(), L"Shift")) b.shift = true;
        else if (!_wcsicmp(part.c_str(), L"Alt")) b.alt = true;
        else return {};
        from = plus + 1;
    }
    return b.key ? b : Bind{};
}

static std::wstring nameOf(const Bind& b) {
    std::wstring name = std::wstring(b.ctrl ? L"Ctrl+" : L"") + (b.shift ? L"Shift+" : L"") + (b.alt ? L"Alt+" : L"");
    for (const auto& n : kNames) if (n.key == b.key) return name + n.name;
    if (b.key >= VK_F1 && b.key <= VK_F24) return name + L"F" + std::to_wstring(b.key - VK_F1 + 1);
    if (b.key >= VK_NUMPAD0 && b.key <= VK_NUMPAD9) return name + L"Num" + wchar_t(L'0' + b.key - VK_NUMPAD0);
    if ((b.key >= L'A' && b.key <= L'Z') || (b.key >= L'0' && b.key <= L'9')) return name + wchar_t(b.key);
    wchar_t code[8];
    swprintf_s(code, L"0x%02X", unsigned(b.key));
    return name + code;
}
static std::string plain(const std::wstring& name) { std::string s; for (const wchar_t c : name) s += char(c); return s; }

static bool down(DWORD k) { return k && GetAsyncKeyState(int(k)) < 0; }
static bool down(const Bind& b) { return down(b.key) && (!b.ctrl || down(VK_CONTROL)) && (!b.shift || down(VK_SHIFT)) && (!b.alt || down(VK_MENU)); }
static bool inFront() {
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    return process == GetCurrentProcessId();
}

static void setMode(Mode to) {
    mode = to;
    log("One Handed Hipfire: switched to %s", to == OneHand ? "one hand" : to == TwoHands ? "two hands" : "normal");
}

// The key switches between one hand and two, the other one back to the game's own way. Both are set in the ini.
static void keys() {
    static bool was, wasNormal;
    const bool front = inFront(), now = front && down(set.key), nowNormal = front && down(set.normalKey);
    if (now && !was) setMode(mode == OneHand ? TwoHands : OneHand);
    if (nowNormal && !wasNormal && mode != Normal) setMode(Normal);
    was = now, wasNormal = nowNormal;
}

static void settings(bool again) {
    static FILETIME last;
    WIN32_FILE_ATTRIBUTE_DATA file{};
    if (!ini[0] || (!GetFileAttributesExW(ini, GetFileExInfoStandard, &file) && again)) return;
    if (again && !CompareFileTime(&file.ftLastWriteTime, &last)) return;
    last = file.ftLastWriteTime;
    const auto text = [](const wchar_t* setting, const wchar_t* otherwise) {
        wchar_t s[64];
        GetPrivateProfileStringW(L"Settings", setting, otherwise, s, DWORD(std::size(s)), ini);
        return std::wstring(s);
    };
    const auto yes = [](const wchar_t* setting, bool otherwise) { return GetPrivateProfileIntW(L"Settings", setting, otherwise, ini) != 0; };
    const Settings usual;
    Settings now;
    now.key = bindNamed(text(L"Key", L"F3")), now.normalKey = bindNamed(text(L"NormalKey", L""));
    if (!now.key.key) now.key = usual.key;
    const std::wstring start = text(L"Start", L"Normal");
    now.start = !_wcsicmp(start.c_str(), L"OneHand") ? OneHand : !_wcsicmp(start.c_str(), L"TwoHands") ? TwoHands : Normal;
    now.whenHandBusy = yes(L"WhenHandBusy", usual.whenHandBusy);
    now.pistolsFromHip = yes(L"PistolsAimFromHip", usual.pistolsFromHip);
    now.pistolsTwoHands = yes(L"PistolsShootTwoHanded", usual.pistolsTwoHands);
    carry = yes(L"CarryOneHanded", true);
    set = now;
    if (again) log("One Handed Hipfire: the settings were read again, key %s", plain(nameOf(set.key)).c_str());
}

static void run() {
    if (getGameVersion() != kBuild) {
        log("One Handed Hipfire: made for game build 1.0.2.1 (%u), this is %u. Doing nothing.", kBuild, getGameVersion());
        for (;;) scriptWait(60000);
    }
    const bool player = known(kIsPlayer);
    const bool grips = player && known(kPose) && known(kAsk) && hook(kGrip, reinterpret_cast<void*>(&gripSeen), grip) && hook(kPose, reinterpret_cast<void*>(&poseSeen), pose) &&
                       hook(kAsk, reinterpret_cast<void*>(&askSeen), ask);
    const bool arms = grips && hook(kLeftHand, reinterpret_cast<void*>(&leftHandSeen), leftHand);
    const bool hips = player && hook(kFromHip, reinterpret_cast<void*>(&fromHipSeen), hip);
    const bool aims = hips && hook(kToAim, reinterpret_cast<void*>(&toAimSeen), aim);
    if (!grips && !hips) {
        log("One Handed Hipfire: the game's functions are not as expected (another mod may have changed them). Doing nothing.");
        for (;;) scriptWait(60000);
    }
    mode = Mode(set.start);
    log("One Handed Hipfire 1.1.2: running, key %s, %s. One hand: %s. Left hand off the gun: %s. Pistols from the hip: %s. Shooting with two hands: %s", plain(nameOf(set.key)).c_str(),
        mode == OneHand ? "one hand" : mode == TwoHands ? "two hands" : "normal", grips ? "ready" : "NOT possible", arms ? "ready" : "NOT possible", hips ? "ready" : "NOT possible", aims ? "ready" : "NOT possible");
    bool told[3] = {}, inHand[std::size(kStates)] = {}, forOne[std::size(kStates)] = {}, busy = false;
    uint32_t use = 0;
    Hash last = 0;
    uint32_t others[24] = {};
    int othersCount = 0;
    for (ULONGLONG looked = GetTickCount64();; scriptWait(0)) {
        if (const ULONGLONG t = GetTickCount64(); t - looked > 1000) looked = t, settings(true);
        keys();
        const Entity me = PLAYER::PLAYER_PED_ID();
        const Gun gun = gunOf(me);
        const char* const kind = gun == Small ? "pistol" : gun == Sniper ? "sniper rifle" : gun == Long ? "long gun" : "left alone";
        const bool full = gun != None && set.whenHandBusy && leftHandBusy(me);
        if (full != busy && (busy = full)) log("One Handed Hipfire: something is in the left hand");
        const bool one = grips && gun != None && (mode == OneHand || full);
        const bool pistolAtHip = hips && gun == Small && mode == OneHand && set.pistolsFromHip;
        // A sniper rifle is only carried with one hand. A pistol that is fired from the hip has its one-handed poses already.
        aimToo = gun != Sniper;
        oneHand = one, handFree = one && !pistolAtHip, fromHip = pistolAtHip;
        toAim = aims && mode == TwoHands && gun != None && oneHandedGun && !full && set.pistolsTwoHands;
        // For the log: each gun once in a row while one hand is on, each weapon state once.
        if ((mode == OneHand || full) && held && held != last) last = held, log("One Handed Hipfire: gun 0x%08X, group 0x%08X (%s)", unsigned(held), unsigned(heldGroup), kind);
        for (size_t i = 0; i < std::size(kStates); ++i) if (posed[i] && !std::exchange(inHand[i], true)) log("One Handed Hipfire: one hand while %s (%s)", kStates[i].name, kind);
        for (size_t i = 0; i < std::size(kStates); ++i) if (asked[i] && !std::exchange(forOne[i], true)) log("One Handed Hipfire: one-handed poses while %s (%s)", kStates[i].name, kind);
        if (const uint32_t u = otherUse.exchange(0); u && u != use) use = u, log("One Handed Hipfire: the hands are in use for %08X (%s)", u, kind);
        if (const uint32_t s = otherState.exchange(0); s && othersCount < int(std::size(others)) && std::find(others, others + othersCount, s) == others + othersCount) others[othersCount++] = s, log("One Handed Hipfire: left to the game in weapon state %08X (%s)", s, kind);
        if (hipped && !std::exchange(told[0], true)) log("One Handed Hipfire: aimed from the hip (%s)", kind);
        if (aimed && !std::exchange(told[1], true)) log("One Handed Hipfire: shot with two hands (%s)", kind);
        if (armLeft && !std::exchange(told[2], true)) log("One Handed Hipfire: left hand off the gun (%s)", kind);
    }
}

// ---- Loading ----

static void leave() {
    leaving = true, oneHand = false, handFree = false, fromHip = false, toAim = false;
    hooksRemove();
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID ending) {
    if (reason == DLL_PROCESS_ATTACH) {
        self = module;
        DisableThreadLibraryCalls(module);
        if (const DWORD n = GetModuleFileNameW(module, ini, MAX_PATH); n > 4 && n < MAX_PATH) wcscpy_s(ini + n - 4, 5, L".ini");
        else ini[0] = 0;
        settings(false);
        unloadHandlerRegister(module, leave);
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(self);
        if (!ending) leave();
    }
    return TRUE;
}
