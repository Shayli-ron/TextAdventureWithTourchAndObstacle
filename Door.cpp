#include "Door.h"

void Door:: draw() const {
    gotoxy(pos.getX(), pos.getY());
    if (getGameColor())
    {
        setColor(color);
    }
    std::cout << number;
    setDefaultColor();
}