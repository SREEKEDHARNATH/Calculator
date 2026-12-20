#pragma once
#define WARN
#include "SDL_render.h"
#include "SDL_video.h"

void cRun();
void cQuit();
int cGetW();
int cGetH();
SDL_Window* cGetWindow();
SDL_Renderer* cGetRenderer();