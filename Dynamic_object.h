#ifndef DYNAMIC_OBJECT_H_INCLUDED
#define DYNAMIC_OBJECT_H_INCLUDED
#include <SDL.h>
#include "Static_object.h"

class Dynamic_object
{
public:
    virtual ~Dynamic_object(){};
    virtual void move_o(SDL_Event &, Number* )=0;
};

class Square
{
protected:
    int sel_x, sel_y;
    int pr_y, pr_x;
public:
    ~Square();
    Square();
    void draw_square(SDL_Renderer*);
};

class Selected_cell: public Dynamic_object, public Square
{
public:
    ~Selected_cell();
    Selected_cell();
    void move_o(SDL_Event &, Number*);
};

#endif // DYNAMIC_OBJECT_H_INCLUDED
