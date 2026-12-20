#include "api.hpp"
#include "SDL_image.h"
#include "SDL_pixels.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_ttf.h"
#include "app.hpp"
#include <iostream>
#include <memory>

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
        std::cerr << IMG_GetError() << "\n";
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
        std::cerr << SDL_GetError() << "\n";
        return;
    }
    auto colour = SDL_MapRGB(surf->format, re,g,b);
    SDL_FillRect(surf, NULL,colour);

    auto t = SDL_CreateTextureFromSurface(cGetRenderer(), surf);
    SDL_FreeSurface(surf);

    if (!t){
        std::cerr << SDL_GetError() << "\n";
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
void cImage::autoset(){
    if (get().get()){
        SDL_QueryTexture(get().get(), NULL,NULL,&r.w,&r.h);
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
    auto f = TTF_OpenFont(name, ptsize);

    if (!f){
        std::cerr << TTF_GetError() << "\n";
        return;
    }

    ptr.reset(f,TTF_CloseFont);
}
std::shared_ptr<TTF_Font> cFont::get(){
    return ptr;
}