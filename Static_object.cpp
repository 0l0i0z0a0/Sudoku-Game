#include "Static_object.h"
#include <SDL_image.h>
#include <SDL.h>
#include "SDL_ttf.h"
#include <iostream>

using namespace std;

Background::~Background(){};
Background::Background(char* s1){s=s1;}
bool Background::reflect(int x, int y, SDL_Renderer* render, const int SCREEN_WIDTH, const int SCREEN_HEIGHT)
{
    SDL_Surface* surface=IMG_Load(s);
    if(surface==NULL)
    {
        cout<<"Couldn't load an image! Error: "<<" "<<SDL_GetError()<<endl;
        return 0;
    }
    SDL_Rect stretchRect={x, y, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_Texture *texture = SDL_CreateTextureFromSurface(render, surface);
    SDL_FreeSurface(surface);
    SDL_SetRenderDrawColor(render, 255, 255, 255, 0);
    SDL_RenderCopy(render, texture, NULL, &stretchRect);
    SDL_DestroyTexture(texture);
    return 1;
}
void Background::change_b(char* s1)
{
    s=s1;
}


Timer::~Timer(){};
Timer::Timer()
{
    mStartTicks = 0;
    mPausedTicks = 0;
    mPaused = false;
    mStarted = false;
}
bool Timer::reflect(int x, int y, SDL_Renderer* render, const int SCREEN_WIDTH, const int SCREEN_HEIGHT)
{
    int mint, sec;
    string s;
    mint=getTicks() / 1000.f/60;
    if(((getTicks() / 1000.f)-mint*60)<10)
    {
        sec=getTicks() / 1000.f-mint*60;
        s=to_string(mint);
        s+=":0";
        s+=to_string(sec);
    }
    else
    {
        mint=getTicks() / 1000.f/60;
        sec=getTicks() / 1000.f-mint*60;
        s=to_string(mint);
        s+=":";
        s+=to_string(sec);
    }
    TTF_Font *font=TTF_OpenFont("calibri.ttf", 30);
    SDL_Color color={0, 0, 0};
    int x1=0, y1=0;
    SDL_Surface* surface=TTF_RenderText_Solid(font, s.c_str(), color);
    SDL_Texture* texture =SDL_CreateTextureFromSurface(render, surface);
    SDL_FreeSurface(surface);
    SDL_QueryTexture(texture, NULL, NULL, &x1, &y1);
    SDL_Rect dstrect={x, y, x1, y1};
    SDL_RenderCopy(render, texture, NULL, &dstrect);

    SDL_DestroyTexture(texture);
    TTF_CloseFont(font);
    return 1;
}
unsigned int Timer::getTicks()
{
    unsigned int time = 0;
    if(mStarted)
    {
        if(mPaused)
        {
            time=mPausedTicks;
        }
        else
        {
            time=SDL_GetTicks()-mStartTicks;
        }
    }
    return time;
}
void Timer::start()
{
    mStarted=true;
    mPaused=false;
    mStartTicks=SDL_GetTicks();
    mPausedTicks=0;
}
void Timer::stop()
{
    mStarted=false;
    mPaused=false;
    mStartTicks=0;
    mPausedTicks=0;
}
void Timer::pause()
{
    if( mStarted && !mPaused )
    {
        mPaused=true;
        mPausedTicks=SDL_GetTicks()-mStartTicks;
        mStartTicks=0;
    }
}
void Timer::unpause()
{
    if(mStarted&&mPaused)
    {
        mPaused=false;
        mStartTicks=SDL_GetTicks()-mPausedTicks;
        mPausedTicks=0;
    }
}



Number::~Number(){};
Number::Number(int k)
{
    for(int i=0; i<9; i++)
                for(int j=0; j<9; j++)
                    m[i][j].var=1;
    if(k==1)
    {
        m[0][8].cell=m[1][5].cell=m[7][1].cell=1;
        m[2][2].cell=m[3][6].cell=m[8][4].cell=2;
        m[5][0].cell=m[6][7].cell=3;
        m[1][2].cell=m[4][7].cell=m[7][6].cell=m[8][3].cell=4;
        m[0][0].cell=m[3][3].cell=5;
        m[4][5].cell=m[5][6].cell=m[6][2].cell=6;
        m[1][3].cell=m[2][1].cell=m[3][8].cell=m[4][2].cell=7;
        m[8][0].cell=8;
        m[0][3].cell=m[1][0].cell=m[6][6].cell=m[7][5].cell=9;

        m[0][8].var=m[1][5].var=m[7][1].var=0;
        m[2][2].var=m[3][6].var=m[8][4].var=0;
        m[5][0].var=m[6][7].var=0;
        m[1][2].var=m[4][7].var=m[7][6].var=m[8][3].var=0;
        m[0][0].var=m[3][3].var=0;
        m[4][5].var=m[5][6].var=m[6][2].var=0;
        m[1][3].var=m[2][1].var=m[3][8].var=m[4][2].var=0;
        m[8][0].var=0;
        m[0][3].var=m[1][0].var=m[6][6].var=m[7][5].var=0;
    }
    else
    {
        if(k==2)
        {
            m[0][3].cell=m[6][4].cell=m[8][8].cell=1;
            m[0][6].cell=m[3][4].cell=m[6][5].cell=2;
            m[1][7].cell=m[2][4].cell=m[4][8].cell=m[5][5].cell=m[7][0].cell=3;
            m[2][1].cell=m[4][3].cell=m[8][6].cell=4;
            m[0][8].cell=m[4][4].cell= m[6][1].cell= m[7][5].cell= m[8][7].cell=5;
            m[2][8].cell=m[3][0].cell=m[4][5].cell=m[8][1].cell=6;
            m[2][6].cell=m[5][2].cell=m[7][1].cell=m[8][5].cell=7;
            m[0][1].cell=m[3][8].cell=m[4][0].cell=8;
            m[2][2].cell=m[4][1].cell=m[5][3].cell=m[6][0].cell=m[7][8].cell=9;

            m[0][3].var=m[6][4].var=m[8][8].var=0;
            m[0][6].var=m[3][4].var=m[6][5].var=0;
            m[1][7].var=m[2][4].var=m[4][8].var=m[5][5].var=m[7][0].var=0;
            m[2][1].var=m[4][3].var=m[8][6].var=0;
            m[0][8].var=m[4][4].var= m[6][1].var= m[7][5].var= m[8][7].var=0;
            m[2][8].var=m[3][0].var=m[4][5].var=m[8][1].var=0;
            m[2][6].var=m[5][2].var=m[7][1].var=m[8][5].var=0;
            m[0][1].var=m[3][8].var=m[4][0].var=0;
            m[2][2].var=m[4][1].var=m[5][3].var=m[6][0].var=m[7][8].var=0;
        }
        if(k==3)
        {
            m[1][3].cell=m[2][0].cell=m[3][4].cell=m[8][5].cell=1;
            m[0][0].cell=m[3][5].cell=m[5][2].cell=2;
            m[0][8].cell=m[1][5].cell=m[2][2].cell=m[5][0].cell=3;
            m[0][2].cell=m[3][8].cell=m[5][1].cell=4;
            m[0][4].cell=m[1][8].cell= m[2][1].cell= m[4][5].cell= m[6][3].cell=m[7][7].cell=5;
            m[1][0].cell=m[6][4].cell=6;
            m[1][4].cell=m[2][7].cell=m[5][5].cell=m[7][3].cell=7;
            m[1][2].cell=m[4][4].cell=m[5][8].cell=8;
            m[0][3].cell=m[2][8].cell=m[4][0].cell=m[7][5].cell=9;

            m[1][3].var=m[2][0].var=m[3][4].var=m[8][5].var=0;
            m[0][0].var=m[3][5].var=m[5][2].var=0;
            m[0][8].var=m[1][5].var=m[2][2].var=m[5][0].var=0;
            m[0][2].var=m[3][8].var=m[5][1].var=0;
            m[0][4].var=m[1][8].var= m[2][1].var= m[4][5].var= m[6][3].var=m[7][7].var=0;
            m[1][0].var=m[6][4].var=0;
            m[1][4].var=m[2][7].var=m[5][5].var=m[7][3].var=0;
            m[1][2].var=m[4][4].var=m[5][8].var=0;
            m[0][3].var=m[2][8].var=m[4][0].var=m[7][5].var=0;
        }
    }
}
bool Number::reflect(int x, int y, SDL_Renderer* render, const int SCREEN_WIDTH, const int SCREEN_HEIGHT)
{
    TTF_Font *font=TTF_OpenFont("calibri.ttf", 40);
    SDL_Color color={0, 0, 0};
    SDL_Color color1={100, 149, 237};
    SDL_Surface* surface=NULL;
    SDL_Texture* texture=NULL;
    string str;
    int x1=0, y1=0;
    int x2=x;
    for(int i=0; i<9; i++)
    {
        for(int j=0; j<9; j++)
        {
            if(m[i][j].var!=1)
            {
                str=to_string(m[i][j].cell);
                if(m[i][j].var==0) surface=TTF_RenderText_Solid(font, str.c_str(), color1);
                else surface=TTF_RenderText_Solid(font, str.c_str(), color);
                texture =SDL_CreateTextureFromSurface(render, surface);
                SDL_QueryTexture(texture, NULL, NULL, &x1, &y1);
                SDL_Rect dstrect={x, y, x1, y1};
                SDL_RenderCopy(render, texture, NULL, &dstrect);
                SDL_FreeSurface(surface);
                SDL_DestroyTexture(texture);
            }
            x+=57;
        }
        y+=53;
        x=x2;
    }
    TTF_CloseFont(font);
    return 1;
}
void Number::change_num(int n, int j, int i)
{
    if(m[i][j].var==1)
    {
        m[i][j].cell=n;  m[i][j].var=2;
    }
}
bool Number::is_empty_n(int j, int i)
{
    if(m[i][j].var==1 || m[i][j].var==0)
        return 0;
    return 1;
}
void Number::delete_n(int j, int i)
{
    m[i][j].var=1;
}
bool Number::check()
{
    int k;
    for (int i = 1; i < 10; i++)
    {
        for(int col=0; col<9; col++)
        {
            k=0;
            for(int j=0; j<9; j++)
            {
                if(m[i][j].var!=1)
                {
                    if (m[j][col].cell==i)
                    {
                        k++;
                        if(k>1) return 0;
                    }
                }
            }
            if(k==0)
                return 0;
        }
    }
    for (int i = 1; i < 10; i++)
    {
        for(int row=0; row<9; row++)
        {
            k=0;
            for(int j=0; j<9; j++)
            {
                if(m[i][j].var!=1)
                {
                    if (m[row][j].cell==i)
                    {
                        k++;
                        if(k>1) return 0;
                       }
                }
            }
            if(k==0)
                return 0;
        }
    }
    int a=0, b=3;
    int c=0, d=3;
    k=0;
    int coli=0;
    while(coli!=9)
    {
        for(int n=1; n<10; n++)
        {
            k=0;
            for (int i = a; i < b; i++)
            {
                for(int j=c; j<d; j++)
                {
                    if(m[i][j].var!=1)
                    {
                        if (m[i][j].cell==n)
                        {
                            k++;
                            if(k>1) return 0;
                        }
                    }
                }
            }
            if(k==0)
                return 0;
        }
        coli++;
        if(coli!=3 && coli!=6) {c+=3; d+=3;}
        else
        {
            if(coli==3 || coli==6) {a+=3; b+=3; c=0; d=3;}
        }
    }
    return 1;
}
