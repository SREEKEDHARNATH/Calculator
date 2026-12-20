#include "app.hpp"
#include "SDL.h"
#include "SDL_events.h"
#include "SDL_render.h"
#include "SDL_video.h"
#include "api.hpp"
#include "listeners.hpp"
#include <iostream>
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

bool cInit();
void cRun(){
    if (!cInit()){
        std::cerr << "Error:- " << SDL_GetError() << "\n";
        return;
    }

    cFont f("assets/fonts/font.ttf");
    cText t(f,"Hello");
    cSound s("assets/sounds/click.mp3");
    SDL_Event e;
    bool running=true;
    SDL_ShowWindow(window);
    s.play();
    while (running){
        while (SDL_PollEvent(&e)){
            switch (e.type){
                case SDL_QUIT:
                    running=false;
                    break;
                case SDL_KEYUP:
                case SDL_KEYDOWN:
                    cKReg(e.key);
                    break;
                case SDL_MOUSEMOTION:
                    cMReg(e.motion);
                    break;
                case SDL_MOUSEWHEEL:
                    cMReg(e.wheel);
                    break;
                case SDL_MOUSEBUTTONUP:
                case SDL_MOUSEBUTTONDOWN:
                    cMReg(e.button);
                    break;
            }
        }

        if (cKIsPr(SDLK_ESCAPE)){
            running=false;
        }
        
        SDL_RenderClear(renderer);
        t.draw();
        SDL_RenderPresent(renderer);

        cKU();
        cMU();
        SDL_Delay(16);
    }
}

bool cInit(){
    int img_flags=IMG_INIT_JPG | IMG_INIT_PNG;
    int sound_flags=MIX_INIT_MP3;

    if (SDL_Init(SDL_INIT_EVERYTHING)){
        return false;
    }
    if ((IMG_Init(img_flags) & img_flags) != img_flags){
        return false;
    }
    if (TTF_Init()){
        return false;
    }
    if ((Mix_Init(sound_flags) & sound_flags) != sound_flags){
        return false;
    }
    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)){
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
    Mix_CloseAudio();
    Mix_Quit();
    TTF_Quit();
    IMG_Quit();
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