#include "listeners.hpp"
#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include "SDL_mouse.h"
#include "SDL_scancode.h"

bool keys[SDL_NUM_SCANCODES]={false};
bool prvkeys[SDL_NUM_SCANCODES]={false};

void cKReg(SDL_KeyboardEvent k){
    if (k.keysym.scancode > 0 && k.keysym.scancode < SDL_NUM_SCANCODES){
        keys[k.keysym.scancode]=(k.state==SDL_PRESSED);
    }
}
bool cKIsPr(SDL_KeyCode k){
    return cKIsPr(SDL_GetScancodeFromKey(k));
}
bool cKIsPr(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc] && !prvkeys[sc];
    }
    return false;
}
bool cKIsDo(SDL_KeyCode k){
    return cKIsDo(SDL_GetScancodeFromKey(k));
}
bool cKIsDo(SDL_Scancode sc){
    if (sc > 0 && sc < SDL_NUM_SCANCODES){
        return keys[sc];
    }
    return false;
}
void cKU(){
    for (int i=0;i<SDL_NUM_SCANCODES;i++){
        prvkeys[i]=keys[i];
    }
}

bool buttons[3]={false};
bool prvbuttons[3]={false};
int x=0,y=0;
float scrlx=0,scrly=0;

void cMReg(SDL_MouseMotionEvent m){
    x=m.x;
    y=m.y;
}
void cMReg(SDL_MouseWheelEvent w){
    scrlx=w.preciseX;
    scrly=w.preciseY;

    if (w.direction == SDL_MOUSEWHEEL_FLIPPED){
        scrlx *= -1;
        scrly *= -1;
    }
}
void cMReg(SDL_MouseButtonEvent b){
    if (b.button > 0 && b.button < 4){
        buttons[b.button-1]=(b.state==SDL_PRESSED);
    }
}
bool cMIsPr(int b){
    if (b > 0 && b < 4){
        return buttons[b-1] && !prvbuttons[b-1];
    }
    return false;
}
bool cMIsDo(int b){
    if (b > 0 && b < 4){
        return buttons[b-1];
    }
    return false;
}
int cMGetX(){
    return x;
}
int cMGetY(){
    return y;
}
float cMGetScrlX(){
    return scrlx;
}
float cMGetScrlY(){
    return scrly;
}
SDL_Rect cMGetRect(){
    return {cMGetX(),cMGetY(),1,1};
}
void cMU(){
    for (int i=0;i<3;i++){
        prvbuttons[i]=buttons[i];
    }
    scrlx=0;
    scrly=0;
}