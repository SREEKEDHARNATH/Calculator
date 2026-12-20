#include "api.hpp"
#include "SDL_image.h"
#include "SDL_mixer.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_timer.h"
#include "SDL_ttf.h"
#include "app.hpp"
#include <memory>
#ifdef WARN
#include <iostream>
#endif

cImage::cImage(){

}
cImage::cImage(const char* name,bool autoS){
    set(name,autoS);
}
cImage::cImage(Uint8 re,Uint8 g,Uint8 b,bool autoS){
    set(re,g,b,autoS);
}
cImage::cImage(SDL_Texture* t,bool autoS){
    set(t,autoS);
}
void cImage::set(const char* name,bool autoS){
    auto t = IMG_LoadTexture(cGetRenderer(), name);
    if (!t){
        #ifdef WARN
        std::cerr << IMG_GetError() << "\n";
        #endif
        return;
    }
    ptr.reset(t, SDL_DestroyTexture);

    if (autoS){
        autoset();
    }
}
void cImage::set(Uint8 re,Uint8 g,Uint8 b,bool autoS){
    auto surf = SDL_CreateRGBSurface(0,32,32,32,0,0,0,0);
    if (!surf){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }
    auto colour = SDL_MapRGB(surf->format, re,g,b);
    SDL_FillRect(surf, NULL,colour);

    auto t = SDL_CreateTextureFromSurface(cGetRenderer(), surf);
    SDL_FreeSurface(surf);

    if (!t){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }

    ptr.reset(t,SDL_DestroyTexture);

    if (autoS){
        autoset();
    }
}
void cImage::set(SDL_Texture* t,bool autoS){
    if (t){
        ptr.reset(t,SDL_DestroyTexture);

        if (autoS){
            autoset();
        }
    }
}
void cImage::autoset(bool nocout){
    if (get().get()){
        SDL_QueryTexture(get().get(), NULL,NULL,&r.w,&r.h);
        if (!nocout){
            #ifdef WARN
            if (r.w > cGetW() || r.h > cGetH()){
                std::cerr << "Image overlaps screen boundaries\n";
            }
            #endif
        }
    }
}
void cImage::draw(){
    if (get().get()){
        if (r.w == 0 || r.h == 0){
            SDL_RenderCopy(cGetRenderer(), get().get(), NULL,NULL);
        }
        else {
            SDL_RenderCopy(cGetRenderer(), get().get(), NULL,&r);
        }
    }
}
std::shared_ptr<SDL_Texture> cImage::get(){
    return ptr;
}

cFont::cFont(){

}
cFont::cFont(const char* name,int ptsize){
    set(name,ptsize);
}
void cFont::set(const char* name,int ptsize){
    if (ptsize < 1){
        #ifdef WARN
        std::cerr << "Font size cannot be 0 or negative\n";
        #endif
        return;
    }
    auto f = TTF_OpenFont(name, ptsize);

    if (!f){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }

    ptr.reset(f,TTF_CloseFont);
}
std::shared_ptr<TTF_Font> cFont::get(){
    return ptr;
}

cText::cText(){

}
cText::cText(cFont& f,const char* t,SDL_Color color){
    set(f,t,color);
}
void cText::set(cFont& f,const char* t,SDL_Color color){
    if (!f.get().get()){
        #ifdef WARN
        std::cerr << "Invalid font\n";
        #endif
        return;
    }
    auto st = std::string(t);
    if (st.empty()){
        #ifdef WARN
        std::cerr << "Text Can't be empty\n";
        #endif
        return;
    }
    #ifdef TWARN
    for (auto s : {'\a','\b','\f','\n','\r','\t','\v'}){
        if (st.find(s) != st.npos){
            std::cerr << "Text contains \\ sequences so it will not render correctly\n";
            break;
        }
    }
    #endif
    auto surf = TTF_RenderUTF8_Blended(f.get().get(), t, color);
    if (!surf){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }
    auto tex = SDL_CreateTextureFromSurface(cGetRenderer(), surf);
    SDL_FreeSurface(surf);
    if (!tex){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }
    i.set(tex,false);
    i.autoset(true);
    r=i.r;
    txt=t;
    if (r.w > cGetW() || r.h > cGetH()){
        #ifdef TWARN
        std::cerr << "Text overlaps screen boundaries\n";
        #endif
    }
}
void cText::draw(){
    i.r=r;
    i.draw();
}
std::string cText::get(){
    return txt;
}

cSound::cSound(){

}
cSound::cSound(const char* name){
    set(name);
}
void cSound::set(const char* name){
    auto m = Mix_LoadWAV(name);
    if (!m){
        #ifdef WARN
        std::cerr << SDL_GetError() << "\n";
        #endif
        return;
    }
    auto mu = Mix_LoadMUS(name);
    if (mu){
        if (Mix_MusicDuration(mu) > 30){
            #ifdef WARN
            std::cerr << "Too much length for sound this is not recommended\n";
            #endif
        }
        Mix_FreeMusic(mu);
    }
    ptr.reset(m,Mix_FreeChunk);
}
void cSound::play(){
    if (get().get()){
        if (((float)(SDL_GetTicks64()-start) > wait*1000)){
            Mix_PlayChannel(-1, get().get(), false);
            start=SDL_GetTicks64();
        }
    }
}
void cSound::setVol(int v){
    if (get().get()){
        if (v >= 0 && v <= 100){
            if (v != vol){
                vol=v;
                Mix_VolumeChunk(get().get(), vol);
            }
        }
    }
}
std::shared_ptr<Mix_Chunk> cSound::get(){
    return ptr;
}