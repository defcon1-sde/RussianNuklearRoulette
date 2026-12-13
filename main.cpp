#define RAYLIB_NUKLEAR_IMPLEMENTATION
#include "raylib-nuklear.h"
#include <vector>
#include <random>
#include <iostream>
using namespace std;

enum windowSubState{closed, mainMenu, loadingMenu, winMenu, graphMenu};

int main()
{
    random_device rd;
    mt19937 gen(rd());
    int mw = 1280; int mh = 720;
    int mwc = 1280/2; int mhc = 720/2;
    InitWindow(mw, mh, "FSM Russian Roulette");
    enum windowSubState subState;
    subState = mainMenu;
    std::vector<int> cps;
    for (int c = 32;     c <= 126;    c++) cps.push_back(c);  // Basic Latin
    for (int c = 0x0400; c <= 0x04FF; c++) cps.push_back(c);  // Cyrillic block
    Font font = LoadFontEx("C:/year2/PFSMgame/ofont.ru_Nunito.ttf", 42, cps.data(), (int)cps.size());
    struct nk_context *ctx = InitNuklearEx(font, 42);
    Texture2D BGpreTex[3];
    BGpreTex[0] = LoadTexture("C:/year2/PFSMgame/mainMenu.png");
    BGpreTex[1] = LoadTexture("C:/year2/PFSMgame/winMenu.png");
    BGpreTex[2] = LoadTexture("C:/year2/PFSMgame/graph.png");
    struct nk_image BG[3];
    BG[0] = TextureToNuklearImage(BGpreTex[0]);
    BG[1] = TextureToNuklearImage(BGpreTex[1]);
    BG[2] = TextureToNuklearImage(BGpreTex[2]);
    int current = 0;
    static nk_size progressVal = 0;
    bool closeTag = false;
    bool loadingActive = false;
    static float timer = 0.0f;
    int rng = -1;
    cout << "Hello world!" << endl;
    while(subState){
        UpdateNuklear(ctx);
        nk_style_push_style_item(ctx, &ctx->style.window.fixed_background, nk_style_item_image(BG[current]));
        if(nk_begin(ctx, "Demo", nk_rect(0,0,mw,mh), NK_WINDOW_NO_SCROLLBAR|NK_WINDOW_BACKGROUND)){
            std::uniform_int_distribution<int> intDist(1, 6);
            switch(subState){
                case(mainMenu):
                    current = 0;
                    loadingActive = false;
                    nk_layout_space_begin(ctx, NK_STATIC, 720, 3);
                    nk_layout_space_push(ctx, nk_rect(mwc-300, mhc-100, 600, 60));
                    if(nk_button_label(ctx, "WILL THE PROGRAM KILL ITSELF?")){
                        subState = loadingMenu;
                    }
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc-30, 300, 60));
                    if(nk_button_label(ctx, "VIEW FSM GRAPH")){
                        subState = graphMenu;
                    }
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc+40, 300, 60));
                    if(nk_button_label(ctx, "EXIT TO DESKTOP")){
                        subState = closed;
                    }
                    nk_layout_space_end(ctx);
                    break;
                case(loadingMenu):
                    current = 0;
                    loadingActive = true;
                    rng = intDist(gen);
                    nk_layout_space_begin(ctx, NK_STATIC, 720, 2);
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc-90, 300, 60));
                    nk_label(ctx, "LOADING...", NK_TEXT_CENTERED|NK_TEXT_ALIGN_MIDDLE);
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc-20, 300, 30));
                    nk_progress(ctx, &progressVal, 100, NK_FIXED);
                    nk_layout_space_end(ctx);
                    break;
                case(winMenu):
                    loadingActive = false;
                    rng = -1;
                    current = 1;
                    nk_layout_space_begin(ctx, NK_STATIC, 720, 3);
                    nk_layout_space_push(ctx, nk_rect(mwc-160, mhc-120, 320, 60));
                    nk_label(ctx, "NOTHING HAPPENED", NK_TEXT_CENTERED|NK_TEXT_ALIGN_MIDDLE);
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc-50, 300, 60));
                    if(nk_button_label(ctx, "RETRY")){
                        subState = loadingMenu;
                    }
                    nk_layout_space_push(ctx, nk_rect(mwc-150, mhc+20, 300, 60));
                    if(nk_button_label(ctx, "RETURN")){
                        subState = mainMenu;
                    }
                    nk_layout_space_end(ctx);
                    break;
                case(graphMenu):
                    loadingActive = false;
                    rng = -1;
                    current = 2;
                    nk_layout_space_begin(ctx, NK_STATIC, 720, 2);
                    nk_layout_space_push(ctx, nk_rect(mw-640, 20, 300, 60));
                    nk_label(ctx, "THE GRAPH", NK_TEXT_CENTERED|NK_TEXT_ALIGN_MIDDLE);
                    nk_layout_space_push(ctx, nk_rect(mw-320, 20, 300, 60));
                    if(nk_button_label(ctx, "RETURN")){
                        subState = mainMenu;
                    }
                    nk_layout_space_end(ctx);
                    break;
                    break;
                default:
                    subState = mainMenu;
                    break;
                }
        }
        nk_end(ctx);
        nk_style_pop_style_item(ctx);
        BeginDrawing();
        ClearBackground(RAYWHITE);
        if(loadingActive){
            timer += GetFrameTime();
            progressVal = (nk_size)(fminf(timer / 2.0f, 1.0f) * 100);
            if(timer > 2){
                if(rng == 6){
                    subState = closed;
                }
                else{
                    subState = winMenu;
                }
                timer = 0.0f;
            }
        }
        DrawNuklear(ctx);
        EndDrawing();
    }
    UnloadNuklear(ctx);
    UnloadFont(font);
    UnloadTexture(BGpreTex[0]);
    UnloadTexture(BGpreTex[1]);
    CloseWindow();
    return 0;
}
