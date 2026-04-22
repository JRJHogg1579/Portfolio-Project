#pragma once
#include "glm/common.hpp"
#include <SDL/SDL.h>
#include <GL\glew.h>
#include <iostream>
#include <string>
using namespace std;


class Display
{
public:
	Display();
	~Display();
	void CreateDisplay(glm::vec2 resolution);
	void swapBuffer();
	void clearDisplay(float r, float g, float b, float a);
	SDL_Window* GetWindow() { return sdlWindow; };

	float getWidth();
	float getHeight();

private:

	void returnError(std::string errorString);
	
	SDL_GLContext glContext; //global variable to hold the context
	SDL_Window* sdlWindow; //holds pointer to out window
};

