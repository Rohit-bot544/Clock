#include <iostream>
#include <ctime>
#include<cmath>
#include <raylib.h>
using namespace std;

class Clock
{
public:
    Clock(int size, Vector2 pos) : size(size), pos(pos), hour(0), min(0), sec(0) {};
    void Draw() const;
    void update_clock();

private:
    void Draw_clk_body() const;
    void Draw_hour_marks() const;
    void Draw_nums() const;
    void Draw_min_hand(int minute) const;
    void Draw_hour_hand(int hour, int minute) const;
    void Draw_sec_hand(int sec, int offset) const;
    void Draw_Digi_Clock(int hour, int min, int sec) const;
    

    int size;
    Vector2 pos;
    int hour;
    int min;
    int sec;
};

Color sh = {180, 140, 60, 255} ; 
Color grey_or = {85, 95, 108, 255};
Color light_grey_ir = {245, 245, 245, 255};

void Clock ::Draw() const
{
    Draw_clk_body();
    Draw_hour_marks();
    Draw_nums() ;
    Draw_min_hand(min);
    Draw_hour_hand(hour, min);
    Draw_sec_hand(sec, 25);
    DrawCircleV(pos, 15, grey_or);
    Draw_Digi_Clock(hour, min, sec);
    DrawCircleV(pos, 5, sh);
}
void Clock ::Draw_clk_body() const
{
    DrawCircleV(pos, size, grey_or);
    DrawCircleV(pos, size - 25, light_grey_ir);
    DrawCircleV(pos, size - 35, RAYWHITE);
}
void Clock ::Draw_hour_marks() const
{
    float rect_width = 12;
    float rect_height = size;
    Rectangle rect = {pos.x, pos.y, rect_width, rect_height};
    for (int i = 0; i < 12; i++)
    {
        DrawRectanglePro(rect, {rect_width / 2, rect_height}, i * 30, grey_or);
    }
    DrawCircleV(pos, size - 40, RAYWHITE);
}

void Clock ::Draw_min_hand(int minute) const
{
    float minhand_w = 10;
    float minhand_h = size * 0.7;
    Color min =  {40, 40, 45, 255} ; 
    Rectangle rect = {pos.x, pos.y, minhand_w, minhand_h};
    int ang = minute * 6;
    DrawRectanglePro(rect, {minhand_w / 2, minhand_h}, ang, min);
}
void Clock ::Draw_hour_hand(int hour, int minute) const
{
    float minhand_w = 15;
    float minhand_h = size * 0.5;
    Color hr =  {40, 40, 45, 255} ; 
    Rectangle rect = {pos.x, pos.y, minhand_w, minhand_h};
    float ang = (float)hour * 30 + minute * 0.5;
    DrawRectanglePro(rect, {minhand_w / 2, minhand_h}, ang, hr);
}

void Clock ::Draw_sec_hand(int sec, int offset) const
{
    float minhand_w = 7;
    float minhand_h = size * 0.9 ; 
    Rectangle rect = {pos.x, pos.y, minhand_w, minhand_h};
    int ang = sec * 6;
    DrawRectanglePro(rect, {minhand_w / 2, minhand_h - offset}, ang, sh);
}
void Clock ::update_clock()
{
    time_t t = time(NULL);
    tm *curr_time = localtime(&t);
    hour = curr_time->tm_hour % 12;
    min = curr_time->tm_min;
    sec = curr_time->tm_sec;
}
void Clock ::Draw_Digi_Clock(int hour, int min, int sec) const
{
    Color c = {255, 200, 50, 255};
    Font f = LoadFontEx("C:/Windows/Fonts/Arial.ttf", 50, 0, 0);
    // DrawText(TextFormat("%02d:%02d:%02d", hour, min, sec), 315, 725, 50, ORANGE);
    DrawTextEx(f, TextFormat("%02d:%02d:%02d", hour, min, sec), {285,725}, 60,5, c);
}
void Clock::Draw_nums() const {
    Font font = LoadFontEx("C:/Windows/Fonts/Arial.ttf", 50, 0, 0);
    for (int i = 1; i <= 12; i++) {
        float ang = (i * 30 - 90) * PI / 180.0f;
        float nx = pos.x + (size - 60) * cos(ang);
        float ny = pos.y + (size - 60) * sin(ang);
        
        const char* text = TextFormat("%d", i);
        Vector2 textSize = MeasureTextEx(font, text, 28, 1);
        Vector2 textPos = {nx - textSize.x / 2, ny - textSize.y / 2};
        
        DrawTextEx(font, text, textPos, 28, 1, grey_or);
    }
}

int main()
{
    const int wx = 800;
    const int wy = 800;
    Color Bg = {45, 50, 58, 255};
    Clock clk{300, {400, 400}};

    InitWindow(wx, wy, "Clock");
    SetTargetFPS(60);
    while (WindowShouldClose() == false)
    {
        clk.update_clock();
        BeginDrawing();
        ClearBackground(Bg);
        clk.Draw();
        EndDrawing();
    }

    CloseWindow();
}
