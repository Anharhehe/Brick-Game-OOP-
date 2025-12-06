#pragma once
#include "util.h"
#include <iostream>
#include <string>
#include <cmath> 
#include <ctime>
using namespace std;
class Score{
public:
static int sc;
public:

Score()
{
 
}

static int getscore()
{
return sc;
}
static void score() 
{
        DrawString(0, 39, "SCORE: "+to_string(sc), colors[WHITE]);
 }
};
int Score:: sc=0;
