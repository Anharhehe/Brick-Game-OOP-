#pragma once
#include "util.h"
#include <iostream>
#include<string>
#include<cmath> // for basic math functions such as cos, sin, sqrt
using namespace std;

class Canvas{
	int width;
	int height;
	
public:
	Canvas(int w=1020, int h=840){
		width = w;
		height = h;
	}
	
	void drawCanvas(){
		DrawRectangle(0,0,width,height,colors[BLACK]);
	}
	
};
