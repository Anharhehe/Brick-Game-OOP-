#pragma once
#include "util.h"
#include <iostream>
#include<string>
#include<cmath> 
using namespace std;

class Ball{
	int x;
	int y;
	int dx,dy;
	int rad;
	int color;
public:
	Ball(int x=500, int y=130, int rad=10){
		this->x = x;
		this->y = y;
		this->rad = rad;
		dx=1; dy=1;
		color=0;	
		
	}
	
	void  setballX(int x)
	{
	     this->x = x;
	}
	
	void   setballY(int y)
	{
	     this->y = y;
	}
        
        void setballcolor(int x)
        {
         color=x;
        
        }
        
        int getballcolor()
        {
        return color;
        }   
	
	void drawBall(){
		
		DrawCircle(x,y,rad,colors[WHITE]);
		if(color==1)
		{
		DrawCircle(x,y,rad,colors[HOT_PINK]);
		}
		
		if(color==2)
		{
		DrawCircle(x,y,rad,colors[NAVY]);
		}
		
		if(color==3)
		{
		DrawCircle(x,y,rad,colors[RED]);
		}	
	
		if(color==4)
		{
		DrawCircle(x,y,rad,colors[GREEN]);
		}
	}
	
	
	
	/*void drawball(int x, int y)
	{
		DrawCircle(x,y,rad,colors[WHITE]);
	}*/
	
	void changeX(int x){
		this->x += x*dx;
	}
	
	void changeY(int y){
		this->y += y*dy;
	}
	void reverseXDirection() {
        dx *= -1;
    }

    void reverseYDirection() {
        dy *= -1;
    }
	int getballX(){return x;}
	
	int getbally(){return y;}
	int getdx(){return dx;}
	int getdy(){return dy;}
};






//-------------------LEVEL CLASS-----------------//
class abc
{
public:
       bool menu; 
       bool level1;
       bool level2;
       bool level3;
       bool endpage;
       bool leaderboard;
	abc()
	{
		  menu = true; 
       		  level1 = false;
       		  level2 = false;
       		  level3 = false;
       		  endpage = false;
       		  leaderboard = false;
	}
	
	



};
