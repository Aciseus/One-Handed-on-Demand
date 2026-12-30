// SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
// Required Notice: Copyright (c) 2026 The One Handed On Demand authors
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
// Looks a question up in the table of poses, and in the one of animations. Both work on a copy of the question.
static const Target kFindPose = {0x1075FB0, 5, 27, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x00, 0x00, 0x00, 0x48, 0xC7, 0x44, 0x24, 0x20, 0x12, 0x00, 0x00, 0x00, 0x4C, 0x89, 0xC7, 0x48, 0x89, 0xCE}};
static const Target kFindMove = {0x36782B0, 5, 27, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x00, 0x00, 0x00, 0x48, 0xC7, 0x44, 0x24, 0x20, 0x12, 0x00, 0x00, 0x00, 0x4C, 0x89, 0xC6, 0x8B, 0x5A, 0x04}};
// The same for the table of changes: the movement from one weapon state to the next.
static const Target kFindChange = {0x3674E10, 5, 27, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x98, 0x00, 0x00, 0x00, 0x48, 0xC7, 0x44, 0x24, 0x24, 0x11, 0x00, 0x00, 0x00, 0x4C, 0x89, 0xC6, 0x8B, 0x5A, 0x04}};
// Measures what is in front of a person: how high it is, how far away. Only the choice of the pose asks for it.
static const Target kInFront = {0x1ED290, 6, 28, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x55, 0x53, 0x48, 0x83, 0xEC, 0x58, 0xC5, 0xF8, 0x29, 0x74, 0x24, 0x40, 0x4C, 0x8B, 0xA4, 0x24, 0xC8, 0x00}};
// Answers a condition of the steps a gun goes through (pump, bolt, magazine): whether one arm of a person is in use and the other is not.
static const Target kArmInUse = {0x204C0D0, 5, 22, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x83, 0xEC, 0x28, 0x48, 0x89, 0xD0, 0x8B, 0x51, 0x10, 0x48, 0x89, 0xCF, 0x48, 0x89, 0xC1, 0xE8}};
// Fills in what the table of those steps asks: the gun, the step, with how many hands.
static const Target kAskStep = {0x366EE80, 6, 29, {0x41, 0x57, 0x41, 0x56, 0x41, 0x55, 0x41, 0x54, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x80, 0x00, 0x00, 0x00, 0x44, 0x8B, 0x79, 0x60, 0x41, 0x8D, 0x47, 0xFF, 0x83, 0xF8, 0x0A}};
// Chooses the way a person carries themselves and their gun while they stand, walk and run, several times a second, by the game's own rules.
static const Target kStyle = {0x46C250, 5, 25, {0x41, 0x56, 0x56, 0x57, 0x53, 0x48, 0x81, 0xEC, 0x88, 0x00, 0x00, 0x00, 0x4C, 0x89, 0xC7, 0x48, 0x89, 0xD3, 0x8B, 0x51, 0x40, 0x44, 0x8B, 0x41, 0x44}};
// What the mod asks the game itself: the person of a part, their weapons, the player's data, one bit of a condition, one more condition.
static const uintptr_t kPersonOf = 0x4DB7A60, kWeaponsOf = 0x51CADA0, kPlayerOf = 0x4D9F7C0, kSetBit = 0x53A0550, kAddCondition = 0x5392FB0, kAllAngles = 0x61668D0;
// The arms of a person, the game's store of tables, the person a condition is about, the hand that holds the gun, a look into the table of steps.
static const uintptr_t kArmsOf = 0x4F12500, kTables = 0xA952388, kPersonIn = 0x4E6EA00, kGunHand = 0xBCF100, kFindStep = 0x366EFA0;
// The guns of a person, the one in the hand, the question about one step of it, one way to carry out of those a person has.
static const uintptr_t kGunsOf = 0x4F3A1D0, kGunIn = 0x50975B0, kStepQuestion = 0xF08230, kStyleIn = 0x424830;

// Two tables decide how a gun is held: the first says which poses there are ("weaponsweeps"), the second which animations go with them.
// Both ask the same things, among them the kind of gun and what the hands are doing. With a gun out the hands are "in combat", and for
// that a rifle only has poses with both hands; for "carrying" it has the ones for one hand. The second table takes over the answers
// to the first one, so they always fit together.
static const uint32_t kPoseTable = 0xCDF20891, kMoveTable = 0x62ED4771, kCarrying = 0x59AF33BB;
static const unsigned kKindAsked = 1, kStateAsked = 2, kPersonAsked = 3, kStanceAsked = 6, kHandsAsked = 11;
// The person in the question: the player in general, Jason, Lucia. The game asks with the last two.
static const uint32_t kPlayers[] = {0x6F0783F5, 0x072B3FF4, 0xD058819F};
static const uint32_t kCrouching = 0xE6612D14, kLying = 0x5BEE0E55;
// A third table has the movement from one weapon state to the next. It takes over what the hands do from the first table as well.
static const uint32_t kChangeTable = 0x563E2095;
static const unsigned kFromAsked = 2, kToAsked = 3, kPersonInChange = 4, kHandsInChange = 12;
// The hands are free for the mod: nothing, combat, one without a known name that is there with a gun out, injured, three more that no
// table has poses for. All the others (cover, handcuffs, a real load, ...) are left to the game.
static const uint32_t kFreeHands[] = {0xE4DF46D5, 0x57779727, 0xC86E3E8C, 0xE04AF11C, 0x42CBED84, 0x03848ACF, 0xBA1F4C6D};
// Long guns: rifles, submachine guns, shotguns, one without a known name, bullpups. Each keeps its own kind in the question. The game
// starts another animation at once when the hands change, but not when the kind of gun or the weapon state does: with another kind the
// new pose is put over the old animation, and that twists the arms. The small submachine guns have an animation of their own for every state.
static const uint32_t kSmallSmg = 0xE13822EB, kLongKinds[] = {0x2CA88393, kSmallSmg, 0xB4868845, 0x562EF476, 0x4FDDB83D};
// The steps of a gun (pump, bolt, magazine) have an answer for one hand while the other one is in use.
static const uint32_t kStepTable = 0x793FADAF, kOneHandAlone = 0x2142571B, kOneHandUp = 0x4E82E5BD, kBothHands = 0x04C45125, kNoAnswer = 0xE4DF46D5;
static const uint32_t kOnlyLeftInUse = 0xE2FE94EC, kOnlyRightInUse = 0x1F6EB424, kRight = 0xB8CCC339;
static const uint32_t kPump = 0x1640B015, kInHand = 0x12110FE4, kOneByOne = 0x204169A7;
// Taking the magazine or the rounds out, the loading itself, the end of it, the pump or bolt.
static const uint32_t kLoading[] = {0xCACE4D4F, 0xD4B8BE1E, 0xBD161153, kPump};
static const unsigned kStepAsked = 4, kGripAsked = 5, kSpeedAsked = 6;
// The way from what is found in the two tables to the poses and the animations.
static const uintptr_t kPoseFound = 0x1075F40, kPoses = 0x1075EB0, kMoveFound = 0x20C0360, kMoves = 0xFD510;

// How a long gun is carried is not in the tables: there one hand and two have the same, empty answer. It is part of how a person stands
// and walks. As soon as the left hand has something else to do, the game itself takes the way on the right for the one on the left: the
// gun up at the shoulder in one hand, the other arm free. These are all the pairs in its rules, first those for crouching.
static const uint32_t kUpInOneHand = 0x9540AEF0, kUpCrouching = 0x05C40DBA;
static const uint32_t kCrouchingStyles[] = {0x93098E49, 0xC063BBA1, 0x7BA8B2AE, 0x53FC6483, 0x2104A960, 0x8828B911, 0x39680FA7, 0xDAA8E109, 0x50F27BA9};
static const uint32_t kStandingStyles[] = {0xFFC9C834, 0xB95F0BCA, 0x715DFEAA, 0x459DB035, 0x129EBD78, 0x314539F5, 0xFED5A117, 0x81C837E6, 0x9809F189, 0x9377405F, 0x68581F97,
    0xB111DA7A, 0x2FA120B9, 0x66CC2293, 0xE6431588, 0x6B05F9B0, 0x2FB0D1AD, 0x5CBE87D0, 0x44D34EE5, 0xF875A789, 0x298FA2ED};
// The same way to carry it under other names, for a person who does not have the usual one.
static const uint32_t kUpToo[] = {0x7B1F3FB6, 0x4AE701A8, 0xECDD9D8F, 0x70B2D926, 0xA8070EB7};
// In cover the gun stays in both hands: the game has nothing else there.
static const uint32_t kCoverStyles[] = {0xCE4E8220, 0xA4375B98, 0xEEE154A4, 0x478E34C7, 0xBAB4CA31, 0x33B20E84, 0x607C21A3, 0x93D50554};

static const uint32_t kOneHanded = 0x621CB850, kPistolKind = 0x74D02303;
static const uint32_t kHold = 0x981F195B, kAim = 0xB01E2F36, kAimScope = 0x1F007C10;
// Hold, then Aim, AimSupp, AimRelaxed, AimPassive, AimPrimed, two without a known name, ReadyFire, ReadyFireSupp, ReadyAim,
// ReadyAimSupp, AimScope, ReadyFireScope. Only for long guns: two without a known name, in which the gun is held up and not at the
// target, and Reload, ReloadSupp, ReloadHold.
static const uint32_t kReadyFire = 0xEC779593, kReadyFireSupp = 0x414A6D43, kReadyAim = 0x3741840E, kReadyAimSupp = 0xEA351A7B, kReadyFireScope = 0x09239338, kReload = 0x5DA46B68, kReloadSupp = 0x4A79916B, kReloadHold = 0xAE2016C6, kUp = 0x19B350AA, kUpSupp = 0x82558548;
static const struct { uint32_t state; const char* name; } kStates[] = {
    {kHold, "carrying"}, {kAim, "aiming"}, {0x685AA5CD, "firing"}, {0x374DA6E4, "aiming, relaxed"}, {0xEB797090, "aiming, passive"},
    {0x9340093C, "aiming, primed"}, {0xD6EA9657, "D6EA9657"}, {0x2739E59B, "2739E59B"}, {kReadyFire, "getting ready to fire"}, {kReadyFireSupp, "getting ready to fire on"},
    {kReadyAim, "getting ready to aim"}, {kReadyAimSupp, "getting ready to aim on"}, {kAimScope, "aiming through the scope"}, {kReadyFireScope, "getting ready to fire through the scope"},
    {kUp, "holding it up"}, {kUpSupp, "holding it up, firing"}, {kReload, "reloading"}, {kReloadSupp, "reloading, firing"}, {kReloadHold, "reloading, carrying"}};
// How far into this list the mod goes: a sniper rifle is only carried with one hand.
static const int kCarried = 1, kAimed = 14, kHeldUp = 16, kReloaded = int(std::size(kStates));

static const Hash kPistol = 0x18D5FA97, kRevolver = 0xBE5B8969, kStunGun = 0x29268262, kHeavy = 0xA27A4F9F, kThrown = 0x5C4C5883, kMelee = 0xD49321D4, kSniper = 0xB7BBD827;

// ---- State ----

static HMODULE self;

enum Mode { Normal, OneHand, TwoHands };
struct Bind { DWORD key = 0; bool ctrl = false, shift = false, alt = false; };

static wchar_t ini[MAX_PATH], usualIni[MAX_PATH];
static struct Settings {
    Bind key{VK_F3}, normalKey;
    int start = Normal;
    bool whenHandBusy = true, pistolsFromHip = true, pistolsTwoHands = true, reloadOneHanded = true;
} set;
static Mode mode = Normal;

// What the mod does with the gun in the hand, all of it in one number: no part of the mod ever sees one half of it from the last gun and
// the other from this one. From bit 8 on: how far into the list of weapon states.
enum : uint32_t { kOne = 1, kHandsFree = 2, kSteps = 4, kCarry = 8, kLongGun = 16, kHip = 32, kToTwo = 64 };
static std::atomic<uint32_t> rules;
static std::atomic<bool> carry, leaving, loadOne;  // a reload is done with one hand: decided before it begins
static std::atomic<ULONGLONG> lyingUntil, loadingUntil;  // seen lying down with a long gun, or loading: the game asks at every update, so this is soon out of date
static std::atomic<uint64_t> poseAnswer, carryAnswer, stepAnswer;  // when, and in the lowest bit whether with one hand; for the steps the gun instead of the time
static std::atomic<int> inside;
static std::atomic<unsigned> hipped, aimed, armLeft, changed, walls, posed[std::size(kStates)], asked[std::size(kStates)], without[std::size(kStates)];
static std::atomic<uint32_t> otherState, otherUse;  // the last state that was left alone while one hand was on; what the hands were doing
static std::atomic<uint32_t> kindSeen, posesNow[std::size(kStates)], movesNow[std::size(kStates)], stepSeen;  // the kind of gun, the poses and animations the game took, a step with one hand
static std::atomic<uint32_t> styleWas, styleIs, styleOther, bothSteps;  // a way to carry and what came in its place, one that was left alone, a gun that is loaded with both hands
struct Inside { Inside() { ++inside; } ~Inside() { --inside; } };

template <typename... A>
static void log(const char* format, A... args) {
    char text[320];
    std::snprintf(text, sizeof text, format, args...);
    logLine(text);
}

static char* game(uintptr_t at) { return static_cast<char*>(getGameBase()) + at; }

static bool known(const Target& f) {
    unsigned char now[sizeof f.start];
    return memRead(game(f.at), now, f.size) && !memcmp(now, f.start.data(), f.size);
}

// ---- Hooks: the loader's, or the mod's own where the loader has none ----

static struct Jump { LONG64* at; LONG64 was, is; } jumps[13];
static int jumpCount, loadersHooks[13], loadersCount;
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

static bool lying() { return lyingUntil > GetTickCount64(); }
static bool loadingNow() { return loadingUntil > GetTickCount64(); }

static uint32_t at32(const char* of, uintptr_t place) { return *reinterpret_cast<const uint32_t*>(of + place); }
static uint32_t numberOf(const char* person) { return at32(person, 0x9C); }
template <size_t N>
static bool isIn(const uint32_t (&list)[N], uint32_t x) { return std::find(std::begin(list), std::end(list), x) != std::end(list); }
static bool isLong(uint32_t kind) { return isIn(kLongKinds, kind); }

// The state of the player and their gun: 0xD8 where they are, 0xE0 the kind of gun, 0xE8 the weapon state.
static const char* stateOf(const char* person) {
    const char* const player = reinterpret_cast<const char* (*)(uint32_t)>(game(kPlayerOf))(numberOf(person));
    return player ? *reinterpret_cast<const char* const*>(player + 0x1EB0) : nullptr;
}

// ---- One Hand Or Two: Decided Here, For Every Part Of The Mod ----
//
// The grip, the pose, the left hand, the way to carry the gun and the steps of loading it are separate questions of the game, asked one
// after the other. All of them get their answer from oneNow(), so they cannot contradict each other.

static bool stepsWithOneHand(const char* person);

// The place of the weapon state in the list. kNotOne: this gun is held with both hands there. kNotListed: a state the mod knows nothing about.
static const int kNotListed = -1, kNotOne = -2;
static int placeOf(uint32_t state, uint32_t r) {
    if (state == kHold) return r & kCarry ? 0 : kNotOne;
    for (int i = 1; i < int(std::size(kStates)); ++i) if (kStates[i].state == state) return i < int(r >> 8) ? i : (otherState = state, kNotOne);
    otherState = state;
    return kNotListed;
}

// While one gun is put away and the other one is taken out, the game may still be busy with the old one: that is not for the new rules.
static bool meant(const char* state, uint32_t r) { const uint32_t kind = at32(state, 0xE0); return r & kLongGun ? kind != kPistolKind : !isLong(kind); }

static int placeNow(const char* person, const char* state, uint32_t r) {
    // Lying down there are only poses with both hands.
    if (!(r & kOne) || !state || !meant(state, r) || lying()) return kNotOne;
    const int at = placeOf(at32(state, 0xE8), r);
    // Loading is finished the way it was begun.
    return at >= kHeldUp && !(loadOne && stepsWithOneHand(person)) ? kNotOne : at;
}

static void answered(std::atomic<uint64_t>& answer, bool one) { answer = GetTickCount64() << 1 | uint64_t(one); }

// The table of poses has the last word, and for a gun that is only carried the way to carry it. Their answer holds for a moment, through
// the change from one weapon state to the next, until the game has asked about the new one.
static const ULONGLONG kPoseHolds = 300, kCarryHolds = 1000;
static bool carriedInBoth() { const uint64_t way = carryAnswer; return !(way & 1) && GetTickCount64() - (way >> 1) < kCarryHolds; }
static bool oneNow(const char* person, const char* state) {
    const int at = placeNow(person, state, rules);
    if (at == kNotOne) return false;
    const uint64_t pose = poseAnswer;
    const bool one = (at || !carriedInBoth()) && (GetTickCount64() - (pose >> 1) < kPoseHolds ? pose & 1 : at >= 0);
    if (at >= 0 && at < kHeldUp) loadOne = one;
    return one;
}
static bool oneNow(const char* person) { return oneNow(person, stateOf(person)); }

typedef uintptr_t (*Grip)(char*, char*, uintptr_t);
static std::atomic<void*> grip;
static uintptr_t gripSeen(char* weapons, char* state, uintptr_t how) {
    const Inside in;
    const uintptr_t result = own<Grip>(grip)(weapons, state, how);
    const char* const person = reinterpret_cast<const char*>(*reinterpret_cast<const uintptr_t*>(weapons + 8) & ~uintptr_t(15));
    if (!state || !isPlayer(person)) return result;
    const uint32_t now = at32(state, 0xE8);
    if (now == kReload || now == kReloadSupp || now == kReloadHold) loadingUntil = GetTickCount64() + 100;
    else loadingUntil = 0;
    if (oneNow(person, state)) {
        *reinterpret_cast<uint32_t*>(weapons + 0x17FC) = kOneHanded;
        *reinterpret_cast<uint32_t*>(weapons + 0x1808) = 2;
    }
    return result;
}

// The way to carry the gun. The game goes through its rules as always. If they come out at one for both hands, it gets the one that the
// same rules have for an occupied left hand, as long as this person has it.
typedef uintptr_t (*Style)(const char*, uint32_t*, const char*, const char*, uintptr_t);
static std::atomic<void*> style;
static uintptr_t styleSeen(const char* query, uint32_t* way, const char* list, const char* ways, uintptr_t how) {
    const Inside in;
    const uintptr_t result = own<Style>(style)(query, way, list, ways, how);
    const uint32_t r = rules, was = *way;
    if (!(result & 0xFF) || (r & (kOne | kLongGun | kCarry)) != (kOne | kLongGun | kCarry)) return result;
    const char* const about = *reinterpret_cast<const char* const*>(query + 0x48);
    const char* const person = about ? reinterpret_cast<const char* (*)(const char*, uint32_t)>(game(kPersonIn))(about, 0) : nullptr;
    if (!isPlayer(person)) return result;
    const char* const state = stateOf(person);
    const int at = placeNow(person, state, r);
    const bool crouching = isIn(kCrouchingStyles, was);
    if (was == kUpInOneHand || was == kUpCrouching || isIn(kUpToo, was)) return answered(carryAnswer, true), result;
    if (isIn(kCoverStyles, was)) return answered(carryAnswer, false), result;
    if (!crouching && !isIn(kStandingStyles, was)) return styleOther = was, result;
    // Carrying it, this is the decision itself. In every other weapon state it is what lies under the pose, and goes with that.
    if (at == kNotOne || (at && !oneNow(person, state))) return result;
    typedef const char* (*StyleIn)(const char*, uint32_t);
    const char* const all = *reinterpret_cast<const char* const*>(ways + 0x50);
    const auto has = [&](uint32_t x) { return all && reinterpret_cast<StyleIn>(game(kStyleIn))(all, x); };
    uint32_t is = crouching && has(kUpCrouching) ? kUpCrouching : has(kUpInOneHand) ? kUpInOneHand : 0;
    for (const uint32_t x : kUpToo) if (!is && has(x)) is = x;
    if (is) *way = is;
    styleWas = was, styleIs = is;
    answered(carryAnswer, is != 0);
    return result;
}

typedef uintptr_t (*FromHip)(const char*);
static std::atomic<void*> hip;
static uintptr_t fromHipSeen(const char* person) {
    const Inside in;
    if (const uint32_t r = rules; r & kHip && isPlayer(person)) if (const char* const state = stateOf(person); !state || meant(state, r)) return ++hipped, 1;
    return own<FromHip>(hip)(person);
}

typedef uintptr_t (*ToAim)(const char*);
static std::atomic<void*> aim;
static uintptr_t toAimSeen(const char* control) {
    const Inside in;
    const char* const person = *reinterpret_cast<const char* const*>(control + 8);
    // Where the game itself wants a shot from the hip, it stays one.
    if (rules & kToTwo && isPlayer(person) && !(own<FromHip>(hip)(person) & 0xFF)) return ++aimed, 1;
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
    if (!(rules & kOne)) return;
    const char* const person = reinterpret_cast<const char* (*)(char*)>(game(kPersonOf))(part);
    if (!isPlayer(person)) return;
    const char* const state = stateOf(person);
    char* const weapons = oneNow(person, state) ? reinterpret_cast<char* (*)(uint32_t)>(game(kWeaponsOf))(numberOf(person)) : nullptr;
    if (!weapons) return;
    Condition c{};
    memcpy(&c.from, game(kAllAngles), 8);
    c.kind = 6, c.source = 1, c.rank = kHighestRank;
    reinterpret_cast<void (*)(uint32_t*, uint32_t, uint32_t, bool)>(game(kSetBit))(c.is, 4, 0, true);  // the number of hands: one
    reinterpret_cast<void (*)(char*, Condition*, int)>(game(kAddCondition))(weapons + 0x1750, &c, 1);
    if (const int at = placeOf(at32(state, 0xE8), rules); at >= 0) ++posed[at];
}

// A table in the game's store, by its name.
static const char* tableNamed(uint32_t name, uintptr_t list) {
    struct Entry { uint32_t name; const char* table; };
    const char* const tables = *reinterpret_cast<const char* const*>(game(kTables));
    const Entry* const e = tables ? *reinterpret_cast<const Entry* const*>(tables + list) : nullptr;
    for (unsigned i = 0; e && i < *reinterpret_cast<const uint16_t*>(tables + list + 8); ++i) if (e[i].name == name) return e[i].table;
    return nullptr;
}

struct Asked { uint32_t room, count, is[18]; };
struct StepAsked { uint32_t room, count, is[11]; };

struct ChangeAsked { uint32_t room, count, is[17]; };

static bool isPlayers(uint32_t person) { return isIn(kPlayers, person); }
static bool withOneHand(const Asked* what) { return rules & kHandsFree && what->count == std::size(what->is) && isPlayers(what->is[kPersonAsked]) && what->is[kHandsAsked] == kCarrying; }

// For a few states the game's tables have a pose for one hand but an animation for both, or no pose for one hand at all. There the look
// into the tables is done with the closest state that has both. Only the copy for the look changes, the game's own state does not.
static bool closest(Asked& what, bool animation) {
    uint32_t &state = what.is[kStateAsked], &hands = what.is[kHandsAsked];
    const uint32_t kind = what.is[kKindAsked], was = state;
    const bool crouching = what.is[kStanceAsked] == kCrouching, smallSmg = kind == kSmallSmg;
    if (!isLong(kind)) return false;
    if (state == kReadyAimSupp) state = smallSmg ? kReadyFireSupp : kReadyFireScope;
    else if (!smallSmg && (state == kReadyFire || state == kReadyFireSupp || state == kReadyAim)) state = kReadyFireScope;
    else if (!smallSmg && crouching && state == kUp) state = kReload;
    else if (!smallSmg && crouching && state == kUpSupp) state = kReloadSupp;
    // Hurt, the player loads the gun with an animation for both hands. This state has the same poses and the one for one hand.
    else if (animation && !smallSmg && !crouching && state == kReload) state = kReloadSupp;
    // Walking while the gun is loaded: the poses are right, but the animations next to them are for both hands.
    else if (animation && state == kReloadHold && (!smallSmg || crouching)) state = kReloadSupp, hands = kNoAnswer;
    return state != was;
}

typedef const char* (*Find)(const char*, const Asked*, const void*);
typedef const char* (*Found)(const char*);
static std::atomic<void*> findPose, findMove;
static const char* lookUp(bool animation, const char* table, const Asked* what, const void* more) {
    Asked other = *what;
    return own<Find>(animation ? findMove : findPose)(table, withOneHand(what) && closest(other, animation) ? &other : what, more);
}
static const char* findSeen(bool animation, const char* ofGame, uintptr_t foundBy, std::atomic<uint32_t>* now, const char* table, const Asked* what, const void* more) {
    if (table != ofGame || !withOneHand(what)) return own<Find>(animation ? findMove : findPose)(table, what, more);
    const char* const place = lookUp(animation, table, what, more);
    if (const int at = placeOf(what->is[kStateAsked], rules); place && at >= 0) if (const char* const found = reinterpret_cast<Found>(game(foundBy))(place)) now[at] = at32(found, 12);
    return place;
}
static const char* findPoseSeen(const char* table, const Asked* what, const void* more) { const Inside in; return findSeen(false, tableNamed(kPoseTable, 0x98), kPoseFound, posesNow, table, what, more); }
static const char* findMoveSeen(const char* table, const Asked* what, const void* more) { const Inside in; return findSeen(true, tableNamed(kMoveTable, 0x80), kMoveFound, movesNow, table, what, more); }

// From one weapon state to the next. Where the table has no movement for one hand, the game does not leave it out: it plays the one that
// fits best, for both hands, and a hand goes up to where the gun is not. There another movement is looked up: the one for one hand into
// or out of the aiming that looks the same, or the plain soft change that the game has between two states of getting ready.
// What else the game asks for and only has a movement for both hands: peeking out of cover, and the ways to carry a gun with both hands.
static const struct { unsigned at; uint32_t is; } kOnlyBothHands[] = {{9, 0x00B73D49}, {11, 0x3E624EC1}, {11, 0x66AA7F62}, {11, 0x99DBC3E7}, {11, 0xB524A414}, {16, 0x03848ACF}, {16, 0xC86E3E8C}, {16, 0xAC761DD8}};
static bool closestChange(ChangeAsked& what) {
    uint32_t &from = what.is[kFromAsked], &to = what.is[kToAsked];
    const uint32_t wasFrom = from, wasTo = to;
    if (!isLong(what.is[kKindAsked])) return false;
    bool left = false;
    for (const auto& x : kOnlyBothHands) if (what.is[x.at] == x.is) what.is[x.at] = kNoAnswer, left = true;
    if (from == kReloadHold || to == kReloadHold) return from = kReadyAim, to = kReadyFire, true;
    const auto aiming = [](uint32_t state, uint32_t other) {
        return ((other == kHold || other == kReload) && (state == kAimScope || state == kReadyFireScope)) || (other == kReload && state == kReadyFire) ? kAim : state;
    };
    from = aiming(wasFrom, wasTo), to = aiming(wasTo, wasFrom);
    return left || from != wasFrom || to != wasTo;
}

typedef const char* (*FindChange)(const char*, const ChangeAsked*, const void*);
static std::atomic<void*> findChange;
static const char* findChangeSeen(const char* table, const ChangeAsked* what, const void* more) {
    const Inside in;
    const FindChange find = own<FindChange>(findChange);
    if (!(rules & kHandsFree) || what->count != std::size(what->is) || !isPlayers(what->is[kPersonInChange]) || what->is[kHandsInChange] != kCarrying || table != tableNamed(kChangeTable, 0x80)) return find(table, what, more);
    ChangeAsked other = *what;
    if (!closestChange(other)) return find(table, what, more);
    ++changed;
    return find(table, &other, more);
}

// At a wall, a fence or a car as high as the chest the one-handed poses have an animation that brings the gun to the shoulder with both
// hands, made for somebody whose left arm is carrying something: without that, the arm goes up next to the gun and holds nothing. Behind
// something low the gun is held just as high, and the left arm stays down. So everything in front counts as low.
static const float kLow = 0.5f;
typedef uintptr_t (*InFront)(const char*, const char*, float*, float*, float*, unsigned char*);
static std::atomic<void*> inFrontOf;
static uintptr_t inFrontSeen(const char* person, const char* where, float* height, float* side, float* distance, unsigned char* other) {
    const Inside in;
    const uintptr_t result = own<InFront>(inFrontOf)(person, where, height, side, distance, other);
    if (!(rules & kHandsFree) || !(*height > kLow) || !isPlayer(person)) return result;
    const char* const state = stateOf(person);
    if (state && isLong(at32(state, 0xE0)) && oneNow(person, state)) *height = kLow, ++walls;
    return result;
}

// Whether the game has poses for this, and animations for them. Without that the gun is better left in both hands.
static bool gameHas(const char* poses, const char* moves, const Asked& what) {
    typedef const char* (*Named)(uint32_t, uint32_t);
    alignas(32) static const char nothing[32] = {};
    const char* place = lookUp(false, poses, &what, nullptr);
    const char* found = place ? reinterpret_cast<Found>(game(kPoseFound))(place) : nullptr;
    if (!found || !reinterpret_cast<Named>(game(kPoses))(at32(found, 8), at32(found, 12))) return false;
    place = lookUp(true, moves, &what, nothing);
    found = place ? reinterpret_cast<Found>(game(kMoveFound))(place) : nullptr;
    return found && reinterpret_cast<Named>(game(kMoves))(at32(found, 8), at32(found, 12));
}

typedef uintptr_t (*Ask)(const char*, const char*, Asked*, char);
static std::atomic<void*> ask;
static uintptr_t askSeen(const char* table, const char* about, Asked* what, char onlyMissing) {
    const Inside in;
    const uintptr_t result = own<Ask>(ask)(table, about, what, onlyMissing);
    const uint32_t r = rules;
    if (!(r & kHandsFree) || what->count != std::size(what->is)) return result;
    const char* const poses = tableNamed(kPoseTable, 0x98);
    const char* const moves = tableNamed(kMoveTable, 0x80);
    if (!poses || !moves || (table != poses + 0x50 && table != moves + 0x50)) return result;
    const char* const person = *reinterpret_cast<const char* const*>(about + 0x20);
    if (!isPlayer(person)) return result;
    const bool aboutPoses = table == poses + 0x50;
    const char* const state = stateOf(person);
    if (!state) return result;
    if (aboutPoses) lyingUntil = isLong(at32(state, 0xE0)) && what->is[kStanceAsked] == kLying ? GetTickCount64() + 300 : 0;
    const int at = placeNow(person, state, r);
    const uint32_t hands = what->is[kHandsAsked];
    if (!hands) return result;
    if (hands == kCarrying) return aboutPoses && at >= 0 ? answered(poseAnswer, true) : void(), result;
    if (at == kNotOne) return aboutPoses ? answered(poseAnswer, false) : void(), result;

    Asked want = *what;
    for (const auto& [n, place] : {std::pair{0u, 0xD8u}, {kKindAsked, 0xE0u}, {kStateAsked, 0xE8u}}) if (const uint32_t is = at32(state, place)) want.is[n] = is;
    if (const uint32_t kind = at32(state, 0xE0)) kindSeen = kind;
    // A state that is not in the list. With a pose of its own it is for both hands; without one the last pose stays, and the answer with it.
    if (at == kNotListed) return aboutPoses && gameHas(poses, moves, want) ? answered(poseAnswer, false) : void(), result;
    if (!isIn(kFreeHands, hands)) return otherUse = hands, aboutPoses ? answered(poseAnswer, false) : void(), result;
    // The way to carry it was decided for both hands, or the poses were: then this is, too.
    if (aboutPoses ? !at && carriedInBoth() : !oneNow(person, state)) return aboutPoses ? answered(poseAnswer, false) : void(), result;
    want.is[kHandsAsked] = kCarrying;
    const bool has = gameHas(poses, moves, want);
    if (aboutPoses) answered(poseAnswer, has);
    if (!has) return ++without[at], result;
    what->is[kHandsAsked] = kCarrying;
    ++asked[at];
    return result;
}

// Pump, bolt and magazine: while one arm is in use the game goes through these steps in another way, with their own times, and with
// animations in which the hand with the gun does all of it.
// The two are asked for apart from each other, and a few guns that are loaded round by round have no such animation. So both go by the same
// answer: whether this gun has all of it, the steps of loading it and the pump. It is looked up once for each gun, with the game's own question.
static std::atomic<const StepAsked*> ownQuestion;
alignas(32) static const char kAnything[32] = {};
typedef const char* (*FindStep)(const char*, const StepAsked*, const void*);
static bool gunHasSteps(const char* person) {
    typedef char* (*GunsOf)(uint32_t);
    typedef const char* (*GunIn)(char*, int);
    typedef void (*StepQuestion)(const char*, const char*, uint32_t, uint32_t, StepAsked*, const char*);
    char* const guns = reinterpret_cast<GunsOf>(game(kGunsOf))(numberOf(person));
    const char* const gun = guns ? reinterpret_cast<GunIn>(game(kGunIn))(guns + 0x1410, 0) : nullptr;
    const char* const all = tableNamed(kStepTable, 0x80);
    const char* about = gun && all ? *reinterpret_cast<const char* const*>(gun + 0x28) : nullptr;
    about = about ? *reinterpret_cast<const char* const*>(about + 0x28) : nullptr;
    if (!about) return false;
    const uint64_t name = at32(about, 0x20);
    if (const uint64_t last = stepAnswer; last >> 1 == name) return last & 1;
    StepAsked what{11, 11, {}};
    ownQuestion = &what;
    reinterpret_cast<StepQuestion>(game(kStepQuestion))(person, gun, kInHand, kLoading[0], &what, nullptr);
    ownQuestion = nullptr;
    const auto has = [&](uint32_t step, uint32_t speed, uint32_t grip) {
        StepAsked w = what;
        w.is[kStepAsked] = step, w.is[kSpeedAsked] = speed, w.is[kGripAsked] = grip;
        return reinterpret_cast<FindStep>(game(kFindStep))(all, &w, kAnything) != nullptr;
    };
    bool one = true;
    for (const uint32_t speed : {what.is[kSpeedAsked], kOneByOne})
        for (const uint32_t step : kLoading) one = one && (has(step, speed, kOneHandAlone) || !(has(step, speed, kOneHandUp) || has(step, speed, kBothHands)));
    stepAnswer = name << 1 | uint64_t(one);
    if (!one) bothSteps = uint32_t(name);
    return one;
}
static bool stepsWithOneHand(const char* person) { return rules & kSteps && !lying() && isPlayer(person) && gunHasSteps(person); }

// In cover and wherever else the gun is in both hands, it is loaded with both as well.
static bool stepNow(const char* person) {
    if (!stepsWithOneHand(person)) return false;
    const char* const state = stateOf(person);
    const int at = placeNow(person, state, rules);
    return at >= kHeldUp || (at != kNotOne && oneNow(person, state));
}

typedef uintptr_t (*ArmInUse)(const char*, char*);
static std::atomic<void*> armInUse;
static uintptr_t armInUseSeen(const char* condition, char* about) {
    const Inside in;
    const uintptr_t result = own<ArmInUse>(armInUse)(condition, about);
    const uint32_t which = at32(condition, 0x14);
    if ((result & 0xFF) || !(rules & kSteps) || (which != kOnlyLeftInUse && which != kOnlyRightInUse)) return result;
    const char* const person = reinterpret_cast<const char* (*)(char*, uint32_t)>(game(kPersonIn))(about, at32(condition, 0x10));
    if (!stepNow(person)) return result;
    const bool right = reinterpret_cast<uint32_t (*)(uint32_t, char)>(game(kGunHand))(numberOf(person), 0) == kRight;
    return which == (right ? kOnlyLeftInUse : kOnlyRightInUse) ? 1 : result;
}

typedef uintptr_t (*AskStep)(const char*, const char*, StepAsked*, char);
static std::atomic<void*> askStep;
static uintptr_t askStepSeen(const char* table, const char* about, StepAsked* what, char onlyMissing) {
    const Inside in;
    const uintptr_t result = own<AskStep>(askStep)(table, about, what, onlyMissing);
    if (!(rules & kSteps) || what == ownQuestion || what->count != std::size(what->is)) return result;
    const uint32_t grip = what->is[kGripAsked];
    if (grip && grip != kNoAnswer && grip != kOneHandUp && grip != kBothHands) return result;
    const char* const all = tableNamed(kStepTable, 0x80);
    if (!all || table != all + 0x50 || !stepNow(*reinterpret_cast<const char* const*>(about + 0x20))) return result;
    StepAsked want = *what;
    want.is[kGripAsked] = kOneHandAlone;
    if (reinterpret_cast<FindStep>(game(kFindStep))(all, &want, kAnything)) what->is[kGripAsked] = kOneHandAlone, stepSeen = what->is[kStepAsked];
    return result;
}

typedef uintptr_t (*LeftHand)(const char*, void*);
static std::atomic<void*> leftHand;
static uintptr_t leftHandSeen(const char* person, void* how) {
    const Inside in;
    const LeftHand original = own<LeftHand>(leftHand);
    char* const arms = rules & kOne && isPlayer(person) && oneNow(person) ? reinterpret_cast<char* (*)(uint32_t)>(game(kArmsOf))(numberOf(person)) : nullptr;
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
    const bool pistol = group == kPistol || group == kRevolver || group == kStunGun;
    oneHandedGun = pistol || WEAPON::_IS_WEAPON_ONE_HANDED(gun);
    return pistol ? Small : group == kSniper ? Sniper : Long;
}

// Whatever is in the left hand, the magazine during a reload as well. So it counts only after it has been there for a moment, and nothing
// that comes up while the gun is being loaded does. The same moment passes before the hand counts as empty.
static bool leftHandBusy(const Entity& me) {
    static bool busy;
    static ULONGLONG same;
    const Entity in = ENTITY::_0xECDA45FE2912BC38(me);
    const bool is = in.valid() && in != WEAPON::GET_CURRENT_PED_WEAPON_ENTITY_INDEX(me, 0);
    const ULONGLONG now = GetTickCount64();
    if (is == busy || (is && loadingNow())) return same = now, busy;
    return now - same < 400 ? busy : (same = now, busy = is);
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
    log("One Handed On Demand: switched to %s", to == OneHand ? "one hand" : to == TwoHands ? "two hands" : "normal");
}

// The key switches between one hand and two, the other one back to the game's own way. Both are set in the ini.
static void keys() {
    static bool was, wasNormal;
    const bool front = inFront(), now = front && down(set.key), nowNormal = front && down(set.normalKey);
    if (now && !was) setMode(mode == OneHand ? TwoHands : OneHand);
    if (nowNormal && !wasNormal && mode != Normal) setMode(Normal);
    was = now, wasNormal = nowNormal;
}

static const wchar_t* nameIn(const wchar_t* path) { const wchar_t* const n = wcsrchr(path, L'\\'); return n ? n + 1 : path; }

// The ini has the name of the .asi. If the files were renamed and there is none, another OneHanded*.ini next to it is used.
static bool iniFind(WIN32_FILE_ATTRIBUTE_DATA& file) {
    const auto take = [&](const std::wstring& path) {
        if (path.size() >= MAX_PATH || !GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &file) || (file.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) return false;
        return !wcscpy_s(ini, path.c_str());
    };
    if (!usualIni[0]) return false;
    if (take(usualIni)) return true;
    std::wstring folder(usualIni, size_t(nameIn(usualIni) - usualIni));
    for (;;) {
        if (take(folder + L"OneHandedOnDemand.ini")) return true;
        WIN32_FIND_DATAW f;
        const HANDLE search = FindFirstFileW((folder + L"OneHanded*.ini*").c_str(), &f);
        bool found = false;
        if (search != INVALID_HANDLE_VALUE) {
            do found = take(folder + f.cFileName); while (!found && FindNextFileW(search, &f));
            FindClose(search);
        }
        if (found) return true;
        // A mod loader may run a copy of the mod from a folder such as ".vise-hot" inside the one with the mods.
        const size_t up = folder.size() > 1 ? folder.find_last_of(L'\\', folder.size() - 2) : std::wstring::npos;
        if (up == std::wstring::npos || folder[up + 1] != L'.') return false;
        folder.resize(up + 1);
    }
}

static void settings(bool again) {
    static FILETIME last;
    static std::wstring lastIni;
    WIN32_FILE_ATTRIBUTE_DATA file{};
    const bool found = iniFind(file);
    if (again && (!found || (lastIni == ini && !CompareFileTime(&file.ftLastWriteTime, &last)))) return;
    last = file.ftLastWriteTime, lastIni = found ? ini : L"";
    if (!found) ini[0] = 0;
    const auto text = [](const wchar_t* setting, const wchar_t* otherwise) {
        wchar_t s[64];
        return ini[0] ? std::wstring(s, GetPrivateProfileStringW(L"Settings", setting, otherwise, s, DWORD(std::size(s)), ini)) : std::wstring(otherwise);
    };
    const auto yes = [](const wchar_t* setting, bool otherwise) { return ini[0] ? GetPrivateProfileIntW(L"Settings", setting, otherwise, ini) != 0 : otherwise; };
    const Settings usual;
    Settings now;
    now.key = bindNamed(text(L"Key", L"F3")), now.normalKey = bindNamed(text(L"NormalKey", L""));
    if (!now.key.key) now.key = usual.key;
    const std::wstring start = text(L"Start", L"Normal");
    now.start = !_wcsicmp(start.c_str(), L"OneHand") ? OneHand : !_wcsicmp(start.c_str(), L"TwoHands") ? TwoHands : Normal;
    now.whenHandBusy = yes(L"WhenHandBusy", usual.whenHandBusy);
    now.pistolsFromHip = yes(L"PistolsAimFromHip", usual.pistolsFromHip);
    now.pistolsTwoHands = yes(L"PistolsShootTwoHanded", usual.pistolsTwoHands);
    now.reloadOneHanded = yes(L"ReloadOneHanded", usual.reloadOneHanded);
    carry = yes(L"CarryOneHanded", true);
    set = now;
    if (again) log("One Handed On Demand: the settings were read again from %s, key %s", plain(nameIn(ini)).c_str(), plain(nameOf(set.key)).c_str());
}

// A copy of the mod under another name: only one of them can work, and it is the one that was loaded first.
static void otherCopy() {
    for (const wchar_t* const name : {L"OneHandedHipfire.asi", L"OneHandedOnDemand.asi"})
        if (const HMODULE m = GetModuleHandleW(name); m && m != self) log("One Handed On Demand: there is a second copy of the mod, %s. Close the game and delete it, or this one will not work.", plain(name).c_str());
}

static void run() {
    if (getGameVersion() != kBuild) {
        log("One Handed On Demand: made for game build 1.0.2.1 (%u), this is %u. Doing nothing.", kBuild, getGameVersion());
        for (;;) scriptWait(60000);
    }
    otherCopy();
    if (ini[0]) log("One Handed On Demand: settings from %s", plain(nameIn(ini)).c_str());
    else log("One Handed On Demand: no ini next to the mod, so the usual settings");
    const bool player = known(kIsPlayer);
    const bool grips = player && known(kPose) && known(kAsk) && known(kFindPose) && known(kFindMove) && known(kFindChange) && known(kInFront) && hook(kGrip, reinterpret_cast<void*>(&gripSeen), grip) &&
                       hook(kPose, reinterpret_cast<void*>(&poseSeen), pose) && hook(kFindPose, reinterpret_cast<void*>(&findPoseSeen), findPose) &&
                       hook(kFindMove, reinterpret_cast<void*>(&findMoveSeen), findMove) &&
                       hook(kFindChange, reinterpret_cast<void*>(&findChangeSeen), findChange) && hook(kInFront, reinterpret_cast<void*>(&inFrontSeen), inFrontOf) && hook(kAsk, reinterpret_cast<void*>(&askSeen), ask);
    const bool carries = grips && hook(kStyle, reinterpret_cast<void*>(&styleSeen), style);
    const bool arms = grips && hook(kLeftHand, reinterpret_cast<void*>(&leftHandSeen), leftHand);
    // Both or none: one without the other would play the long animation in the short time, or the other way round.
    const bool reloads = grips && known(kArmInUse) && known(kAskStep) && hook(kAskStep, reinterpret_cast<void*>(&askStepSeen), askStep) && hook(kArmInUse, reinterpret_cast<void*>(&armInUseSeen), armInUse);
    const bool hips = player && hook(kFromHip, reinterpret_cast<void*>(&fromHipSeen), hip);
    const bool aims = hips && hook(kToAim, reinterpret_cast<void*>(&toAimSeen), aim);
    if (!grips && !hips) {
        log("One Handed On Demand: the game's functions are not as expected (another mod may have changed them). Doing nothing.");
        for (;;) scriptWait(60000);
    }
    mode = Mode(set.start);
    log("One Handed On Demand 1.0.0 (built " __DATE__ " " __TIME__ "): running, key %s, %s. One hand, with the gun's own poses: %s. Carried in one hand: %s. Pump and reload with one hand: %s. Left hand off the gun: %s. Pistols from the hip: %s. Shooting with two hands: %s", plain(nameOf(set.key)).c_str(),
        mode == OneHand ? "one hand" : mode == TwoHands ? "two hands" : "normal", grips ? "ready" : "NOT possible", carries ? "ready" : "NOT possible", reloads ? "ready" : "NOT possible", arms ? "ready" : "NOT possible", hips ? "ready" : "NOT possible", aims ? "ready" : "NOT possible");
    bool told[5] = {}, inHand[std::size(kStates)] = {}, forOne[std::size(kStates)] = {}, forNone[std::size(kStates)] = {}, busy = false;
    uint32_t use = 0, taken[2][std::size(kStates)] = {};
    int takenCount = 0;
    Hash last = 0;
    uint32_t others[24] = {}, stepsTold[16] = {};
    int othersCount = 0, stepsCount = 0, stylesCount = 0;
    uint32_t stylesTold[40] = {}, bothTold = 0;
    for (ULONGLONG looked = GetTickCount64();; scriptWait(0)) {
        if (const ULONGLONG t = GetTickCount64(); t - looked > 1000) looked = t, settings(true);
        keys();
        const Entity me = PLAYER::PLAYER_PED_ID();
        const Gun gun = gunOf(me);
        const char* const kind = gun == Small ? "pistol" : gun == Sniper ? "sniper rifle" : gun == Long ? "long gun" : "left alone";
        const bool full = gun != None && set.whenHandBusy && leftHandBusy(me);
        if (full != busy && (busy = full)) log("One Handed On Demand: something is in the left hand");
        const bool one = grips && gun != None && (mode == OneHand || full);
        const bool pistolAtHip = hips && gun == Small && mode == OneHand && set.pistolsFromHip;
        const bool alone = reloads && gun == Long && set.reloadOneHanded;
        const int reach = gun == Sniper ? kCarried : gun != Long ? kAimed : alone ? kReloaded : kHeldUp;
        // A pistol that is fired from the hip has its one-handed poses already.
        const bool two = aims && mode == TwoHands && gun != None && oneHandedGun && !full && set.pistolsTwoHands;
        const bool large = gun == Long || gun == Sniper;
        const uint32_t now = (one ? kOne | (pistolAtHip ? 0 : kHandsFree) | (alone ? kSteps : 0) | (carry && (carries || !large) ? kCarry : 0) | uint32_t(reach) << 8 : 0) |
                             (pistolAtHip ? kHip : 0) | (large ? kLongGun : 0) | (two ? kToTwo : 0);
        // While the gun is being loaded the key waits for the end of it: the times and the movement of a reload belong together.
        static Hash rulesFor;
        if (now != rules && !(loadingNow() && held == rulesFor && gun != None)) poseAnswer = 0, carryAnswer = 0, lyingUntil = 0, loadOne = true, rulesFor = held, rules = now;
        // For the log: each gun once in a row while one hand is on, each weapon state once.
        if ((mode == OneHand || full) && held && held != last) last = held, log("One Handed On Demand: gun 0x%08X, group 0x%08X (%s)", unsigned(held), unsigned(heldGroup), kind);
        for (size_t i = 0; i < std::size(kStates); ++i) if (posed[i] && !std::exchange(inHand[i], true)) log("One Handed On Demand: one hand while %s (%s)", kStates[i].name, kind);
        for (size_t i = 0; i < std::size(kStates); ++i) {
            if (asked[i] && !std::exchange(forOne[i], true)) log("One Handed On Demand: one-handed poses while %s (%s, kind %08X)", kStates[i].name, kind, unsigned(kindSeen));
            if (without[i] && !std::exchange(forNone[i], true)) log("One Handed On Demand: the game has no one-handed poses while %s (%s, kind %08X)", kStates[i].name, kind, unsigned(kindSeen));
            const uint32_t p = posesNow[i].exchange(0), m = movesNow[i].exchange(0);
            if (((p && p != taken[0][i]) || (m && m != taken[1][i])) && takenCount < 60) {
                if (p) taken[0][i] = p;
                if (m) taken[1][i] = m;
                ++takenCount, log("One Handed On Demand: the game took poses %08X, animation %08X while %s", unsigned(taken[0][i]), unsigned(taken[1][i]), kStates[i].name);
            }
        }
        if (const uint32_t u = otherUse.exchange(0); u && u != use) use = u, log("One Handed On Demand: the hands are in use for %08X (%s)", u, kind);
        if (const uint32_t w = styleWas.exchange(0); w && std::find(stylesTold, stylesTold + stylesCount, w) == stylesTold + stylesCount && stylesCount < int(std::size(stylesTold))) {
            stylesTold[stylesCount++] = w;
            if (const uint32_t is = styleIs) log("One Handed On Demand: carried in one hand, %08X in the place of %08X (%s)", is, w, kind);
            else log("One Handed On Demand: this person has no way to carry it in one hand in the place of %08X (%s)", w, kind);
        }
        if (const uint32_t w = styleOther.exchange(0); w && std::find(stylesTold, stylesTold + stylesCount, w) == stylesTold + stylesCount && stylesCount < int(std::size(stylesTold)))
            stylesTold[stylesCount++] = w, log("One Handed On Demand: way to move %08X left as it is (%s)", w, kind);
        if (const uint32_t g = bothSteps.exchange(0); g && g != bothTold) bothTold = g, log("One Handed On Demand: the game loads gun %08X only with both hands (%s)", g, kind);
        if (const uint32_t s = otherState.exchange(0); s && othersCount < int(std::size(others)) && std::find(others, others + othersCount, s) == others + othersCount) others[othersCount++] = s, log("One Handed On Demand: left to the game in weapon state %08X (%s)", s, kind);
        if (const uint32_t s = stepSeen.exchange(0); s && stepsCount < int(std::size(stepsTold)) && std::find(stepsTold, stepsTold + stepsCount, s) == stepsTold + stepsCount) stepsTold[stepsCount++] = s, log("One Handed On Demand: one hand for step %08X of the gun%s (%s)", s, s == kPump ? ", the pump or bolt" : "", kind);
        if (hipped && !std::exchange(told[0], true)) log("One Handed On Demand: aimed from the hip (%s)", kind);
        if (aimed && !std::exchange(told[1], true)) log("One Handed On Demand: shot with two hands (%s)", kind);
        if (changed && !std::exchange(told[3], true)) log("One Handed On Demand: a movement for one hand between two weapon states (%s)", kind);
        if (walls && !std::exchange(told[4], true)) log("One Handed On Demand: at a wall, the left arm stays down (%s)", kind);
        if (armLeft && !std::exchange(told[2], true)) log("One Handed On Demand: left hand off the gun (%s)", kind);
    }
}

// ---- Loading ----

static void leave() {
    leaving = true, rules = 0;
    hooksRemove();
}

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID ending) {
    if (reason == DLL_PROCESS_ATTACH) {
        self = module;
        DisableThreadLibraryCalls(module);
        if (const DWORD n = GetModuleFileNameW(module, usualIni, MAX_PATH); n > 4 && n < MAX_PATH) wcscpy_s(usualIni + n - 4, 5, L".ini");
        else usualIni[0] = 0;
        settings(false);
        unloadHandlerRegister(module, leave);
        scriptRegister(module, run);
    } else if (reason == DLL_PROCESS_DETACH) {
        scriptUnregister(self);
        if (!ending) leave();
    }
    return TRUE;
}
