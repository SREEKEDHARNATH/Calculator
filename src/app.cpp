#include "app.hpp"
#include "SDL.h"
#include "SDL_clipboard.h"
#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_keycode.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_timer.h"
#include "SDL_video.h"
#include "api.hpp"
#include "listeners.hpp"
#include <algorithm>
#include <chrono>
#include <ctime>
#include <exception>
#include <fstream>
#include <iostream>
#include "SDL_image.h"
#include "SDL_ttf.h"
#include "SDL_mixer.h"
#include <format>
#include <string>

SDL_Window* window=NULL;
SDL_Renderer* renderer=NULL;

struct button{
    SDL_KeyCode k;
    cImage i;
};
class calculator{
    cText t,vol;
    cImage calc;
    button nums[10];
    button operations[4];
    button equals;

    button b_nums[10];
    button b_operations[4];
    button b_equals;

    std::string firstnum,secondnum,modst;
    SDL_KeyCode mod=(SDL_KeyCode)0;

    std::vector<cText> history;
    void onPress(cFont& f,button& b){
        s.play();
        if (b.k >= SDLK_0 && b.k <= SDLK_9){
            if (mod == (SDL_KeyCode)0){
                firstnum+=std::string(SDL_GetScancodeName(SDL_GetScancodeFromKey(b.k)));
            }
            else {
                secondnum+=std::string(SDL_GetScancodeName(SDL_GetScancodeFromKey(b.k)));
            }
        }
        else if (b.k != SDLK_RETURN){
            mod=b.k;
            if (mod == SDLK_EQUALS){
                modst="+";
            }
            else if (mod == SDLK_MINUS){
                modst="-";
            }
            else if (mod == SDLK_ASTERISK){
                modst="*";
            }
            else if (mod == SDLK_SLASH){
                modst="/";
            }
        }
        if (b.k != SDLK_RETURN){
            t.set(f, std::string(firstnum+modst+secondnum).c_str());
        }
        else {
            if (!firstnum.empty()){
                if (!(mod != (SDL_KeyCode)0 && secondnum.empty())){
                    std::string st = "";
                    auto first = std::stod(firstnum);
                    if (!secondnum.empty()){
                        auto second = std::stoll(secondnum);
                        if (modst == "+"){
                            st = std::format("{:.0f}",first+second);
                        }
                        else if (modst == "-"){
                            st = std::format("{:.0f}",first-second);
                        }
                        else if (modst == "*"){
                            st = std::format("{:.0f}",first*second);
                        }
                        else if (modst == "/"){
                            if (second){
                                st = std::format("{:.4f}",first/second);
                            }
                            else {
                                st = "Can't divide by 0";
                            }
                        }
                    }
                    else {
                        st = std::format("{:.0f}",first);
                    }
                    auto tt = t.get();
                    if (tt.find("=") == tt.npos){
                        auto ans = std::string(firstnum+modst+secondnum+" = "+st);
                        history.emplace_back(f,ans.c_str());
                        t.set(f,ans.c_str());
                        std::cout << "Answer:- " << ans << "\n";
                        if (history.size()==15){
                            history.pop_back();
                        }
                    }
                    
                }
            }
        }
    }
    void clear(cFont& f){
        t.set(f," ");
        firstnum="";
        secondnum="";
        modst="";
        mod=(SDL_KeyCode)0;
    }
    public:
        cSound s;
        calculator(){
            t.r.x=20;
            t.r.y=200;
            s.set("assets/sounds/click.mp3");
            calc.set("assets/images/calc.png",false);
            int gap=32;
            int w=gap;
            int h=256+gap;
            for (int i=1;i<10;i++){
                nums[i].i.set(std::format("assets/images/{}.png",i).c_str());
                b_nums[i].i.set(std::format("assets/images/b_{}.png",i).c_str());
                nums[i].i.r.x=w;
                nums[i].i.r.y=h;
                w+=nums[i].i.r.w+gap;
                if ((w+(2*(nums[i].i.r.w+gap))) > cGetW()){
                    w=gap;
                    h+=nums[i].i.r.h+gap;
                }
                nums[i].k=(SDL_KeyCode)(i+48);
            }
            w=96;
            nums[0].i.set(std::format("assets/images/{}.png",0).c_str());
            b_nums[0].i.set(std::format("assets/images/b_{}.png",0).c_str());
            nums[0].i.r.x=w;
            nums[0].i.r.y=h;
            nums[0].k=SDLK_0;
            w=300;
            h=256+gap+64+gap;
            operations[0].i.set("assets/images/+.png");
            b_operations[0].i.set("assets/images/b_+.png");
            operations[0].i.r.x=w;
            operations[0].i.r.y=h-64-gap;

            equals.i.set("assets/images/=.png");
            b_equals.i.set("assets/images/b_=.png");
            equals.i.r.x=w+64+gap;
            equals.i.r.y=h+gap;

            operations[1].i.set("assets/images/-.png");
            operations[2].i.set("assets/images/x.png");
            operations[3].i.set("assets/images/div.png");

            b_operations[1].i.set("assets/images/b_-.png");
            b_operations[2].i.set("assets/images/b_x.png");
            b_operations[3].i.set("assets/images/b_div.png");
            
            for (int i=1;i<4;i++){
                operations[i].i.r.x=w;
                operations[i].i.r.y=h;
                w+=operations[i].i.r.w+gap;
                w=300;
                h+=operations[i].i.r.h+gap;
            }

            operations[0].k=SDLK_EQUALS;
            operations[1].k=SDLK_MINUS;
            operations[2].k=SDLK_ASTERISK;
            operations[3].k=SDLK_SLASH;
            equals.k=SDLK_RETURN;

            for (int i=0;i<10;i++){
                b_nums[i].i.r=nums[i].i.r;
            }
            for (int i=0;i<4;i++){
                b_operations[i].i.r=operations[i].i.r;
            }
            b_equals.i.r=equals.i.r;
        }
        void update(cFont& f){
            bool ctrl = cKIsDo(SDLK_LCTRL) || cKIsDo(SDLK_RCTRL);
            bool shift = cKIsDo(SDLK_LSHIFT) || cKIsDo(SDLK_RSHIFT);
            static int oldvol=s.vol;
            if (cKIsPr(SDLK_m)){
                static bool mute = false;
                mute = !mute;
                if (mute){
                    oldvol=s.vol;
                    s.setVol(0);
                    vol.set(f, std::format("Volume:- {}", 0).c_str());
                }
                else {
                    s.setVol(oldvol);
                    vol.set(f, std::format("Volume:- {}", oldvol).c_str());
                }
            }
            if (cKIsPr(SDLK_UP)){
                oldvol+=(ctrl ? 10 : (shift ? 5 : 1));
                if (oldvol > 100){
                    oldvol=100;
                }
                s.setVol(oldvol);
                vol.set(f, std::format("Volume:- {}", oldvol).c_str());
            }
            if (cKIsPr(SDLK_DOWN)){
                oldvol-=(ctrl ? 10 : (shift ? 5 : 1));
                if (oldvol < 0){
                    oldvol=0;
                }
                s.setVol(oldvol);
                vol.set(f, std::format("Volume:- {}", oldvol).c_str());
            }
            if (ctrl && cKIsPr(SDLK_s)){
                std::ofstream o("history.txt",std::ios::ios_base::trunc);
                if (o.is_open()){
                    for (auto& sss : history){
                        o << sss.get() << "\n";
                    }
                    o.close();
                }
            }
            if ((!ctrl && cKIsPr(SDLK_c)) || (ctrl && cKIsPr(SDLK_BACKSPACE))){
                if (!firstnum.empty()){
                    s.play();
                    clear(f);
                }
            }
            SDL_Rect mouse = cMGetRect();
            for (auto& i : nums){
                if ((SDL_HasIntersection(&i.i.r, &mouse) && cMIsPr(1)) || (!shift && cKIsPr(i.k))){
                    onPress(f,i);
                }
            }
            for (auto& i : operations){
                if (i.k==SDLK_EQUALS){
                    if ((SDL_HasIntersection(&i.i.r, &mouse) && cMIsPr(1)) || (shift && cKIsPr(i.k))){
                        onPress(f,i);
                    }
                }
                else if (i.k==SDLK_ASTERISK){
                    if ((SDL_HasIntersection(&i.i.r, &mouse) && cMIsPr(1)) || (shift && cKIsPr(SDLK_8))){
                        onPress(f,i);
                    }
                }
                else {
                    if ((SDL_HasIntersection(&i.i.r, &mouse) && cMIsPr(1)) || (!shift && cKIsPr(i.k))){
                        onPress(f,i);
                    }
                }
            }
            if ((SDL_HasIntersection(&equals.i.r, &mouse) && cMIsPr(1))  || cKIsPr(equals.k)){
                onPress(f,equals);
            }

            if (cKIsPr(SDLK_BACKSPACE)){
                bool changed=false;
                auto tt = t.get();
                if (tt.find("=") != tt.npos){
                    changed=true;
                }
                else if (!secondnum.empty()){
                    secondnum=secondnum.substr(0,secondnum.size()-1);
                    changed=true;
                }
                else if (!modst.empty()){
                    modst="";
                    mod=(SDL_KeyCode)0;
                    changed=true;
                }
                else if (!firstnum.empty()){
                    firstnum=firstnum.substr(0,firstnum.size()-1);
                    changed=true;
                }
                if (changed){
                    s.play();
                    if (firstnum.empty()){
                        t.set(f," ");
                    }
                    else {
                        t.set(f, std::string(firstnum+modst+secondnum).c_str());
                    }
                }
            }
            if (ctrl && cKIsPr(SDLK_c)){
                SDL_SetClipboardText(t.get().c_str());
            }
            else if (ctrl && cKIsPr(SDLK_v)){
                std::string sss = std::string(t.get()+SDL_GetClipboardText());
                if (!sss.empty()){
                    t.set(f,sss.c_str());
                }
            }
            else if (ctrl && cKIsPr(SDLK_x)){
                SDL_SetClipboardText(t.get().c_str());
                clear(f);
            }
        }
        void draw(){
            if (cKIsPr(SDLK_DELETE)){
                history.pop_back();
            }
            if (cKIsDo(SDLK_h)){
                int h=0;
                for (auto& ttt : history){
                    ttt.r.y=h+10;
                    ttt.draw();
                    h+=ttt.r.h;
                }
            }
            else {
                calc.draw();
                vol.draw();
                t.draw();
                SDL_Rect mouse = cMGetRect();
                for (int i=0;i<10;i++){
                    b_nums[i].i.r=nums[i].i.r;
                    if (SDL_HasIntersection(&mouse, &nums[i].i.r) || cKIsPr(nums[i].k)){
                        b_nums[i].i.draw();
                    }
                    else {
                        nums[i].i.draw();
                    }
                }
                for (int i=0;i<4;i++){
                    b_operations[i].i.r=operations[i].i.r;
                    if (SDL_HasIntersection(&mouse, &operations[i].i.r) || cKIsPr(operations[i].k)){
                        b_operations[i].i.draw();
                    }
                    else {
                        operations[i].i.draw();
                    }
                }
                b_equals.i.r=equals.i.r;
                if (SDL_HasIntersection(&mouse, &equals.i.r) || cKIsPr(equals.k)){
                    b_equals.i.draw();
                }
                else {
                    equals.i.draw();
                }
            }
        }
};
bool cInit();
void cRun(){
    if (!cInit()){
        #ifdef WARN
        std::cerr << "Error:- " << SDL_GetError() << "\n";
        #endif
        return;
    }

    cFont f("assets/fonts/font.ttf");
    cFont fo("assets/fonts/font.ttf",20);
    cImage shutdown("assets/images/shutdown.png");
    shutdown.r.x=cGetW()-shutdown.r.w-16;
    shutdown.r.y=70;
    calculator calc;
    SDL_Event e;
    bool running=true;

    cText time;
    auto tt = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    time.set(fo,std::ctime(&tt));
    time.r.y=60;
    time.r.x=10;

    Uint64 start=SDL_GetTicks64();
    std::ifstream i("conf.txt");
    if (i.is_open()){
        std::string line;
        while (i >> line) {
            auto pos = line.find("vol=");
            if (pos != line.npos){
                calc.s.setVol(std::stoi(line.substr(pos+4,line.size())));
                break;
            }
        }
        i.close();
    }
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
        if ((SDL_GetTicks64()-start) > 1000){
            tt = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
            time.set(fo,std::ctime(&tt));
            start=SDL_GetTicks64();
        }
        SDL_Rect mouse = cMGetRect();
        bool ctrl = cKIsDo(SDLK_LCTRL) || cKIsDo(SDLK_RCTRL);
        if (cKIsPr(SDLK_ESCAPE) || cKIsPr(SDLK_p) || (ctrl && (cKIsPr(SDLK_q) || cKIsPr(SDLK_w)))){
            running=false;
        }
        if (SDL_HasIntersection(&mouse, &shutdown.r) && cMIsPr(1)){
            running = false;
        }
        SDL_RenderClear(renderer);
        if (!cKIsDo(SDLK_h)){
            calc.update(f);
        }
        calc.draw();
        if (!cKIsDo(SDLK_h)){
            shutdown.draw();
            time.draw();
        }
        SDL_RenderPresent(renderer);

        cKU();
        cMU();
        SDL_Delay(16);
    }

    std::ofstream o("conf.txt",std::ios::ios_base::trunc);
    if (o.is_open()){
        o << "vol=" << calc.s.vol;
        o.close();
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