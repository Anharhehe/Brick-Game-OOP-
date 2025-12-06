//============================================================================
// Name        : .cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Centipede...
//============================================================================

#ifndef CENTIPEDE_CPP_
#define CENTIPEDE_CPP_
#include "lives.h"
#include "util.h"
#include "ball.h"
#include "canvass.h"
#include "score.h"
#include "BRICK.h"
#include "paddle.h"
#include <iostream>
#include <string>
#include <unordered_set>
#include <ctime>
#include <cstring>
#include <string.h>
#include <fstream>
#include "power.h"
#include "GAME.h"
#include <cmath> // for basic math functions such as cos, sin, sqrt
using namespace std;

// seed the random numbers generator by current time (see the documentation of srand for further help)...

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height)
{

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

/*
 * Main Canvas drawing function.
 * */

// int dx=400;
Game game;
void GameDisplay() /**/
{
    // srand(time(0));
    // set the background color using function glClearColor.
    // to change the background play with the red, green and blue values below.
    // Note that r, g and b values must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.

    glClearColor(0 /*Red Component*/, 0,                         // 148.0/255/*Green Component*/,
                 0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
    glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors
    // srand(time(0));

//---------------------------------------------endgame screen-----------------------------------------------------------------------//

    int xm = 300, ym = 500;
    if (game.c.endpage)
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors

        DrawString(400, 350, "Abdullah, this time your score was : ", colors[GREEN]);
        string haha;
        haha = to_string(game.score.getscore());
        DrawString(800, 350, haha, colors[WHITE]);
        ofstream outFile("record.txt", ios::app);
        if (outFile.is_open())
        {

            outFile << "Player Score: " << game.score.getscore() << endl;

            outFile.close();

            // cout << "Score saved to 'record.txt'." << endl;
        }
        else
        {
            // cout << "Error opening the file for writing!" << endl;
        }
        //    glutSwapBuffers();
    }

//----------------------------------------------------leaderboard page-------------------------------------------------------------------------------------//

    if (game.c.leaderboard) 
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors

        DrawSquare(0, 0, 1200, colors[BLACK]);

        DrawString(400, 550, "Abdullah your scores are : ", colors[GREEN]);

        ifstream inFile("record.txt");
        if (inFile.is_open())
        {
            string lines[1000];
            int lineCount = 0;
            int lineNum = 1;
            int count = 1;
            unordered_set<string> printedScores;
            while (getline(inFile, lines[lineCount]) && lineCount < 1000)
            {
                lineCount++;
            }

            for (int i = 0; i < lineCount - 1; i++)
            {
                for (int j = 0; j < lineCount - i - 1; j++)
                {
                    if (lines[j] < lines[j + 1])
                    {
                        swap(lines[j], lines[j + 1]);
                    }
                }
            }

            for (int i = 0; i < lineCount; i++)
            {
                if (printedScores.find(lines[i]) == printedScores.end())
                {
                    DrawString(200, 450 - lineNum, "rank... " + to_string(count) + "... " + lines[i], colors[WHITE]);
                    lineNum += 20;
                    count += 1;
                    printedScores.insert(lines[i]);
                }

                for (int j = 0; j < 100 && count % 101 != 0; j++)
                {
                }
            }

            inFile.close();
        }

        // glutSwapBuffers();
    }
    
    //---------------------------------------------------menu-------------------------------------------------------------------------------//

    if (game.c.menu) //////////// if menu is true it will show the menu page
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors

        DrawSquare(0, 0, 1200, colors[BLACK]);
        DrawString(350, 800, "... BRICK GAME (NOKIA 3310)...", colors[GREEN]);
        DrawString(400, 650, "PLAY LEVEL 1... (press A,a)", colors[GREEN]);
        DrawString(400, 550, "PLAY LEVEL 2... (press S,s)", colors[GREEN]);
        DrawString(400, 450, "PLAY LEVEL 3... (press D,d)", colors[GREEN]);
        DrawString(400, 350, "VIEW LEADERBOARD... (press L,l)", colors[GREEN]);
        DrawLine(200, 200, 800, 200, 1, colors[GREEN]);
        DrawLine(800, 200, 800, 700, 1, colors[GREEN]);
        DrawLine(800, 700, 200, 700, 1, colors[GREEN]);
        DrawLine(200, 700, 200, 200, 1, colors[GREEN]);
        DrawString(390, 100, "...Made by ABDULLAH...", colors[GREEN]);
        DrawString(350, 50, "...To exit the game press Esc...", colors[GREEN]);

        // glutSwapBuffers();
    }

    //-------------------------------------------------------------------------------LEVEL 1------------------------------------------------------------------------------------------------------//

    if (game.c.level1)
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors

        game.canvas.drawCanvas();
        game.ball.drawBall();
        game.paddle.drawpaddle();

        //------------DRAWING POWER OBJECTS AND BRICKS--------//
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 5; j++)
            {

                game.pup[i][j].draw(game.brick[i][j].getColor());
                game.brick[i][j].draw();
            }
        }

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (game.brick[i][j].getbool() && game.brick[i][j].getCollisionCount() == 0)
                {
                    //  draw the power object if its collision count is 0
                    game.pup[i][j].draw(game.brick[i][j].getColor());
                }
            }
        }
        DrawString(350, 800, "To end the game, press E or e", colors[GREEN]);

        Score::score();
        Lives::lives();
        DrawString(0, 10, "232585/ABDULLAH BUTT ", colors[WHITE]);

        // glutSwapBuffers();
    }

    //---------------------------------LEVEL 2----------------------------------------------------------------//

    if (game.c.level2)
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors

        game.canvas.drawCanvas();
        game.ball.drawBall();
        game.paddle.drawpaddle();

        for (int k = 0; k < 5; k++)
        {
            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 4; j++)
                {

                    game.pup2[k][i][j].draw(game.brick2[k][i][j].getColor());
                    game.brick2[k][i][j].draw();
                }
            }
        }

        for (int k = 0; k < 5; k++)
        {
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    if (game.brick2[k][i][j].getbool() && game.brick2[k][i][j].getCollisionCount() == 0)
                    {
                        //  draw the power object if  collision count is 0
                        game.pup2[k][i][j].draw(game.brick2[k][i][j].getColor());
                    }
                }
            }
        }

        Score::score();
        Lives::lives();
        DrawString(0, 10, "232585/ABDULLAH BUTT ", colors[WHITE]);
        // glutSwapBuffers();
    }
    
    //-------------------------------------------------------------------GAME LEVEL 3---------------------------------------------------------//
    
    if (game.c.level3)
    {
        glClearColor(0 /*Red Component*/, 0.0 /*Green Component*/,
                     0.0 /*Blue Component*/, 0 /*Alpha component*/); // Red==Green==Blue==1 --> White Colour
        glClear(GL_COLOR_BUFFER_BIT);                                // Update the colors
        
        game.canvas.drawCanvas();
        game.ball.drawBall();
        game.paddle.drawpaddle();
        game.paddle2.drawpaddle();
        for (int i = 0; i < 12; i++)
        {
            for (int j = 0; j < 11; j++)
            {

                game.pup3[i][j].draw(game.brick3[i][j].getColor());
                game.brick3[i][j].draw();
            }
            for (int i = 0; i < 12; i++)
            {
                for (int j = 0; j < 11; j++)
                {
                    if (game.brick3[i][j].getbool() && game.brick3[i][j].getCollisionCount() == 0)
                    {
                        //  draw the power object if its collision count is 0
                        game.pup3[i][j].draw(game.brick3[i][j].getColor());
                    }
                }
            }
        }
        Score::score();
        Lives::lives();
        DrawString(0, 10, "232585/ABDULLAH BUTT ", colors[WHITE]);
    }

    glutSwapBuffers(); // do not modify this line..
}
/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
 * is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 *
 * */

void NonPrintableKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/)
    {
        // what to do when left key is pressed...
    }
    else if (key == GLUT_KEY_RIGHT /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/)
    {
        // dx++;
    }
    else if (key == GLUT_KEY_UP /*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/)
    {
    }

    else if (key == GLUT_KEY_DOWN /*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/)
    {
    }

    /* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
     * this function*/

    glutPostRedisplay();
}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == 27 /* Escape key ASCII*/)
    {
        exit(1); // exit the program when escape key is pressed.
    }

    if (key == 'b' || key == 'B')
    {
        // Key for placing the bomb
        cout << "b pressed" << endl;
    }

    if (key == 'w') {
    // Move the paddle left by a certain amount
    int newX = game.paddle2.getX() - 15; // Define paddleMovementStep as per your requirement
    if (newX < 0) {
        newX = 0; // Ensure paddle doesn't go beyond the left boundary
    }
    game.paddle2.changeX(newX); // Update the paddle's x-coordinate
}

if (key == 'r') {
    // Move the paddle right by a certain amount
    int newX = game.paddle2.getX() + 15; // Define paddleMovementStep as per your requirement
    if (newX > 920) {
        newX = 920; // Ensure paddle doesn't go beyond the right boundary
    }
    game.paddle2.changeX(newX); // Update the paddle's x-coordinate
}


    // Toggle menu and name flags for 'A', 'S', and 'D' keys
    if (key == 'A' || key == 'a')
    {
        game.c.menu = false;
        game.c.level1 = true;
        game.c.level2 = false;
        game.c.level3 = false;
        game.c.endpage = false;
    }
    if (key == 'S' || key == 's')
    {
        game.c.menu = false;
        game.c.level1 = false;
        game.c.level2 = true;
        game.c.level3 = false;
        game.c.endpage = false;
    }
    if (key == 'D' || key == 'd')
    {
        game.c.menu = false;
        game.c.level1 = false;
        game.c.level2 = false;
        game.c.level3 = true;
        game.c.endpage = false;
    }
    if (game.c.level1)
    {
        if (key == 'E' || key == 'e')
        {
            game.c.menu = false;
            game.c.level1 = false;
            game.c.level2 = false;
            game.c.level3 = false;
            game.c.endpage = true;
        }
    }

    if (game.c.menu)
    {
        if (key == 'L' || key == 'l')
        {
            game.c.menu = false;
            game.c.level1 = false;
            game.c.level2 = false;
            game.c.level3 = false;
            game.c.endpage = false;
            game.c.leaderboard = true;
        }
    }

    glutPostRedisplay();
}

/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */
void MouseMoved(int x, int y)
{
    // Ensure that the paddle's position stays within the range of 0 to 920 (1020 - paddle width)
    if (x >= 0 && x <= 920)
    {
        game.paddle.changeX(x); // Update the paddle's x-coordinate
    }
    else if (x < 0)
    {
        game.paddle.changeX(0); // Move the paddle to the leftmost position
    }
    else
    {
        game.paddle.changeX(920); // Move the paddle to the rightmost position
    }
    // cout<<paddle.getX()<<" " <<endl;
    //  Redraw the scene
    glutPostRedisplay();
}

void Timer(int m)
{

    //-----------------collision of ball with walls----//

if(game.c.level1 || game.c.level2){
    if (game.ball.getballX() >= 1020)
    {
        game.ball.reverseXDirection();
        game.ball.changeX(-10 * game.ball.getdx());
    }
    else if (game.ball.getballX() <= 0)
    {
        game.ball.reverseXDirection();
        game.ball.changeX(10 * game.ball.getdx());
    }
    else
    {
        game.ball.changeX(10);
    }

    if (game.ball.getbally() >= 840)
    {
        game.ball.reverseYDirection();
        game.ball.changeY(-10 * game.ball.getdy());
    }
    else if (game.ball.getbally() <= 0)
    {
        game.ball.reverseYDirection();
        game.ball.changeY(10 * game.ball.getdy());
    }
    else if (game.ball.getbally() < 55)
    {
        Lives::l--;
        if (Lives::l == 2 || Lives::l == 1)
        {

            // Reset the ball to its initial position
            game.ball.setballX(500);
            game.ball.setballY(130);
            game.ball.reverseYDirection();

            game.ball.changeY(15 * game.ball.getdy());
        }
    }
    else
    {
        game.ball.changeY(10);
    }

    if (Lives::l == 0)
    {
        game.c.menu = false;
        game.c.level1 = false;
        game.c.level2 = false;
        game.c.level3 = false;
        game.c.endpage = true;
    }
}
//-----------------------------Condition of ball with walls for level 3-----------------------------------------------------------------------------------------------//

if(game.c.level3)
{
 if (game.ball.getballX() >= 1020)
    {
        game.ball.reverseXDirection();
        game.ball.changeX(-10 * game.ball.getdx());
    }
    else if (game.ball.getballX() <= 0)
    {
        game.ball.reverseXDirection();
        game.ball.changeX(10 * game.ball.getdx());
    }
    else
    {
        game.ball.changeX(10);
    }

    if (game.ball.getbally() >= 840)
    {
        game.ball.reverseYDirection();
        game.ball.changeY(-10 * game.ball.getdy());
    }
    else if (game.ball.getbally() <= 0)
    {
        game.ball.reverseYDirection();
        game.ball.changeY(10 * game.ball.getdy());
    }
    else if (game.ball.getbally() < 55 ||game.ball.getbally() > 820 )
    {
        Lives::l--;
        if (Lives::l == 2 || Lives::l == 1)
        {

            // Reset the ball to its initial position
            game.ball.setballX(500);
            game.ball.setballY(130);
            game.ball.reverseYDirection();

            game.ball.changeY(15 * game.ball.getdy());
        }
    }
    else
    {
        game.ball.changeY(10);
    }

    if (Lives::l == 0)
    {
        game.c.menu = false;
        game.c.level1 = false;
        game.c.level2 = false;
        game.c.level3 = false;
        game.c.endpage = true;
    }
}

    //-----------------------------------------BALL AND BRICKS FOR LEVEL 1-----------------------------------------------------//

    if (game.c.level1)
    {
        bool powerdrop = 1;
        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (!game.brick[i][j].getbool())
                {
                    if (game.ball.getballX() >= game.brick[i][j].getx() && game.ball.getballX() <= game.brick[i][j].getx() + 50 &&
                        game.ball.getbally() >= game.brick[i][j].gety() && game.ball.getbally() <= game.brick[i][j].gety() + 20)
                    {
                        if (game.brick[i][j].getColor() == 1)
                        {
                            game.ball.setballcolor(1);
                        }

                        if (game.brick[i][j].getColor() == 3)
                        {
                            game.ball.setballcolor(3);
                        }

                        if (game.brick[i][j].getColor() == 2)
                        {
                            game.ball.setballcolor(2);
                        }

                        if (game.brick[i][j].getColor() == 4)
                        {
                            game.ball.setballcolor(4);
                        }

                        game.brick[i][j].incrementCollisionCount();

                        if (game.brick[i][j].getCollisionCount() == 2 && game.brick[i][j].getColor() == 1)
                        {
                            // Destroy the pink brick after two collisions
                            game.brick[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup[i][j].setdrop(true);
                        }
                        else if (game.brick[i][j].getCollisionCount() == 3 && (game.brick[i][j].getColor() == 3))
                        {
                            // Destroy red bricks and blue after three collisions
                            game.brick[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup[i][j].setdrop(true);
                            // game.ball.setballcolor(3);
                        }
                        if (game.brick[i][j].getCollisionCount() == 3 && (game.brick[i][j].getColor() == 2))
                        {

                            game.brick[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup[i][j].setdrop(true);
                            // game.ball.setballcolor(2);
                        }
                        if (game.brick[i][j].getCollisionCount() == 1 && game.brick[i][j].getColor() == 4)
                        {
                            // Destroy the Green brick after one collisions
                            game.brick[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup[i][j].setdrop(true);
                            // game.ball.setballcolor(4);
                        }

                        game.ball.reverseYDirection();
                    }
                }
            }
        }

        if (powerdrop)
        {
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 5; j++)
                {

                    if (game.pup[i][j].getdrop())
                    {
                        // cout<<"True"<<endl;
                        game.pup[i][j].changeY();
                    }
                }
            }
        }
    }

    //------------------------------------bricks for level 2---------------------------------------------------------//

    if (game.c.level2)
    {
        bool powerdrop = 1;
        for (int k = 0; k < 5; k++)
        {

            for (int i = 0; i < 5; i++)
            {
                for (int j = 0; j < 4; j++)
                {
                    if (!game.brick2[k][i][j].getbool())
                    {
                        if (game.ball.getballX() >= game.brick2[k][i][j].getx() && game.ball.getballX() <= game.brick2[k][i][j].getx() + 50 &&
                            game.ball.getbally() >= game.brick2[k][i][j].gety() && game.ball.getbally() <= game.brick2[k][i][j].gety() + 20)
                        {
                            if (game.brick2[k][i][j].getColor() == 1)
                            {
                                game.ball.setballcolor(1);
                            }

                            if (game.brick2[k][i][j].getColor() == 3)
                            {
                                game.ball.setballcolor(3);
                            }

                            if (game.brick2[k][i][j].getColor() == 2)
                            {
                                game.ball.setballcolor(2);
                            }

                            if (game.brick2[k][i][j].getColor() == 4)
                            {
                                game.ball.setballcolor(4);
                            }

                            game.brick2[k][i][j].incrementCollisionCount();

                            if (game.brick2[k][i][j].getCollisionCount() == 2 && game.brick2[k][i][j].getColor() == 1)
                            {
                                // Destroy the pink brick after two collisions
                                game.brick2[k][i][j].destroyed();
                                Score::sc++;
                                powerdrop = 1;
                                game.pup2[k][i][j].setdrop(true);
                            }
                            else if (game.brick2[k][i][j].getCollisionCount() == 3 && (game.brick2[k][i][j].getColor() == 3))
                            {
                                // Destroy red bricks and blue after three collisions
                                game.brick2[k][i][j].destroyed();
                                Score::sc++;
                                powerdrop = 1;
                                game.pup2[k][i][j].setdrop(true);
                                // game.ball.setballcolor(3);
                            }
                            if (game.brick2[k][i][j].getCollisionCount() == 3 && (game.brick2[k][i][j].getColor() == 2))
                            {

                                game.brick2[k][i][j].destroyed();
                                Score::sc++;
                                powerdrop = 1;
                                game.pup2[k][i][j].setdrop(true);
                                // game.ball.setballcolor(2);
                            }
                            if (game.brick2[k][i][j].getCollisionCount() == 1 && game.brick2[k][i][j].getColor() == 4)
                            {
                                // Destroy the Green brick after one collisions
                                game.brick2[k][i][j].destroyed();
                                Score::sc++;
                                powerdrop = 1;
                                game.pup2[k][i][j].setdrop(true);
                                // game.ball.setballcolor(4);
                            }

                            game.ball.reverseYDirection();
                        }
                    }
                }
            }
        }

        if (powerdrop)
        {
            for (int k = 0; k < 5; k++)
            {
                for (int i = 0; i < 10; i++)
                {
                    for (int j = 0; j < 5; j++)
                    {

                        if (game.pup2[k][i][j].getdrop())
                        {
                            // cout<<"True"<<endl;
                            game.pup2[k][i][j].changeY();
                        }
                    }
                }
            }
        }
    }
//-----------------------------------------for ball and bricks of level 3-------------------------------------------------------------------------------------------//

if (game.c.level3)
    {
        bool powerdrop = 1;
        for (int i = 0; i < 12; i++)
        {
            for (int j = 0; j < 11; j++)
            {
                if (!game.brick3[i][j].getbool())
                {
                    if (game.ball.getballX() >= game.brick3[i][j].getx() && game.ball.getballX() <= game.brick3[i][j].getx() + 50 &&
                        game.ball.getbally() >= game.brick3[i][j].gety() && game.ball.getbally() <= game.brick3[i][j].gety() + 20)
                    {
                        if (game.brick3[i][j].getColor() == 1)
                        {
                            game.ball.setballcolor(1);
                        }

                        if (game.brick3[i][j].getColor() == 3)
                        {
                            game.ball.setballcolor(3);
                        }

                        if (game.brick3[i][j].getColor() == 2)
                        {
                            game.ball.setballcolor(2);
                        }

                        if (game.brick3[i][j].getColor() == 4)
                        {
                            game.ball.setballcolor(4);
                        }

                        game.brick3[i][j].incrementCollisionCount();

                        if (game.brick3[i][j].getCollisionCount() == 2 && game.brick3[i][j].getColor() == 1)
                        {
                            // Destroy the pink brick after two collisions
                            game.brick3[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup3[i][j].setdrop(true);
                        }
                        else if (game.brick3[i][j].getCollisionCount() == 3 && (game.brick3[i][j].getColor() == 3))
                        {
                            // Destroy red bricks and blue after three collisions
                            game.brick3[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup3[i][j].setdrop(true);
                            // game.ball.setballcolor(3);
                        }
                        if (game.brick3[i][j].getCollisionCount() == 3 && (game.brick3[i][j].getColor() == 2))
                        {

                            game.brick3[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup3[i][j].setdrop(true);
                            // game.ball.setballcolor(2);
                        }
                        if (game.brick3[i][j].getCollisionCount() == 1 && game.brick3[i][j].getColor() == 4)
                        {
                            // Destroy the Green brick after one collisions
                            game.brick3[i][j].destroyed();
                            Score::sc++;
                            powerdrop = 1;
                            game.pup3[i][j].setdrop(true);
                            // game.ball.setballcolor(4);
                        }

                        game.ball.reverseYDirection();
                    }
                }
            }
        }

        if (powerdrop)
        {
            for (int i = 0; i < 12; i++)
            {
                for (int j = 0; j < 11; j++)
                {

                    if (game.pup3[i][j].getdrop())
                    {
                        // cout<<"True"<<endl;
                        game.pup3[i][j].changeY();
                    }
                }
            }
        }
    }




    //---------------------collision of paddle and ball-----------------------------//
    
    if (game.ball.getballX() >= game.paddle.getX() && game.ball.getballX() <= game.paddle.getX() + game.paddle.getlength() &&
        game.ball.getbally() >= game.paddle.getY() && game.ball.getbally() <= game.paddle.getY() + game.paddle.getheight())
    {

        if (game.ball.getballcolor() == 1)
        {
            game.paddle.setpadcolor(1);
        }
        if (game.ball.getballcolor() == 2)
        {
            game.paddle.setpadcolor(2);
        }

        if (game.ball.getballcolor() == 3)
        {
            game.paddle.setpadcolor(3);
        }

        if (game.ball.getballcolor() == 4)
        {
            game.paddle.setpadcolor(4);
        }

        if (game.ball.getballX() > game.paddle.getX() + 50)
        {
            // If it hits the right side, reverse its X direction and move it to the right
            game.ball.changeX(-10 * game.ball.getdx());
        }
        else
        {
            // If it hits the left side, reverse its X direction and move it to the left
            game.ball.changeX(10 * game.ball.getdx());
        }
        game.ball.reverseYDirection();
        game.ball.changeY(10 * game.ball.getdy());
    }
    
    //------------------------------------------COLLISION OF PADDLE AND BALL FOR LEVEL 3----------------------------------------------------------------------//
    
    if(game.c.level3){
       if (game.ball.getballX() >= game.paddle2.getX() && game.ball.getballX() <= game.paddle2.getX() + game.paddle2.getlength() &&
        game.ball.getbally() >= game.paddle2.getY() && game.ball.getbally() <= game.paddle2.getY() + game.paddle2.getheight())
    {

        if (game.ball.getballcolor() == 1)
        {
            game.paddle2.setpadcolor(1);
        }
        if (game.ball.getballcolor() == 2)
        {
            game.paddle2.setpadcolor(2);
        }

        if (game.ball.getballcolor() == 3)
        {
            game.paddle2.setpadcolor(3);
        }

        if (game.ball.getballcolor() == 4)
        {
            game.paddle2.setpadcolor(4);
        }

        if (game.ball.getballX() > game.paddle2.getX() + 50)
        {
            // If it hits the right side, reverse its X direction and move it to the right
            game.ball.changeX(-10 * game.ball.getdx());
        }
        else
        {
            // If it hits the left side, reverse its X direction and move it to the left
            game.ball.changeX(10 * game.ball.getdx());
        }
        game.ball.reverseYDirection();
        game.ball.changeY(-10 * game.ball.getdy());
    }
    }

    //----------------------------COLLISION of paddle and power level 1------------------------//

    if (game.c.level1)
    {
        bool coll = 0;

        for (int i = 0; i < 10; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (!game.pup[i][j].getdestruct())
                {
                    if (game.pup[i][j].getX() >= game.paddle.getX() && game.pup[i][j].getX() <= game.paddle.getX() + game.paddle.getlength() &&
                        game.pup[i][j].getY() >= game.paddle.getY() && game.pup[i][j].getY() <= game.paddle.getY() + game.paddle.getheight())
                    {
                        if (game.pup[i][j].getcolor() == 4)
                        {
                            game.pup[i][j].setdestruct();
                            game.paddle.changelength(2);
                        }

                        if (game.pup[i][j].getcolor() == 1)
                        {
                            game.pup[i][j].setdestruct();
                            game.paddle.changelength(-2);
                        }

                        if (game.pup[i][j].getcolor() == 3)

                        {
                            game.pup[i][j].setdestruct();
                            coll = 1;
                            if (coll)
                            {
                                cout << coll;
                                int x = game.gettime();
                                game.settime(++x);
                                cout << x << " ";
                            }
                            game.setTime(10.0);

                            if (game.gettime() == 7)
                            {
                                cout << "t";
                                game.setTime(50.0);
                                if (game.getTime() == 50.0)
                                   
                                coll = 0;
                                game.settime(0);
                            }
                        }

                        if (game.pup[i][j].getcolor() == 2)
                        {
                            game.pup[i][j].setdestruct();
                            coll = 1;
                            if (coll)
                            {
                                int x = game.gettime();
                                game.settime(++x);
                                cout << x << " ";
                            }

                            game.setTime(70.0);

                            if (game.gettime() == 7)
                            {
                                cout << "t";
                                game.setTime(50.0);
                                if (game.getTime() == 50.0)
                                   
                                coll = 0;
                                game.settime(0);
                            }
                        }
                    }
                }
            }
        }
    }

    //------------------------			for level 2 paddle and power 			------------------------------------//

    if (game.c.level2)
    {
        bool coll = 0;

        for (int k = 0; k < 5; k++)
        {
            for (int i = 0; i < 10; i++)
            {
                for (int j = 0; j < 5; j++)
                {
                    if (!game.pup2[k][i][j].getdestruct())
                    {
                        if (game.pup2[k][i][j].getX() >= game.paddle.getX() && game.pup2[k][i][j].getX() <= game.paddle.getX() + game.paddle.getlength() &&
                            game.pup2[k][i][j].getY() >= game.paddle.getY() && game.pup2[k][i][j].getY() <= game.paddle.getY() + game.paddle.getheight())
                        {
                            if (game.pup2[k][i][j].getcolor() == 4)
                            {
                                game.pup2[k][i][j].setdestruct();
                                game.paddle.changelength(2);
                            }

                            if (game.pup2[k][i][j].getcolor() == 1)
                            {
                                game.pup2[k][i][j].setdestruct();
                                game.paddle.changelength(-2);
                            }

                            if (game.pup2[k][i][j].getcolor() == 3)

                            {
                                game.pup2[k][i][j].setdestruct();
                                coll = 1;
                                if (coll)
                                {
                                    cout << coll;
                                    int x = game.gettime();
                                    game.settime(++x);
                                    cout << x << " ";
                                }
                                game.setTime(10.0);

                                if (game.gettime() == 7)
                                {
                                    // cout<<"t";
                                    game.setTime(50.0);
                                    if (game.getTime() == 50.0)
                                        // cout<<"IJAZ SAHAB ";
                                        coll = 0;
                                    game.settime(0);
                                }
                            }

                            if (game.pup2[k][i][j].getcolor() == 2)
                            {
                                game.pup2[k][i][j].setdestruct();
                                coll = 1;
                                if (coll)
                                {
                                    int x = game.gettime();
                                    game.settime(++x);
                                    cout << x << " ";
                                }

                                game.setTime(70.0);

                                if (game.gettime() == 7)
                                {
                                    cout << "t";
                                    game.setTime(50.0);
                                    if (game.getTime() == 50.0)
                                    
                                    coll = 0;
                                    game.settime(0);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    
    //-------------------------------------CONDITION FOR LEVEL 3 FOR PADDLES AND POWERS-----------------------------------------------------------------------//

if (game.c.level3)
    {
        bool coll = 0;

        for (int i = 0; i < 11; i++)
        {
            for (int j = 0; j < 12; j++)
            {
                if (!game.pup3[i][j].getdestruct())
                {
                    if (game.pup3[i][j].getX() >= game.paddle.getX() && game.pup3[i][j].getX() <= game.paddle.getX() + game.paddle.getlength() &&
                        game.pup3[i][j].getY() >= game.paddle.getY() && game.pup3[i][j].getY() <= game.paddle.getY() + game.paddle.getheight())
                    {
                        if (game.pup3[i][j].getcolor() == 4)
                        {
                            game.pup3[i][j].setdestruct();
                            game.paddle.changelength(5);
                            game.paddle2.changelength(5);
                        }

                        if (game.pup3[i][j].getcolor() == 1)
                        {
                            game.pup3[i][j].setdestruct();
                            game.paddle.changelength(-5);
                            game.paddle2.changelength(-5);
                        }

                        if (game.pup3[i][j].getcolor() == 3)

                        {
                            game.pup3[i][j].setdestruct();
                            coll = 1;
                            if (coll)
                            {
                                cout << coll;
                                int x = game.gettime();
                                game.settime(++x);
                                cout << x << " ";
                            }
                            game.setTime(10.0);

                            if (game.gettime() == 7)
                            {
                                cout << "t";
                                game.setTime(50.0);
                                if (game.getTime() == 50.0)
                                 
                                coll = 0;
                                game.settime(0);
                            }
                        }

                        if (game.pup3[i][j].getcolor() == 2)
                        {
                            game.pup3[i][j].setdestruct();
                            coll = 1;
                            if (coll)
                            {
                                int x = game.gettime();
                                game.settime(++x);
                                cout << x << " ";
                            }

                            game.setTime(70.0);

                            if (game.gettime() == 7)
                            {
                                cout << "t";
                                game.setTime(50.0);
                                if (game.getTime() == 50.0)
                                  
                                coll = 0;
                                game.settime(0);
                            }
                        }
                    }
                }
            }
        }
    }




    glutPostRedisplay();
    glutTimerFunc(game.getTime(), Timer, 0);
}

/*This function is called (automatically) whenever your mouse moves witin inside the game window
 *
 * You will have to add the necessary code here for finding the direction of shooting
 *
 * This function has two arguments: x & y that tells the coordinate of current position of move mouse
 *
 * */
void MousePressedAndMoved(int x, int y)
{
    cout << x << " " << y << endl;
    glutPostRedisplay();
}
/*void MouseMoved(int x, int y) {
    // Ensure that the paddle's position stays within the range of 0 to 920 (1020 - paddle width)
    if (x >= 0 && x <= 920) {
        paddle.changeX(x); // Update the paddle's x-coordinate
    } else if (x < 0) {
        paddle.changeX(0); // Move the paddle to the leftmost position
    } else {
        paddle.changeX(920); // Move the paddle to the rightmost position
    }
    //cout<<paddle.getX()<<" " <<endl;
    // Redraw the scene
    glutPostRedisplay();
}*/

/*This function is called (automatically) whenever your mouse button is clicked witin inside the game window
 *
 * You will have to add the necessary code here for shooting, etc.
 *
 * This function has four arguments: button (Left, Middle or Right), state (button is pressed or released),
 * x & y that tells the coordinate of current position of move mouse
 *
 * */
void MouseClicked(int button, int state, int x, int y)
{

    if (button == GLUT_LEFT_BUTTON) // dealing only with left button
    {
        cout << GLUT_DOWN << " " << GLUT_UP << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON) // dealing with right button
    {
        cout << "Right Button Pressed" << endl;
    }
    glutPostRedisplay();
}
/*
 * our gateway main function
 * */
int main(int argc, char *argv[])
{

    int width = 1020, height = 840; // i have set my window size to be 800 x 600

    InitRandomizer();                             // seed the random number generator...
    glutInit(&argc, argv);                        // initialize the graphics library...
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
    glutInitWindowPosition(50, 50);               // set the initial position of our window
    glutInitWindowSize(width, height);            // set the size of our window
    glutCreateWindow("KRAZY OOP Project");        // set the title of our game window
    SetCanvasSize(width, height);                 // set the number of pixels...

    // Register your functions to the library,
    // you are telling the library names of function to call for different tasks.
    // glutDisplayFunc(display); // tell library which function to call for drawing Canvas.

    glutDisplayFunc(GameDisplay);      // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys);   // tell library which function to call for printable ASCII characters
    // This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
    glutTimerFunc(50.0, Timer, 0);

    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);    // Mouse
    glutMotionFunc(MousePressedAndMoved); // Mouse

    // now handle the control to library and it will call our registered functions when
    // it deems necessary...
    glutMainLoop();

    return 1;
}
#endif /* AsteroidS_CPP_ */
