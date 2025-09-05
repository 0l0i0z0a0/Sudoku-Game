#ifndef STATIC_OBJECT_H_INCLUDED
#define STATIC_OBJECT_H_INCLUDED
#include <SDL.h>

class Static_object
{
public:
    virtual ~Static_object(){};
    virtual bool reflect(int, int, SDL_Renderer*, const int, const int)=0;
};

class Background: public Static_object
{
    char* s;
public:
    ~Background();
    Background(char*);
    bool reflect(int, int, SDL_Renderer*, const int, const int);
    void change_b(char*);
};

class Timer: public Static_object
{
    unsigned int mStartTicks;
    unsigned int mPausedTicks;
    bool mPaused;
    bool mStarted;
public:
    ~Timer();
    Timer();
    bool reflect(int, int, SDL_Renderer*, const int, const int);
    unsigned int getTicks();
    void start();
    void stop();
    void pause();
    void unpause();
};

struct Cell
{
    int cell;
    char var;
};

class Number: public Static_object
{
protected:
    Cell m[9][9];
public:
    ~Number();
    Number(int);
    bool reflect(int, int, SDL_Renderer*, const int, const int);
    void change_num(int, int, int);
    bool is_empty_n(int, int);
    void delete_n(int, int);
    bool check();
};

#endif // STATIC_OBJECT_H_INCLUDED
