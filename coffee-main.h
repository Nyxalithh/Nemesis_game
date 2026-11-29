#ifndef COFFEE_MAIN_H
#define COFFEE_MAIN_H
#include <SDL3/SDL.h>
#include "main.h"

int coffee_init(App* app);
int coffee_main(App* app, float deltaTime);
void coffee_render(App *app);
void coffee_update(App *app);
void coffeeDestroy(App *app);
void coffeeKeyHandle(App *app, SDL_Event *event);
void update_order(App *app);
void end_coffee(App *app);

#endif