#include "Dynamic_object.h"
#include "Static_object.h"
#include <string>
#include <SDL_image.h>
#include <SDL.h>
#include <stdlib.h>
#define SEL_CELL 0x00, 0x00, 0x00, 0x40


Square::~Square(){};
Square::Square()
{
    sel_x=0;
    sel_y=0;
    pr_y=0;
    pr_x=0;
}
void Square::draw_square(SDL_Renderer* ren)
{
    int x=184+sel_x*56, y=177+51*sel_y;
    if(sel_x>0 && sel_x<4)
        x+=1;
    if(sel_y>0 && sel_y<4)
        y+=1;
    if(sel_x==3)
    {
        x+=2;
        pr_x=x;
    }
    if(sel_y==3)
    {
        y+=5;
        pr_y=y;
    }
    if(sel_y>3)
    {
        y=pr_y+51*(sel_y-3);
        if(sel_y==5) y+=2;
        else
        {
            if(sel_y==6) y+=6;
            else
            {
                if(sel_y==7) y+=7;
                else
                {
                    if(sel_y==8)
                        y+=8;
                }
            }
        }
    }
    if(sel_x>3)
    {
        x=pr_x+56*(sel_x-3);
        if(sel_x==5) x+=1;
        else
        {
            if(sel_x==6 ||sel_x==7 ||sel_x==8) x+=4;
        }
    }
    SDL_SetRenderDrawColor ( ren,  215, 219, 221, 255);
    SDL_Rect select = { x, y, 56, 51};
    SDL_RenderFillRect (ren, &select);
}


Selected_cell::~Selected_cell(){};
Selected_cell::Selected_cell(){};
void Selected_cell::move_o(SDL_Event &event, Number* n)
{
    int sym = event.key.keysym.sym;
    switch(sym)
    {
        case SDLK_UP:
        {
            if(sel_y>0)
                sel_y--;
            break;
        }
        case SDLK_DOWN:
        {
            if(sel_y<8)
                sel_y++;
            break;
        }
        case SDLK_LEFT:
        {
            if(sel_x>0)
                sel_x--;
            break;
        }
        case SDLK_RIGHT:
        {
            if(sel_x<8)
                sel_x++;
            break;
        }
        case SDLK_1:
        {
            n->change_num(1, sel_x, sel_y);
            break;
        }
        case SDLK_2:
        {
            n->change_num(2, sel_x, sel_y);
            break;
        }
        case SDLK_3:
        {
            n->change_num(3, sel_x, sel_y);
            break;
        }
        case SDLK_4:
        {
            n->change_num(4, sel_x, sel_y);
            break;
        }
        case SDLK_5:
        {
            n->change_num(5, sel_x, sel_y);
            break;
        }
        case SDLK_6:
        {
            n->change_num(6, sel_x, sel_y);
            break;
        }
        case SDLK_7:
        {
            n->change_num(7, sel_x, sel_y);
            break;
        }
        case SDLK_8:
        {
            n->change_num(8, sel_x, sel_y);
            break;
        }
        case SDLK_9:
        {
            n->change_num(9, sel_x, sel_y);
            break;
        }
        case SDLK_BACKSPACE:
        {
            if(n->is_empty_n(sel_x, sel_y))
            {
                n->delete_n(sel_x, sel_y);
            }
        }
    }
}
