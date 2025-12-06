
#pragma once
#include "lives.h"
#include "util.h"
#include "ball.h"
#include "canvass.h"
#include "score.h"
#include "BRICK.h"
#include "paddle.h"
#include <iostream>
#include <string>
#include <ctime>
#include "power.h"
#include <cmath> // for basic math functions such as cos, sin, sqrt
using namespace std;
class Game
{
public:
  float time;
  int t2;

  Game()
  {

    this->ball = Ball();
    this->canvas = Canvas();
    this->paddle = Paddle();
    this->paddle2=Paddle(460,810);
//----------------------------------------------------------------------Level 1------------------------------------------------------------------------------//

    for (int i = 0; i < 10; i++)
    {
      for (int j = 0; j < 5; j++)
      {
        this->brick[i][j] = bric();
        this->pup[i][j] = Power();
      }
    }

    for (int i = 0; i < 10; i++)
    {
      for (int j = 0; j < 5; j++)
      {

        brick[i][j].SetX(60 * i + 300);
        brick[i][j].SetY(50 * j + 500);
      }
    }

    for (int i = 0; i < 10; i++)
    {
      for (int j = 0; j < 5; j++)
      {
        pup[i][j].setX(60 * i + 300);
        pup[i][j].setY(50 * j + 500);
        pup[i][j].setdrop(false);
      }
    }
    
    //----------------------------------------------------------------------------LEVEL 2------------------------------------------------------------------------//

    for (int k = 0; k < 5; k++)
    {
      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 4; j++)
        {
          this->brick2[k][i][j] = bric();
          this->pup2[k][i][j] = Power();
        }
      }
    }

    for (int k = 0; k < 5; k++)
    {
      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 4; j++)
        {

          if (k <= 2)
          {
            brick2[k][i][j].SetX(60 * i + (300 * k) + 10);
            brick2[k][i][j].SetY((30 * j + 715) - (120 * k));
          }
          else
          {
            brick2[k][i][j].SetX(60 * i + (300 * (4 - k)) + 10);
            brick2[k][i][j].SetY((30 * j + 715) - (120 * (k)));
          }
        }
      }
    }

    for (int k = 0; k < 5; k++)
    {
      for (int i = 0; i < 5; i++)
      {
        for (int j = 0; j < 4; j++)
        {

          if (k <= 2)
          {
            pup2[k][i][j].setX(60 * i + (300 * k) + 10);
            pup2[k][i][j].setY((30 * j + 715) - (120 * k));
          }
          else
          {
            pup2[k][i][j].setX(60 * i + (300 * (4 - k)) + 10);
            pup2[k][i][j].setY((30 * j + 715) - (120 * (k)));
          }
          pup2[k][i][j].setdrop(false);
        }
      }
    }
    
    //------------------------------------------------------------------LEVEL 3----------------------------------------------------------------------------//
    
    for (int i = 0; i < 12; i++)
    {
      for (int j = 0; j < 11; j++)
      {
        this->brick3[i][j] = bric();
        this->pup3[i][j] = Power();
      }
    }

    for (int i = 0; i < 12; i++)
    {
      for (int j = 0; j < 11; j++)
      {

        brick3[i][j].SetX(60 * j + 200);
        brick3[i][j].SetY(50 * i + 180);
      }
    }

    for (int i = 0; i < 12; i++)
    {
      for (int j = 0; j < 11; j++)
      {
        pup3[i][j].setX(60 * j + 200);
        pup3[i][j].setY(50 * i + 180);
        pup3[i][j].setdrop(false);
      }
    }
    recursion();
    time = 50.0;
    t2 = 0;
    this->score = Score();
  }
  
  void helper(int i, int j, int k) // helper of recursive function
  {
    if (j > k)
      return;
    brick3[i][j].destroyed();
    pup3[i][j].setdestruct();
    helper(i, j + 1, k);
  }
  void recursion(int i = 1, int k = 0) // recursive function
  {
    if (i >= 12)
      return;
    if (i < 12 / 2)
    {
      helper(i, 12 / 2 - i, 12 / 2 + k - 1);
      recursion(i + 1, k + 1);
    }
    else
    {
      helper(i, 12 / 2 - k, 12 / 2 + k - 2);
      recursion(i + 1, k - 1);
    }
  }
  
  //----------------------------------------------------ALL objects that will be used using composition------------------------------------------------------//
  
  Ball ball;
  Canvas canvas;
  Paddle paddle;
  Paddle paddle2;
  bric brick[22][22];
  Score score;
  Power pup[22][22];
  abc c;
  bric brick2[5][21][15];
  bric brick3[12][11];
  Power pup3[12][11];
  Power pup2[5][21][15];

  float getTime() { return time; }
  void setTime(float a)
  {
    this->time = a;
  }

  int gettime() { return t2; }
  void settime(int x)
  {
    this->t2 = x;
  }
};
