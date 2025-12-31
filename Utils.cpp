#include <iostream>
#include <windows.h> // Required for Windows API console functions
#include <cstdlib>

#include "Utils.h"

static bool COLOR_GAME = false;
static bool LIGHT_IN_ROOM = true;


void gotoxy(int x, int y) {
    std::cout.flush();
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor()//הסתרת הסמן
{
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO curInfo;
    GetConsoleCursorInfo(hStdOut, &curInfo);
    curInfo.bVisible = FALSE; // Set to TRUE to make it visible
    SetConsoleCursorInfo(hStdOut, &curInfo);
}

void cls()//ניקוי מסך
{
    system("cls");
}
//set the color print 
void setColor(int Color)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, Color); 
}

//set to white
void setDefaultColor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 7); // white
}

void setGameColor(bool game_Color )
{
    COLOR_GAME = game_Color;
}

bool getGameColor() {
    return COLOR_GAME;
}

void setRoomLight(bool Room_light)
{
    LIGHT_IN_ROOM = Room_light;
}

bool getRoomLight() {
    return LIGHT_IN_ROOM;
}

