#include "Room.h"
#include "Utils.h"

void Room::setRoom(int roomNumber) {
    currentRoomNumber = roomNumber;

    switch (roomNumber) {
    case 1:
        doors = room1.doors;
        numDoors = room1.numDoors;
        keys = room1.keys;
        numKeys = room1.numKeys;
        switches = room1.switches;
        numSwitches = room1.numSwitches;
        bombs = room1.bombs;
        numBombs = room1.numBombs;
        riddles = room1.riddles;
        numRiddle = room1.numRiddle;
        //----------spring----------------
        springs = room1.springs;
        numSprings = room1.numSprings;
        //-----------Torch-------------
        torches = room1.torches;
        numTorches = room1.numTorches;
        break;
    case 2:
        doors = room2.doors;
        numDoors = room2.numDoors;
        keys = room2.keys;
        numKeys = room2.numKeys;
        switches = room2.switches;
        numSwitches = room2.numSwitches;
        bombs = room2.bombs;
        numBombs = room2.numBombs;
        riddles = room2.riddles;
        numRiddle = room2.numRiddle;

        springs = room2.springs;
        numSprings = room2.numSprings;
        torches = room2.torches;
        numTorches = room2.numTorches;
        break;
    default:
        doors = nullptr;
        numDoors = 0;
        keys = nullptr;
        numKeys = 0;
        break;
    }
}

void Room::drawSelectedRoom() const {
    cls();

    switch (currentRoomNumber) {
    case 1:
    {
        //==========
        setRoomLight(false);
        //==========
        room1.draw();
        break;
    }
    case 2:

        //==========
        setRoomLight(true);
        //==========
        room2.draw();
        break;
    default:
        cout << "Empty Room" << endl;
        break;
    }
}

char Room::getCharAt(const Point& p) const {
    switch (currentRoomNumber) {
    case 1:
        return room1.getCharAt(p);
    case 2:
        return room2.getCharAt(p);
    default:
        return ' ';
    }
}



bool Room::canMoveTo(const Point& p) const {
    char c = getCharAt(p);
    return !(c == 'W' || c == 'w' || c == '#');
}
//--------------------------------------------

//-------------------------------

bool Room::nextMoveIsRiddle(const Point& p) const {
    char c = getCharAt(p);
    return (c=='?');
}

void Room::nextRoom() {
    if (currentRoomNumber == 1) {
        setRoom(2); // מעבר ל־Room2
    }
    else {
        lastRoom.draw();// move to end game room
        currentRoomNumber = 9;

    }
}

bool Room::isItem(const Point& p) const {
    char c = getCharAt(p);
    //if c is not empty char or side wall
    return (c != '#' && c !=' ');
}

//get px, py and return if this coord inside room(without side walls)
bool Room::isInside(int x, int y) const
{
    return (x > LeftFrame && x < RightFrame && y > UpperFrame && y < LowerFrame);
}

bool Room::isWall(const Point& p) const {
    char c = getCharAt(p);
    return (c == 'W' || c == 'w');
}

void Room::destroyWall(const Point& p) {
    int x = p.getX();
    int y = p.getY();

    // מוחק מהמסך
    gotoxy(x, y);
    std::cout << ' ';

    switch (currentRoomNumber)
    {
    case 1:
        room1.setRoomScreen(' ', x, y);   // מוחק מהמערך!
        break;

    case 2:
        room2.setRoomScreen2(' ', x, y);  // מוחק מהמערך!
        break;

    default:
        break;
    }
}


//-------------------------------------
    ///////////////////////////////////////SHAYLI////////////////////////////////////////////////////////////////

void Room::setCharAt(char c, int x, int y) {
    switch (currentRoomNumber) {
    case 1:
        room1.setRoomScreen(c, x, y);
        break;
    case 2:
        room2.setRoomScreen2(c, x, y);
        break;
    default:
        break;
    }
}

bool Room::isSpringAt(int x, int y) const {
    for (int i = 0; i < numSprings; ++i) {
        if (springs[i].isCellOfSpring(x, y)) {
            return true;
        }
    }
    return false;
}

bool Room::isKeyAt(int x, int y) const {
    for (int i = 0; i < numKeys; ++i) {
        if (!keys[i].isCollected() &&
            keys[i].getPosition().getX() == x &&
            keys[i].getPosition().getY() == y)
        {
            return true;
        }
    }
    return false;
}
bool Room::isBombAt(int x, int y) const {
    for (int i = 0; i < numBombs; ++i) {
        if (!bombs[i].isCollected() &&
            bombs[i].getPosition().getX() == x &&
            bombs[i].getPosition().getY() == y)
        {
            return true;
        }
    }
    return false;
}
bool Room::isSwitchAt(int x, int y) const {
    for (int i = 0; i < numSwitches; ++i) {
        if (switches[i].getPosition().getX() == x &&
            switches[i].getPosition().getY() == y)
        {
            return true;
        }
    }
    return false;
}
bool Room::isRiddleAt(int x, int y) const {
    for (int i = 0; i < numRiddle; ++i) {
        if (!riddles[i].isSolved() &&
            riddles[i].getPosition().getX() == x &&
            riddles[i].getPosition().getY() == y)
        {
            return true;
        }
    }
    return false;
}


