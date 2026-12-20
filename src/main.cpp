#include <SDL.h>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {
constexpr int SCREEN_W = 1280;
constexpr int SCREEN_H = 720;
constexpr int TASKBAR_H = 54;

struct Color { Uint8 r, g, b, a; };

void color(SDL_Renderer* r, Color c) {
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}
void fill(SDL_Renderer* r, int x, int y, int w, int h, Color c) {
    color(r, c);
    SDL_Rect rect{x, y, w, h};
    SDL_RenderFillRect(r, &rect);
}
void outline(SDL_Renderer* r, int x, int y, int w, int h, Color c) {
    color(r, c);
    SDL_Rect rect{x, y, w, h};
    SDL_RenderDrawRect(r, &rect);
}

// Compact 5x7 font for the desktop's initial labels.
const uint8_t* glyph(char ch) {
    static const uint8_t blank[7] = {};
    static const uint8_t letters[36][7] = {
        {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
        {14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
        {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
        {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
        {31,4,4,4,4,4,31},{7,2,2,2,18,18,12},
        {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
        {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},
        {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
        {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
        {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
        {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
        {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
        {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
        {14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
        {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
        {14,17,17,14,17,17,14},{14,17,17,15,1,1,14}
    };
    if (ch >= 'a' && ch <= 'z') ch = char(ch - 'a' + 'A');
    if (ch >= 'A' && ch <= 'Z') return letters[ch - 'A'];
    if (ch >= '0' && ch <= '9') return letters[26 + ch - '0'];
    return blank;
}
void text(SDL_Renderer* r, int x, int y, const char* s, int scale, Color c) {
    color(r, c);
    for (; *s; ++s, x += 6 * scale) {
        const uint8_t* rows = glyph(*s);
        for (int yy = 0; yy < 7; ++yy)
            for (int xx = 0; xx < 5; ++xx)
                if (rows[yy] & (1u << (4 - xx))) {
                    SDL_Rect p{x + xx * scale, y + yy * scale, scale, scale};
                    SDL_RenderFillRect(r, &p);
                }
    }
}
void icon(SDL_Renderer* r, int x, int y, int type) {
    Color blue{90,155,255,255}, cyan{88,211,224,255}, white{232,240,252,255};
    fill(r,x,y,34,34,{38,57,83,255});
    if (type == 0) {
        fill(r,x+7,y+7,20,20,blue); fill(r,x+11,y+11,12,12,{25,39,61,255});
    } else if (type == 1) {
        fill(r,x+6,y+8,22,18,cyan); fill(r,x+9,y+11,16,12,{27,48,68,255});
        fill(r,x+14,y+27,7,2,white);
    } else if (type == 2) {
        fill(r,x+7,y+6,20,22,{244,190,87,255});
        fill(r,x+10,y+10,14,2,{255,238,190,255});
        fill(r,x+10,y+16,14,2,{255,238,190,255});
    } else {
        fill(r,x+8,y+8,18,18,blue);
        outline(r,x+8,y+8,18,18,white);
    }
}
void wallpaper(SDL_Renderer* r) {
    fill(r,0,0,SCREEN_W,SCREEN_H,{13,25,45,255});
    for (int i=0;i<SCREEN_H;i+=4) {
        Uint8 b = Uint8(38 + (i * 35 / SCREEN_H));
        fill(r,0,i,SCREEN_W,4,{Uint8(12+i/55),Uint8(27+i/48),b,255});
    }
    // Abstract, non-animated FoxOS wallpaper shapes.
    color(r,{38,103,169,70});
    for (int i=0;i<220;i+=2) {
        SDL_Rect p{770+i,90+i/3,3,3};
        SDL_RenderFillRect(r,&p);
    }
    fill(r,830,120,260,260,{20,65,111,80});
    outline(r,830,120,260,260,{67,144,211,100});
}
void taskbar(SDL_Renderer* r, bool menuOpen) {
    fill(r,0,SCREEN_H-TASKBAR_H,SCREEN_W,TASKBAR_H,{12,18,29,238});
    fill(r,0,SCREEN_H-TASKBAR_H,SCREEN_W,1,{82,112,147,180});
    // Centered launcher cluster.
    fill(r,SCREEN_W/2-100,SCREEN_H-45,34,34,menuOpen?Color{62,111,183,255}:Color{34,52,76,255});
    icon(r,SCREEN_W/2-93,SCREEN_H-38,0);
    fill(r,SCREEN_W/2-54,SCREEN_H-45,34,34,{34,52,76,255}); icon(r,SCREEN_W/2-47,SCREEN_H-38,1);
    fill(r,SCREEN_W/2-8,SCREEN_H-45,34,34,{34,52,76,255}); icon(r,SCREEN_W/2-1,SCREEN_H-38,2);
    fill(r,SCREEN_W/2+38,SCREEN_H-45,34,34,{34,52,76,255}); icon(r,SCREEN_W/2+45,SCREEN_H-38,3);
    text(r,SCREEN_W-110,SCREEN_H-34,"FOXOS",1,{215,228,245,255});
}
void desktop(SDL_Renderer* r) {
    icon(r,28,34,1); text(r,22,75,"FILES",1,{240,245,252,255});
    icon(r,28,116,2); text(r,14,157,"SETTINGS",1,{240,245,252,255});
    icon(r,28,198,3); text(r,22,239,"ABOUT",1,{240,245,252,255});
    fill(r,SCREEN_W-350,36,310,84,{10,23,41,95});
    outline(r,SCREEN_W-350,36,310,84,{94,140,184,90});
    text(r,SCREEN_W-330,55,"WELCOME TO FOXOS",2,{232,242,255,255});
    text(r,SCREEN_W-330,85,"YOUR PS4 DESKTOP",1,{169,199,230,255});
}
void start_menu(SDL_Renderer* r, int selected) {
    fill(r,SCREEN_W/2-270,180,540,470,{18,29,46,247});
    outline(r,SCREEN_W/2-270,180,540,470,{95,130,170,255});
    text(r,SCREEN_W/2-235,207,"FOXOS MENU",2,{239,246,255,255});
    fill(r,SCREEN_W/2-240,240,480,1,{68,92,121,255});
    const char* names[]={"FILES","SETTINGS","ABOUT"};
    const char* hints[]={"BROWSE LOCAL STORAGE","DESKTOP PREFERENCES","FOXOS INFORMATION"};
    for(int i=0;i<3;i++) {
        int y=265+i*105;
        fill(r,SCREEN_W/2-238,y,476,84,i==selected?Color{48,83,126,255}:Color{26,42,63,255});
        icon(r,SCREEN_W/2-218,y+24,i+1);
        text(r,SCREEN_W/2-166,y+22,names[i],2,{241,247,255,255});
        text(r,SCREEN_W/2-166,y+52,hints[i],1,{170,195,222,255});
    }
    text(r,SCREEN_W/2-235,615,"A SELECT     B CLOSE",1,{159,184,211,255});
}
}

int main(int, char**) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0) {
        std::fprintf(stderr,"FoxOS: SDL_Init failed: %s\n",SDL_GetError());
        return 1;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"1");
    SDL_Window* window=SDL_CreateWindow("FoxOS",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
        1920,1080,SDL_WINDOW_SHOWN);
    if(!window) {
        std::fprintf(stderr,"FoxOS: window creation failed: %s\n",SDL_GetError());
        SDL_Quit(); return 1;
    }
    SDL_Renderer* renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED);
    if(!renderer) renderer=SDL_CreateRenderer(window,-1,SDL_RENDERER_SOFTWARE);
    if(!renderer) {
        std::fprintf(stderr,"FoxOS: renderer creation failed: %s\n",SDL_GetError());
        SDL_DestroyWindow(window); SDL_Quit(); return 1;
    }
    SDL_RenderSetLogicalSize(renderer,SCREEN_W,SCREEN_H);
    SDL_SetRenderDrawBlendMode(renderer,SDL_BLENDMODE_BLEND);
    SDL_ShowCursor(SDL_ENABLE);

    SDL_GameController* pad=nullptr;
    for(int i=0;i<SDL_NumJoysticks();++i) {
        if(SDL_IsGameController(i)) { pad=SDL_GameControllerOpen(i); if(pad) break; }
    }

    bool running=true, menu=false;
    int selected=0;
    SDL_Event event{};
    while(running) {
        while(SDL_PollEvent(&event)) {
            if(event.type==SDL_QUIT) running=false;
            if(event.type==SDL_KEYDOWN) {
                if(event.key.keysym.sym==SDLK_ESCAPE) { if(menu) menu=false; else running=false; }
                if(event.key.keysym.sym==SDLK_RETURN || event.key.keysym.sym==SDLK_SPACE) menu=!menu;
                if(menu && event.key.keysym.sym==SDLK_DOWN) selected=(selected+1)%3;
                if(menu && event.key.keysym.sym==SDLK_UP) selected=(selected+2)%3;
            }
            if(event.type==SDL_MOUSEBUTTONDOWN && event.button.button==SDL_BUTTON_LEFT) {
                int mx=0,my=0; SDL_GetMouseState(&mx,&my);
                // SDL_RenderWindowToLogical is not available in the SDL2 PS4 port.
                // Convert window coordinates to the renderer's logical 1280x720 space.
                int windowW=0, windowH=0, logicalW=SCREEN_W, logicalH=SCREEN_H;
                SDL_GetWindowSize(window,&windowW,&windowH);
                SDL_RenderGetLogicalSize(renderer,&logicalW,&logicalH);
                if(windowW>0 && windowH>0) {
                    mx = mx * logicalW / windowW;
                    my = my * logicalH / windowH;
                }
                if(my>SCREEN_H-TASKBAR_H && mx>SCREEN_W/2-110 && mx<SCREEN_W/2-55) menu=!menu;
                else if(menu && mx>SCREEN_W/2-240 && mx<SCREEN_W/2+240 && my>=265 && my<580) {
                    selected=(my-265)/105; if(selected>2) selected=2;
                } else if(menu && (mx<SCREEN_W/2-270 || mx>SCREEN_W/2+270 || my>650)) menu=false;
            }
            if(event.type==SDL_CONTROLLERBUTTONDOWN) {
                const Uint8 b=event.cbutton.button;
                if(b==SDL_CONTROLLER_BUTTON_START) menu=!menu;
                else if(menu && b==SDL_CONTROLLER_BUTTON_DPAD_DOWN) selected=(selected+1)%3;
                else if(menu && b==SDL_CONTROLLER_BUTTON_DPAD_UP) selected=(selected+2)%3;
                else if(menu && b==SDL_CONTROLLER_BUTTON_B) menu=false;
                else if(menu && b==SDL_CONTROLLER_BUTTON_A) menu=false;
            }
        }
        wallpaper(renderer);
        desktop(renderer);
        taskbar(renderer,menu);
        if(menu) start_menu(renderer,selected);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    if(pad) SDL_GameControllerClose(pad);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
