#include "common.hpp"
#include "camera.hpp"
#include "assets.hpp"
#include "misc.hpp"
#include "canvas.hpp"

void gUpdate()
{
    gRes = {.x = gResX, .y = gResY};
    MPOS = GetMousePosition();
}

int main(void)
{
    gResX = 1920;
    gResY = 1080;
    gRes = {.x = gResX, .y = gResY};
    
    const char* title = "Canvas";
    
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(gResX, gResY, title);
    
    Canvas c0;

    while (!WindowShouldClose())
    {
        gUpdate();
        BeginDrawing();
        ClearBackground(BLACK);
            c0.draw();
            if(IsKeyPressed(KEY_P)) c0.print();
        EndDrawing();
    }
    
    CloseWindow();
    return 0;
}