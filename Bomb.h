#pragma once
#include "Point.h"
#include <iostream>
#include "Utils.h"
#include <windows.h>

class Room;
class Bomb {
    Point p;          // מיקום הפצצה
    int timer = 5;    // סופר חזרה לפני פיצוץ
    bool active = false;
    bool exploded = false;
    int radius = 1;
    bool collected = false;
    int color = DARKRED;
    DWORD lastTime = 0; // טיימר אישי לכל פצצה


public:
    Bomb() {};
    Bomb(const Point& position, int rad) :p(position), radius(rad) {};

    //--------------------------------------------------------------
    Point& getPointKey() { return p; }
    //--------------------------------------------------------------

    const Point& getPosition() const { return p; }//return the position of the bomb
    bool isActive() {
        return active;
    }
    bool isExploded() const { return exploded; }//if the bomb exploded
    void collect() { collected = true; }//change bomb to collected
    bool isCollected() { return collected; }//if the bomb collected
    void drop() { collected = false; }
    void deactivate() { active = false; }
    void setCollected(bool state) { collected = state; }

    void draw() const;
    void setPointBomb(Point newpoint);//set xy coords of the key after disposing
    void tick(Room& room);        
    void explode(Room& room);
    void activate();

    
};