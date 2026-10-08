#pragma once
#include <stdint.h>
#include <stdio.h>

#define ASSERT(_e, ...) if (!(_e)) { \
    fprintf(stderr, "Assertion failed: (%s), file %s, line %d: ", #_e, __FILE__, __LINE__); \
    fprintf(stderr, __VA_ARGS__); \
    exit(1); \
}
typedef int64_t s64;
typedef int32_t s32;
typedef int16_t s16;
typedef int8_t s8;
typedef short s2;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t  u32;
typedef uint64_t u64;


typedef uintptr_t uptr;

typedef u64 size64;

typedef float f32;
typedef double f64;
typedef long double f128;


typedef bool b32;


typedef struct {int r,g,b,a; }Colori;

typedef struct {float r,g,b,a; }Colorf;
//vectors
typedef struct {int x, y;} Vec2i;
typedef struct {float x, y;} Vec2f;
typedef struct {int x,y,z;} Vec3i;
typedef struct {float x, y, z;} Vec3f;
typedef struct {float x, y, w, h;} Vec4f;

