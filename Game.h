  #pragma once
#include "Room.h"
#include "Player.h"

class Game {
    Room room; // מנהל את החדרים
    int needToRedraw = 1;

public:
    Player player1;
    Player player2;
    bool useColorinGame = false;
    Game();

    void setColorGame(bool iscolor);

    void newGame();
    void setRedraw();
    bool isPlayersOnDoor();

    void printPlayerDetails(Player& p);
};
