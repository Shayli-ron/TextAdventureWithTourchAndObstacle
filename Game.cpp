#include <windows.h>
#include <iostream>
#include <conio.h>
#include "Keys.h"
#include "Game.h"
#include "Utils.h"




// מערכי מקשים סטטיים
static char keys1[7] = "WDXASE";  // כולל \0
static char keys2[7] = "ILMJKO";  // כולל \0

Game::Game()
    : room(),
    player1(Point(3, 9, 0, 0, '$'), keys1, room),
    player2(Point(4, 9, 0, 0, '&'), keys2, room)
    
{
    needToRedraw = 1;
}

void Game::setRedraw() {
    needToRedraw = !needToRedraw;
}

bool Game::isPlayersOnDoor()
{
    bool isPlayer1OnDoor = false;
    bool isPlayer2OnDoor = false;
    isPlayer1OnDoor = (player1.getPosition().getX() == room.doors[0].getPosition().getX()) && (player1.getPosition().getY() == room.doors[0].getPosition().getY());
    isPlayer2OnDoor = (player2.getPosition().getX() == room.doors[0].getPosition().getX()) && (player2.getPosition().getY() == room.doors[0].getPosition().getY());

    return( isPlayer1OnDoor&& isPlayer2OnDoor);
}


void Game::printPlayerDetails(Player& p)
{
    std::cout << " holding: ";
    if (!p.isHolding())
    {
        std::cout << "None";
    }
    else
    {
        if (p.getKeyHolding())
        {
            std::cout << "Key ";
        }
        else if (p.getBombHolding()) {
            std::cout << "Bomb";
        }
        else if (p.getTorchHolding())
        {
            std::cout << "Torch";
        }
    }
}

void Game::setColorGame(bool iscolor)
{
    if (iscolor)
    {
        useColorinGame = TRUE;
    }
    else
    {
        useColorinGame = FALSE;
    }
}


void Game::newGame()
{
    cls();
    if (useColorinGame)
    {
        player1.color(RED);
        player2.color(BLUE);

    }
    

    // ציור התחלתי של החדר והשחקנים
    room.drawSelectedRoom();
    player1.draw();
    player2.draw();

    //while we dont exit
    while (true) {
        bool toExit = false;
        // ציור מחדש אם צריך
        if (needToRedraw) {
            
            
            room.drawSelectedRoom();
            player1.draw();
            player2.draw();
            setRedraw();
        }

        // השחקנים נעים
        //player1.move();
        //player2.move();
        // השחקנים נעים
            ///////////////////////////////////////SHAYLI////////////////////////////////////////////////////////////////

        player1.move(player2);
        player2.move(player1);

        if ((player1.getPosition().getX() == player2.getPosition().getX())
            && (player1.getPosition().getY() == player2.getPosition().getY()))
        {
            int p1Speed=player1.getSpeed();
            int p1Duaration = player1.getDuration();
            Direction p1dir = player1.getDirection();

            int p2Speed = player2.getSpeed();
            int p2Duaration = player2.getDuration();
            Direction p2dir = player2.getDirection();

            if (p1Speed > p2Speed)
            {
                player2.setSpeedAndDiraction(p1Speed, p1dir, p1Duaration);

            }
            else if (p2Speed > p1Speed)
            {
                player1.setSpeedAndDiraction(p2Speed, p2dir, p2Duaration);

            }

        }


        // עדכון תחתית המסך עם סטטוס השחקנים
        if (useColorinGame)
        {
            setColor(RED);
        }
        gotoxy(3, Room::MAX_Y-4);
        std::cout << "Player1";
        printPlayerDetails(player1);
        if (useColorinGame)
        {
            setColor(BLUE);
        }
        std::cout << " | Player2";
        printPlayerDetails(player2);
        std::cout.flush();
        setDefaultColor();//set to white
        
        

        // בדיקה אם כל הדלתות פתוחות
        bool allDoorsOpen = true;
        
        for (int i = 0; i < room.numDoors; ++i) {
            if (!room.doors[i].canOpen()) {
                allDoorsOpen = false;
                room.doors[i].setColorDoor(REDBWHITE);
                break; // מספיק אחת סגורה כדי לעצור
            }
            else
            {
                room.doors[i].setColorDoor(GREENBWHITE);
            }
        }


        // PRINTING DETAILS
        //print room task
        for (int i = 0; i < room.numDoors; ++i) {
            if (getGameColor())
            {
                setColor(PURPLE);
            }

            gotoxy(65, Room::MAX_Y - 4);
            std::cout << " keys     " << room.doors[i].getKeysInserted() << "/" << room.doors[i].getrequiredKeys() << std::endl;
            gotoxy(65, Room::MAX_Y - 3);
            std::cout << " switches " << room.doors[i].getopenSwitches() << "/" << room.doors[i].getrequireSwitches() << std::endl;
            gotoxy(65, Room::MAX_Y - 2);
            std::cout  << " answers  " << room.doors[i].getcurrectAnswers() << "/" << room.doors[i].getrequireAnswers()<< std::endl;
            setDefaultColor();
        }

        //print door open or not message
        gotoxy(58, 6);
        if (getGameColor())
        {
            setColor(PURPLE);
        }
        if (allDoorsOpen)
        {
            std::cout << "THE DOOR IS OPEN ! ";
        }
        else
            std::cout << "THE DOOR IS CLOSED ";
        setDefaultColor();//set to white

        //print esc message
        gotoxy(56, 1);
        if (getGameColor())
        {
            setColor(GREY);
        }
        std::cout << " | Press ESC For Pause ";
        setDefaultColor();//set to white


        // מעבר לחדר הבא אם צריך
        if (allDoorsOpen&& isPlayersOnDoor()) {
            cls();
            room.nextRoom(); // Room מנהל איזה חדר להפעיל
            int currNumRoom = room.getNumRoom();
            switch (currNumRoom)
            {
            case 1:
            {
                
                player1.resetPosition(Point(7, 6, 0, 0, '$'));
                player2.resetPosition(Point(7, 12, 0, 0, '&'));
                break;
            }
            case 2:
            {
                
                player1.resetPosition(Point(75, 19, 0, 0, '$'));
                player2.resetPosition(Point(75, 15, 0, 0, '&'));
                break;
            }
            case 9:
            {
                toExit = TRUE;
                break;
            }
            default:
                break;
            }
            
            if (toExit)//exit after win
            {
                break;
            }
            // ציור מלא של החדר והשחקנים לאחר המעבר
            room.drawSelectedRoom();
            if (useColorinGame)
            {
                player1.color(RED);
                player2.color(BLUE);

            }
            player1.draw();
            player2.draw();
        }



        // קלט מהשחקנים
        if (_kbhit()) {
            char key = _getch();
            if (key == Keys::ESC) {
                //print esc+H message
                gotoxy(56, 2);
                if (getGameColor())
                {
                    setColor(GREY);
                }
                std::cout << " | Press H/h For Menu ";
                setDefaultColor();//set to white
                key = _getch();
                if (key == 'H' || key == 'h') break;
                else
                {
                    gotoxy(56, 2);
                    std::cout << "                      ";
                }
            }
            else {
                player1.handleKeyPressed(key);
                player2.handleKeyPressed(key);
            }
        }
       

        Sleep(100);
    }

    cls();
}


