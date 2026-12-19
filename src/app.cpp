#include "app.hpp"
#include "SDL.h"
#include "SDL_render.h"
#include "SDL_video.h"
#include <iostream>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

bool cInit();
void cRun(){
    if (!cInit()){
        std::cerr << "Error:- " << SDL_GetError() << "\n";
        return;
    }

    SDL_Event e;
    bool running=true;
    SDL_ShowWindow(window);

    while (running){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_QUIT:
                    running=false;
                    break;
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);

        SDL_Delay(16);
    }
}

bool cInit(){
    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if (!(window = SDL_CreateWindow("Calculator", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, cGetW(), cGetH(), SDL_WINDOW_HIDDEN))){
        return false;
    }
    if (!(renderer = SDL_CreateRenderer(window, -1, 0))){
        return false;
    }
    return true;
}
void cQuit(){
    if (window){
        SDL_DestroyWindow(window);
    }
    if (renderer){
        SDL_DestroyRenderer(renderer);
    }
    SDL_Quit();
}
int cGetW(){
    return 480;
}
int cGetH(){
    return 640;
}
SDL_Window* cGetWindow(){
    return window;
}
SDL_Renderer* cGetRenderer(){
    return renderer;
}