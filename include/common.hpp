#pragma once

#include "raylib.h"
#include "raymath.h"

// Type Aliases
typedef Vector3 Vec3;
typedef Vector2 Vec2;

typedef struct Vec2i
{
    int x;
    int y;
} Vec2i;

Vec2i& operator*=(Vec2i& v, int i)
{
    v.x = v.x * i;
    v.y = v.y * i;
    return v;
}

Vec2i operator*(Vec2i v, int i)
{
    return v *= i;
}

Vec2i& operator*=(Vec2i& v, float i)
{
    v.x = (int)(v.x*i);
    v.y = (int)(v.y*i);
    return v;
}

Vec2i operator*(Vec2i v, float i)
{
    v *= i; 
    return v;
}

// Constants

inline int gResX;
inline int gResY;
inline Vec2i gRes;
inline Vec2 MPOS;


KeyboardKey MOV_UP_KEY    = KEY_W;
KeyboardKey MOV_DOWN_KEY  = KEY_S;
KeyboardKey MOV_LEFT_KEY  = KEY_A;
KeyboardKey MOV_RIGHT_KEY = KEY_D;
KeyboardKey RUN_KEY = KEY_RIGHT_SHIFT;
KeyboardKey RUN_KEY_2 = KEY_RIGHT_SHIFT;
KeyboardKey INV_KEY = KEY_I;

constexpr const char* EXAMPLE_PHOTO_PATH = "/Users/ian/VSCodeProjects/C++ Stuff/rayray_cpp/resources/textures/levels/test_level.png";

#define MOV_KEY_DOWN (IsKeyDown(MOV_UP_KEY) || IsKeyDown(MOV_DOWN_KEY) || IsKeyDown(MOV_LEFT_KEY) || IsKeyDown(MOV_RIGHT_KEY))
#define LR_DOWN (IsKeyDown(MOV_KEY_LEFT) || IsKeyDown(MOV_RIGHT_KEY))
#define SHIFT_DOWN (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT))
#define RUN_DOWN (IsKeyDown(RUN_KEY) || IsKeyDown(RUN_KEY_2))
