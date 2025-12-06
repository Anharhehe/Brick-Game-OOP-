#pragma once
#include "util.h"
#include <iostream>
#include<string>
#include<cmath> 

class Paddle{
int x,y,dx,length,height,color;
public:
Paddle(int x=460,int y=70)
{
this->x=x;
this->y=y;
dx=1;
length=100;
height=20;
color=0;
}

void drawpaddle()
{
DrawRectangle(x,y,length,height,colors[KHAKI]);

if(color==1)
DrawRectangle(x,y,length,height,colors[HOT_PINK]);

if(color==2)
DrawRectangle(x,y,length,height,colors[NAVY]);

if(color==3)
DrawRectangle(x,y,length,height,colors[RED]);

if(color==4)
DrawRectangle(x,y,length,height,colors[GREEN]);
}

void changeX(int x)
{
		this->x = x;
}
void changeY(int y){
this->y=y;
}
void changelength(int a)
{
this-> length+=a;
}

int getX(){return x;}
int getY(){return y;}
int getlength(){return length;}
int getheight(){return height;}

int getpadcolor()
{return color;}

void setpadcolor(int a)
{
this->color=a;
}

};
