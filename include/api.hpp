#pragma once

#include "SDL_render.h"
#include "SDL_ttf.h"
#include <memory>
class cImage{
    std::shared_ptr<SDL_Texture> ptr;
    public:
        SDL_Rect r={0,0,0,0};
        cImage();
        cImage(const char* name,bool autoS=true);
        cImage(Uint8 re,Uint8 g,Uint8 b,bool autoS=true);
        cImage(SDL_Texture* t,bool autoS=true);
        void set(const char* name,bool autoS=true);
        void set(Uint8 re,Uint8 g,Uint8 b,bool autoS=true);
        void set(SDL_Texture* t,bool autoS=true);
        void autoset();
        void draw();

        std::shared_ptr<SDL_Texture> get();
};

class cFont{
    std::shared_ptr<TTF_Font> ptr;
    public:
        cFont();
        cFont(const char* name,int ptsize=32);
        void set(const char* name,int ptsize=32);
        std::shared_ptr<TTF_Font> get();
};