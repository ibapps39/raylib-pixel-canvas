#pragma once
#include "common.hpp"
#include <cstddef>
#include <stack>

class Canvas // lines and canvas size determine spacing size
{
    private:
        RenderTexture2D rt2d;
    // Canvas
        Vec2i pos;
        float width, height;
        int linesX, linesY;
        int cell_size;
        float spacing_w, spacing_h;
        Color bgColor;
        Color lineColor;
        Rectangle src;
        // = {.x = 0, .y = 0, .width = 0, .height = -height};
        Rectangle dst; 
        // = {.x = 0, .y = 0, .width = width, .height = height};
    // Photo
        Image photo;
        Texture2D tx;
    //Import/Export
        const char* importPath;
        Image importedPhoto;
        Texture2D txImportedPhoto;
        const char* exportPath;
        Image exportedPhoto;
        Texture2D txExportedPhoto;
    public:
        std::stack<Rectangle> pts;
    Canvas()
    {
        
        width = .3*gResX;
        height = width;

        pos.x = gResX*.2;
        pos.y = gResY*.1;
        
        linesX = 10;
        linesY = linesX;
        
        spacing_w = (int)floor(fminf(width/linesX, height/linesY));
        spacing_h = spacing_w;
        cell_size = spacing_w*spacing_h;

        bgColor = WHITE;
        lineColor = BLACK;

        photo = GenImageColor(width, height, bgColor);
        tx = LoadTextureFromImage(photo);
        
        importPath = "./resources/import/";
        importedPhoto = photo;
        txImportedPhoto = tx;
        
        exportPath = "./export/";
        exportedPhoto = photo;
        txExportedPhoto = tx;

        // photo space
        src.x = 0;
        src.y = 0;
        src.width = photo.width;
        src.height = -photo.height;
        // canvas space
        dst.x = pos.x;
        dst.y = pos.y;
        dst.width = width;
        dst.height = height;

        rt2d = LoadRenderTexture(width, height);
    }
    ~Canvas() = default;
    void drawGrid() // in texture space
    {
        // cols
        for (size_t col = 0; col < linesX; col++)
        {
            int x = (col*spacing_w);
            DrawLine(x, 0, x, rt2d.texture.height, lineColor);
        }
        // rows
        for (size_t row = 0; row < linesY; row++)
        {
            int y = (row*spacing_h);
            DrawLine(0, y, rt2d.texture.width, y, lineColor);
        }
    }
    Vec2 localize()
    {
        const Vec2 m = MPOS;
        const float mx = m.x - pos.x;
        const float my = m.y - pos.y;
        const float x = mx*(width/dst.width);
        const float y = my*(height/dst.height);
        const Vec2 local_pos = {.x = x, .y = y}; 
        return local_pos; 
    }
    Rectangle toLocalRect(Vec2 local_pt)
    {
        // reconile local_pt to a rectangle in the grid
    }
    void draw()
    {
        BeginTextureMode(this->rt2d);
            ClearBackground(bgColor);
            drawGrid();
            Vec2 m = localize();
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                
            }
            if(IsMouseButtonPressed(KEY_U)) pts.pop();
            for (size_t i = 0; i < pts.size(); i++)
            {
                DrawRectangle()
            }
            
            //DrawTexture(txImportedPhoto, pos.x, pos.y, WHITE);
        EndTextureMode();
        DrawTexturePro(rt2d.texture, src, dst, {0}, 0, WHITE);
    }
};