// ViceHook SDK: value types of the GTA VI script VM.

#pragma once
#ifdef __cplusplus
#include <cstdint>
#define VH_STATIC_ASSERT static_assert
#else
#include <stdbool.h>
#include <stdint.h>
#define VH_STATIC_ASSERT _Static_assert
#endif

typedef uint64_t Any;
typedef uint32_t Hash;
typedef int BOOL;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

#pragma pack(push, 1)
#ifdef __cplusplus
struct Entity {
    uint64_t a = 0, b = 0;
    bool valid() const { return a != 0 || b != 0; }
    bool operator==(const Entity& o) const { return a == o.a && b == o.b; }
    bool operator!=(const Entity& o) const { return !(*this == o); }
};
typedef Entity Ped;
typedef Entity Vehicle;
typedef Entity Object;

struct Vector3 {
    float x = 0, y = 0, z = 0;
    float _w = 0;
};
#else
typedef struct Entity { uint64_t a, b; } Entity;
typedef Entity Ped;
typedef Entity Vehicle;
typedef Entity Object;
typedef struct Vector3 { float x, y, z, _w; } Vector3;
#endif
#pragma pack(pop)

VH_STATIC_ASSERT(sizeof(Entity) == 16, "two cells");
VH_STATIC_ASSERT(sizeof(Vector3) == 16, "two cells");