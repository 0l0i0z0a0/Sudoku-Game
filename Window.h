#ifndef WINDOW_H_INCLUDED
#define WINDOW_H_INCLUDED
#include <SDL.h>
#include "SDL_ttf.h"
#include <string>
#include "Dynamic_object.h"

class Window
{
protected:
    SDL_Window* win;
    SDL_Renderer* ren;
    int SCREEN_WIDTH;
    int SCREEN_HEIGHT;
public:
    ~Window();
    Window();
    bool init();
    void close();
    SDL_Renderer* get_ren()
    {
        return ren;
    }
    const int get_h()
    {
        return SCREEN_HEIGHT;
    }
    const int get_w()
    {
        return SCREEN_WIDTH;
    }
};

class Text: public Window
{
private:
    std::string s;
    int x, y;
public:
    Text(std::string, int, int);
    Text();
    virtual ~Text();
    void output(int, SDL_Renderer*);
    void change(std::string, int, int);
};

class Menu: public Text
{
public:
    ~Menu();
    Menu(std::string, int, int);
    Menu();
    void menu_record(Background&);
    bool menu_start( std::string);
    void menu_rules(Background&);
    bool menu_pause(Timer&);
    bool main_menu(Background&);
};

class Name_player: public Menu
{
private:
    std::string name;
public:
    ~Name_player();
    Name_player();
    void enter_name(Background&, SDL_Renderer*);
    std::string get_name()
    {
        return name;
    }
    void results();
    void set_name(std::string name1)
    {
        name=name1;
    }
};

struct record
{
    char name[11];
    double time;
};

class Records: public Menu
{
public:
    ~Records();
    Records();
    void show_records(SDL_Renderer*);
    bool add_record(double, Name_player&);
    void to_text();
    void delete_f();
};

#endif // WINDOW_H_INCLUDED
