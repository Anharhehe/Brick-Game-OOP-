#pragma once
#include "util.h"
#include <iostream>
#include <string>
#include <cmath> 
#include <ctime>
using namespace std;


class Lives{
public:
static int l;
public:

Lives()
{
 
}

static int getlives()
{
return l;
}
static void lives() 
{
        DrawString(900, 39, "Lives: "+to_string(l), colors[WHITE]);
 }
};
int Lives:: l=3;
