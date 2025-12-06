#pragma once
#include "util.h"
#include <iostream>
#include <string>
#include <cmath> 
#include <ctime>
#include "power.h"

using namespace std;

class bric {
private:
    int x, y;
    int value;
    int collisionCount; 
    int color; 
    bool destroy;

public:
    bric(int x = 0, int y = 0, bool d = false, int c = 0){
       
       this->x=x;
       this->y=y;
       this->destroy-d;
       collisionCount=0;
        if (c == 0) {
            color = GetRandInRange(1, 5);
        } else {
            color = c;
        }
    }

    void draw() {
        if (!destroy) {
            if (color == 1)
                DrawRectangle(x, y, 50, 20, colors[HOT_PINK]);
            else if (color == 2)
                DrawRectangle(x, y, 50, 20, colors[NAVY]);
            else if (color == 3)
                DrawRectangle(x, y, 50, 20, colors[RED]);
            else if (color == 4)
                DrawRectangle(x, y, 50, 20, colors[GREEN]);
        }
    }
    
   
    void destroyed() { destroy = true; }
    
    void SetX(int a) { x = a; }
    void SetY(int a) { y = a; }

    int getx() const { return x; }
    int gety() const { return y; }
    int getColor() const { return color; }
    
    void incrementCollisionCount() { collisionCount++; }
    int getCollisionCount() const { return collisionCount; }
    bool getbool() const { return destroy; }
};

