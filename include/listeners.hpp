#pragma once
#include "SDL_events.h"
#include "SDL_keycode.h"
#include "SDL_rect.h"
#include "SDL_scancode.h"

void cKReg(SDL_KeyboardEvent k);
bool cKIsPr(SDL_KeyCode k);
bool cKIsPr(SDL_Scancode sc);
bool cKIsDo(SDL_KeyCode k);
bool cKIsDo(SDL_Scancode sc);
void cKU();

void cMReg(SDL_MouseMotionEvent m);
void cMReg(SDL_MouseWheelEvent w);
void cMReg(SDL_MouseButtonEvent b);
bool cMIsPr(int b);
bool cMIsDo(int b);
int cMGetX();
int cMGetY();
float cMGetScrlX();
float cMGetScrlY();
SDL_Rect cMGetRect();
void cMU();