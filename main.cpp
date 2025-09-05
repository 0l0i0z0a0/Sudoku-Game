#include <SDL.h>
#include <iostream>
#include "Window.h"
#include "Dynamic_object.h"

using namespace std;

int main(int argc,char* argv[])
{
	Menu menu;
	if(!menu.init())
    {
        cout << "Can't Init SDL! Error: " << SDL_GetError() << endl;
		menu.close();
		return 1;
    }
    Background b("splashscreen.jpg");
    SDL_RenderClear(menu.get_ren());
    b.reflect(0, 0, menu.get_ren(), menu.get_w(), menu.get_h());
    SDL_RenderPresent(menu.get_ren());
    SDL_Delay(3000);
    while(!menu.main_menu(b));
	menu.close();
	return 0;
}
