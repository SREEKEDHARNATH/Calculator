#pragma once

#include "SDL_mixer.h"
#include "SDL_pixels.h"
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
        void autoset(bool nocout=false);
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

class cText{
    std::string txt;
    cImage i;
    public:
        SDL_Rect r={0,0,0,0};
        cText();
        cText(cFont& f,const char* t,SDL_Color color={255,255,255,255});
        void set(cFont& f,const char* t,SDL_Color color={255,255,255,255});
        void draw();
        std::string get();
};

class cSound{
    std::shared_ptr<Mix_Chunk> ptr;
    Uint64 start=0;
    const float wait=0.2;
    public:
        int vol=100;
        cSound();
        cSound(const char* name);
        void set(const char* name);
        void play();
        void setVol(int v);
        std::shared_ptr<Mix_Chunk> get();
};