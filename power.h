#pragma once
#include "util.h"
#include <iostream>
#include <string>
#include <cmath> 
#include <ctime>

using namespace std;
class Power{
protected:
int x, y,  collision, color, t,dx,dy;
bool drop;
bool destruct;
public:
int Dy=-1;
int c;
Power(int x=0,int y=0)
{
this->x=x;
this->y=y;
drop = false;
destruct=0;
}
void setX(int a)
{
this->x=a;
}
void setY(int a)
{
this->y=a;
}

bool getdestruct(){return destruct;}

void setdestruct(){destruct=1;}

void changeY()
{
	this->y += 5 * Dy;
	}

int getX(){return x;}

void setdrop(bool a){drop=a;}

bool getdrop(){return this -> drop;}

int getY(){return y;}

void draw(int color=1)
{
c=color;
if(!destruct){
if (color == 1)
                drawSq();
            else if (color == 2)
                drawCir();
            else if (color == 3)
                drawRect();
            else if (color == 4)
                drawTri();
         else if(color==5)
         	drawYSq();       
}	 
}
int getcolor(){return c;}


void drawRect(){

DrawRectangle(x,y,10,20,colors[RED]);

}

void drawSq(){
DrawSquare(x,y,15,colors[HOT_PINK]);

}
void drawYSq(){
DrawSquare(x,y,15,colors[KHAKI]);

}

void drawTri(){
DrawTriangle(x,y,x+15,y,x+7.5,y+10,colors[GREEN]);
}

void drawCir(){

DrawCircle(x+25,y+10,6,colors[NAVY]);
//x+=25;
//y+=10;
}

};
