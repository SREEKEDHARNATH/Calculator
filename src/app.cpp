#include "app.hpp"
#include "SDL.h"
#include "SDL_events.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_video.h"
#include "api.hpp"
#include "listeners.hpp"
#include <iostream>
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include <format>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

class calculator{
    cSound s;
    cImage calc;
    cImage nums[10];
    cImage operations[4];
    cImage equals;
    public:
        calculator(){
            s.set("assets/sounds/click.mp3");
            calc.set("assets/images/calc.png",false);
            int gap=32;
            int w=gap;
            int h=256+gap;
            for (int i=1;i<10;i++){
                nums[i].set(std::format("assets/images/{}.png",i).c_str());
                nums[i].r.x=w;
                nums[i].r.y=h;
                w+=nums[i].r.w+gap;
                if ((w+(2*(nums[i].r.w+gap))) > cGetW()){
                    w=gap;
                    h+=nums[i].r.h+gap;
                }
            }
            w=96;
            nums[0].set(std::format("assets/images/{}.png",0).c_str());
            nums[0].r.x=w;
            nums[0].r.y=h;
            w=300;
            h=256+gap+64+gap;
            operations[0].set("assets/images/+.png");
            operations[0].r.x=w;
            operations[0].r.y=h-64-gap;

            equals.set("assets/images/=.png");
            equals.r.x=w+64+gap;
            equals.r.y=h+gap;

            operations[1].set("assets/images/-.png");
            operations[2].set("assets/images/x.png");
            operations[3].set("assets/images/div.png");
            
            for (int i=1;i<4;i++){
                operations[i].r.x=w;
                operations[i].r.y=h;
                w+=operations[i].r.w+gap;
                w=300;
                h+=operations[i].r.h+gap;
            }
        }
        void update(){
            SDL_Rect mouse = {cMGetX(),cMGetY(),1,1};
            for (auto& i : nums){
                if (SDL_HasIntersection(&i.r, &mouse) && cMIsPr(1)){
                    s.play();   
                }
            }
            for (auto& i : operations){
                if (SDL_HasIntersection(&i.r, &mouse) && cMIsPr(1)){
                    s.play();   
                }
            }
            if (SDL_HasIntersection(&equals.r, &mouse) && cMIsPr(1)){
                s.play();   
            }
        }
        void draw(){
            calc.draw();
            for (auto& i : nums){
                i.draw();
            }
            for (auto& i : operations){
                i.draw();
            }
            equals.draw();
        }
};
bool cInit();
void cRun(){
    if (!cInit()){
        std::cerr << "Error:- " << SDL_GetError() << "\n";
        return;
    }

    cFont f("assets/fonts/font.ttf");
    calculator calc;
    SDL_Event e;
    bool running=true;
    SDL_ShowWindow(window);
    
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
        calc.update();
        SDL_RenderClear(renderer);
        calc.draw();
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