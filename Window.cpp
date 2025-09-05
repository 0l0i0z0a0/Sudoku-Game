#include "Window.h"
#include <SDL.h>
#include "SDL_ttf.h"
#include <SDL_image.h>
#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include "Dynamic_object.h"

using namespace std;

Window::Window()
{
    win=NULL;
    ren=NULL;
    SCREEN_WIDTH = 900;
    SCREEN_HEIGHT = 800;
}
Window::~Window(){};
bool Window::init()
{
    if(SDL_Init(SDL_INIT_VIDEO)<0)
	{
		cout <<"SDL could not initialise! Error: "<<SDL_GetError()<<endl;
		return 0;
	}
	if(TTF_Init()!=0)
    {
        cout <<"Can't init TTF: "<<SDL_GetError()<< endl;
        return 0;
    }
    if(!IMG_Init(IMG_INIT_JPG))
    {
        cout << "Can't init SDL_Image: " << SDL_GetError() << endl;
        return 0;
    }
	else
	{
		win=SDL_CreateWindow("Sudoku",SDL_WINDOWPOS_UNDEFINED,SDL_WINDOWPOS_UNDEFINED,SCREEN_WIDTH,SCREEN_HEIGHT,SDL_WINDOW_SHOWN);
		if(win==NULL)
		{
			cout <<"Window could not be created! Error: "<<SDL_GetError()<<endl;
			return 0;
		}
		ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED);
        if (ren == NULL)
        {
            cout << "Can't create renderer: " << SDL_GetError() << endl;
            return 0;
        }
        return 1;
    }
}
void Window::close()
{
    SDL_DestroyRenderer(ren);
    ren = NULL;

    SDL_DestroyWindow(win);
    win = NULL;

    IMG_Quit();
    TTF_Quit();
	SDL_Quit();
}

Text::Text(string s1, int x1, int y1): s(s1), x(x1), y(y1){};
Text::Text()
{
    s='0';
    x=0;
    y=0;
}
Text::~Text(){};
void Text::output(int a, SDL_Renderer* ren)
{
    TTF_Font *font=TTF_OpenFont("calibri.ttf", a);
    SDL_Color color={0, 0, 0};
    int x1=0, y1=0;
    SDL_Surface* surface=TTF_RenderText_Solid(font, s.c_str(), color);
    SDL_Texture* texture =SDL_CreateTextureFromSurface(ren, surface);
    SDL_FreeSurface(surface);
    SDL_QueryTexture(texture, NULL, NULL, &x1, &y1);
    SDL_Rect dstrect={x, y, x1, y1};
    SDL_RenderCopy(ren, texture, NULL, &dstrect);

    SDL_DestroyTexture(texture);
    TTF_CloseFont(font);
}
void Text::change(string s1, int x1, int y1)
{
    s=s1;
    x=x1;
    y=y1;
}


Menu::~Menu(){};
Menu::Menu(string s, int x, int y): Text(s, x, y){};
Menu::Menu(){};
void Menu::menu_record(Background& b)
{
    bool quit=false;
    SDL_Event ev;
    Records rec;
    while(!quit)
    {
        while(SDL_PollEvent(&ev)>0)
        {
            if(ev.key.keysym.sym==SDLK_ESCAPE) quit=true;
            else
            {
                if(ev.key.keysym.sym==SDLK_e) rec.delete_f();
                else
                {
                    if(ev.key.keysym.sym==SDLK_p) rec.to_text();
                }
            }
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, 900, 800);
        change("Press 'e' to delete records", 10, 660);
        output(30, ren);
        change("Press 'p' to prepare file for print", 10, 700);
        output(30, ren);
        change("Press 'escape' to back to menu", 10, 740);
        output(30, ren);
        rec.show_records(ren);
        SDL_RenderPresent(ren);
        SDL_Delay(500);
    }
}
bool Menu::menu_start( string name)
{
    bool quit=false;
    Background b("background_sudoku.jpg");
    Number num(rand() % 3 +1);
    Name_player name1;
    name1.set_name(name);
    Records rec;
    Selected_cell sel;
    Timer time;
    time.start();
    SDL_Event ev;
    while(!quit)
    {
        while(SDL_PollEvent(&ev)>0)
        {
            if(ev.key.keysym.sym==SDLK_ESCAPE)
            {
                if(menu_pause(time))
                {
                    quit=true; return 0;
                }
            }
            if(ev.key.keysym.sym==SDLK_RETURN && ev.key.repeat==0)
            {
                if(num.check())
                {
                    double s=time.getTicks()/1000.f;
                    SDL_SetRenderDrawColor(ren, 255, 182, 193, 0);
                    change("You won", 300, 300);
                    SDL_RenderClear(ren);
                    output(70, ren);
                    SDL_RenderPresent(ren);
                    SDL_Delay(2000);
                    rec.add_record( s, name1);
                    return 0;
                }
                else
                {
                    time.pause();
                    SDL_SetRenderDrawColor(ren, 255, 182, 193, 0);
                    change("You're wrong. Try again", 240, 300);
                    SDL_RenderClear(ren);
                    output(40, ren);
                    SDL_RenderPresent(ren);
                    SDL_Delay(2000);
                    time.unpause();
                    SDL_PollEvent(&ev);
                    SDL_PollEvent(&ev);
                }
            }
            if(ev.type==SDL_KEYDOWN)
                sel.move_o(ev, &num);
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        time.reflect(800, 10, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        sel.draw_square(ren);
        num.reflect(200, 165, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        change("CHECK 'ENTER'", 10, 700);
        output(50, ren);
        change("Use UP DOWN LEFT RIGHT buttons to select cell", 10, 10);
        output(30, ren);
        change("PAUSE 'ESCAPE'", 500, 700);
        output(50, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(16.6);
    }
}

void Menu::menu_rules(Background & b)
{
    bool quit=false;
    SDL_Event ev;
    while(!quit)
    {
        while(SDL_PollEvent(&ev)>0)
        {
            if(ev.key.keysym.sym==SDLK_ESCAPE) quit=true;
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        change("Press 'escape' to back to menu", 10, 720);
        output(30, ren);
        change("Fill in the free cells with numbers from 1 to 9", 20, 30);
        output(40, ren);
        change("so that in each row, in each column and in each", 20, 90);
        output(40, ren);
        change("small 3x3 square, each number occurs only once.", 20, 150);
        output(40, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(50);
    }
}
bool Menu::menu_pause(Timer& time)
{
    bool quit=false;
    SDL_Event ev;
    Background b("menu.jpg");
    time.pause();
    int k=0;
    while(!quit)
    {
        while(SDL_PollEvent(&ev)>0)
        {
            if(ev.key.keysym.sym==SDLK_e) {time.stop(); quit=true; k=1;}
            if(ev.key.keysym.sym==SDLK_c) {time.unpause(); quit=true; k=0;}
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        change("Press 'C' to continue", 200, 280);
        output(40, ren);
        change("Press 'E' to back to menu", 200, 330);
        output(40, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(16.6);
    }
    return k;
}
bool Menu::main_menu(Background & b)
{
    bool quit=false;
    b.change_b("menu.jpg");
    Name_player name;
    name.enter_name(b, get_ren());
    name.results();
    Records rec;
    while(!quit)
    {
        SDL_Event ev;
        while(SDL_PollEvent(&ev)>0)
        {
            if(ev.key.keysym.sym==SDLK_1) menu_start(name.get_name());
            else
            {
                if(ev.key.keysym.sym==SDLK_2) menu_record(b);
                else
                {
                    if(ev.key.keysym.sym==SDLK_3)
                    {
                        name.enter_name(b, ren);
                        remove("Results.bin");
                        ofstream f("Results.bin", ios::binary);
                        f.close();
                    }
                    else
                    {
                        if(ev.key.keysym.sym==SDLK_4) menu_rules(b);
                        else
                        {
                            if(ev.key.keysym.sym==SDLK_5)
                            {
                                quit=true;
                                remove("Results.bin");
                                return 1;
                            }
                        }
                    }
                }
            }
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, SCREEN_WIDTH, SCREEN_HEIGHT);
        change("1 Start game", 50, 0);
        output(60, ren);
        change("2 Watch records", 50, 65);
        output(60, ren);
        change("3 Change player", 50, 130);
        output(60, ren);
        change("4 Rules of game", 50, 195);
        output(60, ren);
        change("5 Exit", 50, 255);
        output(60, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(50);
    }
}

Name_player::~Name_player(){};
Name_player::Name_player(){};
void Name_player::enter_name(Background& b, SDL_Renderer* ren)
{
    bool quit=false;
    string n;
    int k=0;
    SDL_Event ev;
    SDL_FlushEvent(SDL_TEXTINPUT);
    while(!quit)
    {
        while(SDL_PollEvent(&ev))
        {
            if(ev.type==SDL_KEYDOWN)
            {
                if ( ev.key.keysym.sym == SDLK_RETURN && n.size())
                {
                        quit = true;
                        break;
                }
                else
                {
                    if((ev.key.keysym.sym == SDLK_BACKSPACE) && n.size())
                    {
                        n.pop_back();
                        k--;
                    }
                }
            }
            else
            {
                if ( ev.type == SDL_TEXTINPUT && k!=10)
                {
                    n+= ev.text.text;
                    k++;
                }
            }
        }
        SDL_RenderClear(ren);
        b.reflect(0, 0, ren, 900, 800);
        change("Enter player name", 245, 200);
        output(40, ren);
        change(n, 245, 250);
        output(40, ren);
        SDL_RenderPresent(ren);
        SDL_Delay(50);
    }
    name=n.c_str();
    return;
}
void Name_player::results()
{
    ofstream f1("Results.bin", ios::binary);
    f1.close();
}


Records::~Records(){};
Records::Records(){};
void Records::show_records(SDL_Renderer* ren)
{
    ifstream f("Records.bin", ios::binary);
    record rec;
    int i, mint, sec;;
    if(!f || !f.read((char*)&rec, sizeof(record)))
    {
        change("There are no records yet", 10, 0);
        output(60, ren);
    }
    else
    {
        i=60;
        f.seekg(0, ios::beg);
        change("Records", 10, 10);
        output(40, ren);
        while(f.read((char*)&rec, sizeof(record)))
        {
            string s, s1;
            s=rec.name;
            change(s, 10, i);
            output(30, ren);
            mint=rec.time/60;
            sec=rec.time-60*mint;
            s1=to_string(mint);
            s1+=":";
            if(sec<10)
                s1+="0";
            s1+=to_string(sec);
            change(s1, 300, i);
            output(30, ren);
            i+=35;
        }
        f.close();
    }
    change("Results of current session", 10, 420);
    output(40, ren);
    ifstream f1;
    f1.open("Results.bin", ios::binary);
    if(!f1 || !f1.read((char*)&rec, sizeof(record)))
    {
        change("There are no results", 10, 470);
        output(30, ren);
    }
    else
    {
        i=470;
        f1.seekg(0, ios::beg);
        while(f1.read((char*)&rec, sizeof(record)))
        {
            string s, s1;
            s=rec.name;
            change(s, 10, i);
            output(30, ren);
            mint=rec.time/60;
            sec=rec.time-60*mint;
            s1=to_string(mint);
            s1+=":";
            if(sec<10)
                s1+="0";
            s1+=to_string(sec);
            change(s1, 300, i);
            output(30, ren);
            i+=35;
        }
    }
    f1.close();
}
bool Records::add_record(double time,  Name_player& player)
{
    ifstream f("Records.bin", ios::binary);
    int k=0;
    record rec;
    vector<record> s;
    while(f.read((char*)&rec, sizeof(record)))
    {
        k++;
        s.push_back(rec);
    }
    f.close();
    remove("Records.bin");
    ofstream f1("Records.bin", ios::binary);
    record rec1;
    strcpy(rec1.name, player.get_name().c_str());
    rec1.time=time;
    if(k==0)
        f1.write((char*)&rec1, sizeof(record));
    int flag=1;
    if(k==10)
    {
        for(int i=0; i<k; i++)
        {
            if(s.at(i).time>=rec1.time && i!=9 && flag)
            {
                f1.write((char*)&rec1, sizeof(record));
                f1.write((char*)&s.at(i), sizeof(record));
                flag=0;
            }
            else
            {
                if(s.at(i).time>=rec1.time && i==9 && flag)
                {
                    f1.write((char*)&rec1, sizeof(record));
                    flag=0;
                }
                else
                {
                    if(!flag && i==9);
                    else
                    {
                        if(s.at(i).time<=rec1.time || s.at(i).time>=rec1.time)
                            f1.write((char*)&s.at(i), sizeof(record));
                    }
                }
            }
        }
    }
    else
    {
        if(k>0 && k<10)
        {
            for(int i=0; i<k; i++)
            {
                if(s.at(i).time<=rec1.time)
                {
                    f1.write((char*)&s.at(i), sizeof(record));
                }
                else
                {
                    if(s.at(i).time>=rec1.time && flag)
                    {
                        f1.write((char*)&rec1, sizeof(record));
                        f1.write((char*)&s.at(i), sizeof(record));
                        flag=0;
                    }
                    else
                        f1.write((char*)&s.at(i), sizeof(record));
                }
            }
            if(flag)
            {
                f1.write((char*)&rec1, sizeof(record));
            }
        }
    }
    remove ("Results.bin");
    ofstream f2("Results.bin", ios::binary);
    f2.write((char*)&rec1, sizeof(record));
    f2.close();
    f1.close();
    return 0;
}
void Records::to_text()
{
    ifstream f("Records.bin", ios::binary);
    ofstream f1("Records.txt");
    record rec;
    int k=0;
    vector<record> s;
    while(f.read((char*)&rec, sizeof(record)))
    {
        k++;
        s.push_back(rec);
    }
    if(k==0)
    {
        f1<<"There is no records"<<endl;
        f.close();
        f1.close();
        return;
    }
    for(int i=0; i<k; i++)
    {
        string s1;
        rec=s.at(i);
        s1=rec.name;
        int mint=rec.time/60;
        int sec=rec.time-60*mint;
        s1+="        ";
        s1+=to_string(mint);
        s1+=":";
        if(sec<10)
            s1+="0";
        s1+=to_string(sec);
        f1<<s1<<endl;
    }
    f.close();
    f1.close();
}
void Records::delete_f()
{
    remove("Records.bin");
    ofstream f("Records.bin", ios::binary);
    f.close();
}
