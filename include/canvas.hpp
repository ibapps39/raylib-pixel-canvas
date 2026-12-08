#pragma once
#include "common.hpp"
#include <cstddef>
#include <stack>

constexpr int ERROR = -1;
using Rect = Rectangle;
class CSquare
{
    public:
    Rect r;
    Color c;
    CSquare() = default;
    CSquare(Rect r, Color c) : r{r}, c{c}{}
    CSquare(Vec2 pt, float w, Color c) : c{c} 
    {
        Rectangle rec;
        rec.x = pt.x;
        rec.y = pt.y;
        rec.width = w;
        rec.height = w;
        r = rec;
    }
};
class Canvas // lines and canvas size determine spacing size
{
    private:
        RenderTexture2D rt2d;
        
    // Canvas
        Vec2i pos;
        float width, height;
        int linesX, linesY, count;
        int cell_size;
        float spacing_w, spacing_h;
        Color bgColor;
        Color lineColor;
        Rectangle src;
        Rectangle dst; 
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

        std::vector<CSquare> rGrid;
        std::stack<int> last_square_colored;


    
    void undo()
            {
                rGrid[last_square_colored.top()] = ColoredSquares.top();
                ColoredSquares.pop();
                last_square_colored.pop();
            }
    public:
        std::stack<CSquare> ColoredSquares;
        Color selected_color;
    Canvas()
    {
        
        width = .3*gResX;
        height = width;

        pos.x = gResX*.2;
        pos.y = gResY*.1;
        
        linesX = 10;
        linesY = linesX;
        count = linesX*linesY;
        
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

        last_square_colored.push(-1);
        
        // cols
        rGrid.resize(count);
        for (size_t s = 0; s < count; s++)
        {
            int x = (s%linesX * spacing_w);
            int y = (s/linesX * spacing_h);
            Vec2 sp = {.x = 1.0f*x, .y = 1.0f*y};
            rGrid[s] = CSquare(sp, spacing_w, bgColor);
        }
        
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
    void drawGrid(std::vector<CSquare>& rGrid)
    {
        for(auto r : rGrid)
        {
            DrawRectangle(r.r.x, r.r.y, r.r.width, r.r.height, r.c);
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
    int checkColorSquareCollision(Vec2 local_p, std::vector<CSquare>& rGrid)
    {
        for(size_t i = 0; i < rGrid.size(); i++)
        {
            if (CheckCollisionPointRec(local_p, rGrid[i].r)) { return i;}
        }
        return ERROR;
    }
    void colorSquare(std::vector<CSquare>& rGrid, int square_to_color, Color c)
    {
        rGrid[square_to_color].c = c;
    }
    void draw_cursor()
    {
        bool out = (MPOS.x < pos.x) || (MPOS.x > pos.x+width) || (MPOS.y < pos.y) || (MPOS.y > MPOS.y + pos.y);
        if(out) return;
        const Vec2 m = localize();
        int sq = checkColorSquareCollision(m, rGrid);
        Rectangle r = rGrid[sq].r;
        DrawRectangleLines(r.x, r.y, r.width, r.height, selected_color);
        DrawCircle(m.x, m.y, width*.005, selected_color);
        }
    void draw()
    {
        selected_color = RED;
        BeginTextureMode(this->rt2d);
            ClearBackground(bgColor);
            drawGrid(rGrid);
            drawGrid();
            if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                int square_to_color = checkColorSquareCollision(localize(), this->rGrid);
                if(square_to_color != ERROR) 
                {
                    ColoredSquares.push(rGrid[square_to_color]);
                    colorSquare(rGrid, square_to_color, selected_color);
                    last_square_colored.push(square_to_color);
                }
            }
            if(IsKeyPressed(KEY_U) && !ColoredSquares.empty())
            {
                undo();
            }
            draw_cursor();
            //DrawTexture(txImportedPhoto, pos.x, pos.y, WHITE);
        EndTextureMode();
        DrawTexturePro(rt2d.texture, src, dst, {0}, 0, WHITE);
    }
//     void print()
// {
//     exportedPhoto = LoadImageFromTexture(this->rt2d.texture);
//     ExportImage(exportedPhoto, "png");
// }
// };