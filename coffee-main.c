#include "coffee-main.h"
#include "main.h"



int coffee_init(App* app){ 
    SDL_Log("[DEBUG] coffee init!\n\tcreation des texture!");

    app->all_coffee.minuteur = 1;
    
    app->all_coffee.rect_end_coffee_UID.h = 512/2.5f;
    app->all_coffee.rect_end_coffee_UID.w = 376/2.5f;
    app->all_coffee.rect_end_coffee_UID.x = app->window_rect.w/2    -   app->all_coffee.rect_end_coffee_UID.w/2;
    app->all_coffee.rect_end_coffee_UID.y = app->window_rect.h/2    -   app->all_coffee.rect_end_coffee_UID.h/2     -   70;

    app->player.energy = 10;    //sur 10
    app->player.money = 0;
    app->player.sanity = 70; //70 sur 100

    app->all_coffee.orders[0] = "RASPBERRY CAKE";
    app->all_coffee.orders[1] = "BLUEBERRY CAKE";
    app->all_coffee.orders[2] = "STRAWBERRY CAKE";

    app->all_coffee.current_food_slot_texture = NULL;

    app->all_coffee.object_in_hand.which = 0;

    app->all_coffee.coffee_rect.h = 128*2;
    app->all_coffee.coffee_rect.w = 256*2;
    app->all_coffee.coffee_rect.x = 0;
    app->all_coffee.coffee_rect.y = 0;

    app->all_coffee.blueberry_cake.rect.h = 13*2;
    app->all_coffee.blueberry_cake.rect.w = 24*2;
    app->all_coffee.blueberry_cake.rect.x = 50*2; //*2 car il faut que se soit proportionnelle au bg
    app->all_coffee.blueberry_cake.rect.y = 46*2;
    app->all_coffee.blueberry_cake.hitbox.ax = app->all_coffee.blueberry_cake.rect.x;
    app->all_coffee.blueberry_cake.hitbox.ay = app->all_coffee.blueberry_cake.rect.y;
    app->all_coffee.blueberry_cake.hitbox.bx = app->all_coffee.blueberry_cake.rect.x    +   app->all_coffee.blueberry_cake.rect.w;
    app->all_coffee.blueberry_cake.hitbox.by = app->all_coffee.blueberry_cake.rect.y    +   app->all_coffee.blueberry_cake.rect.h;

    app->all_coffee.strawberry_cake.rect.h = 13*2;
    app->all_coffee.strawberry_cake.rect.w = 24*2;
    app->all_coffee.strawberry_cake.rect.x = 25*2; //*2 car il faut que se soit proportionnelle au bg
    app->all_coffee.strawberry_cake.rect.y = 46*2;
    app->all_coffee.strawberry_cake.hitbox.ax = app->all_coffee.strawberry_cake.rect.x;
    app->all_coffee.strawberry_cake.hitbox.ay = app->all_coffee.strawberry_cake.rect.y;
    app->all_coffee.strawberry_cake.hitbox.bx = app->all_coffee.strawberry_cake.rect.x    +   app->all_coffee.strawberry_cake.rect.w;
    app->all_coffee.strawberry_cake.hitbox.by = app->all_coffee.strawberry_cake.rect.y    +   app->all_coffee.strawberry_cake.rect.h;

    app->all_coffee.raspberry_cake.rect.h = 13*2;
    app->all_coffee.raspberry_cake.rect.w = 24*2;
    app->all_coffee.raspberry_cake.rect.x = 0*2; //*2 car il faut que se soit proportionnelle au bg
    app->all_coffee.raspberry_cake.rect.y = 46*2;
    app->all_coffee.raspberry_cake.hitbox.ax = app->all_coffee.raspberry_cake.rect.x;
    app->all_coffee.raspberry_cake.hitbox.ay = app->all_coffee.raspberry_cake.rect.y;
    app->all_coffee.raspberry_cake.hitbox.bx = app->all_coffee.raspberry_cake.rect.x    +   app->all_coffee.raspberry_cake.rect.w;
    app->all_coffee.raspberry_cake.hitbox.by = app->all_coffee.raspberry_cake.rect.y    +   app->all_coffee.raspberry_cake.rect.h;

    app->all_coffee.food_slot.rect.h = 29;
    app->all_coffee.food_slot.rect.w = 64;  //pas *2 car j'ai petre un peu abuser sur la taille
    app->all_coffee.food_slot.rect.x = 68*2; 
    app->all_coffee.food_slot.rect.y = 80*2;    //*2 car il faut que se soit proportionnelle au bg
    app->all_coffee.food_slot.hitbox.ax = app->all_coffee.food_slot.rect.x;
    app->all_coffee.food_slot.hitbox.ay = app->all_coffee.food_slot.rect.y;
    app->all_coffee.food_slot.hitbox.bx = app->all_coffee.food_slot.rect.x    +   app->all_coffee.food_slot.rect.w;
    app->all_coffee.food_slot.hitbox.by = app->all_coffee.food_slot.rect.y    +   app->all_coffee.food_slot.rect.h;





    app->all_coffee.end_coffee_UID = create_texture(app, "Asset/UID/coffeeFinished.bmp");
   
    app->all_coffee.bg = create_texture(app, "Asset/coffee_shop/coffee_bg.bmp");
    app->all_coffee.table = create_texture(app, "Asset/coffee_shop/coffee_table.bmp");
    app->all_coffee.cake_oven = create_texture(app, "Asset/coffee_shop/cakeOven.bmp");
    app->all_coffee.tableau = create_texture(app, "Asset/coffee_shop/tafel.bmp");
    app->all_coffee.blueberry_cake.texture = create_texture(app, "Asset/coffee_shop/cake_blueberry.bmp");
    app->all_coffee.raspberry_cake.texture = create_texture(app, "Asset/coffee_shop/cake_framboise.bmp");
    app->all_coffee.strawberry_cake.texture = create_texture(app, "Asset/coffee_shop/cake_strawberry.bmp");

    app->all_coffee.food_slot.texture[0] = create_texture(app, "Asset/coffee_shop/foodSlot.bmp");

    app->current_scene = 2; //on passe a scene 2 donc c'est coffee main qui va se faire appeler maintenant.

    return 1;
}

void coffe_hitbox_refresh(App* app){
    
}

int coffee_main(App* app, float deltaTime){
        coffee_render(app);
        coffee_update(app);

        app->all_coffee.minuteur -= deltaTime;
    
        return 1;
}


void coffee_render(App *app){
    SDL_SetRenderDrawColor(app->renderer, 0x5, 0x0, 0x10, 0xFF);
    SDL_RenderClear(app->renderer);

    if(!SDL_RenderTexture(app->renderer, app->all_coffee.bg , NULL, &app->all_coffee.coffee_rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}

    if(!SDL_RenderTexture(app->renderer, app->all_coffee.tableau , NULL, &app->all_coffee.coffee_rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}

    if(!SDL_RenderTexture(app->renderer, app->all_coffee.table , NULL, &app->all_coffee.coffee_rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}

    if(!SDL_RenderTexture(app->renderer, app->all_coffee.cake_oven , NULL, &app->all_coffee.coffee_rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}
    
    if(!SDL_RenderTexture(app->renderer, app->all_coffee.food_slot.texture[0] , NULL, &app->all_coffee.food_slot.rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}

        SDL_SetRenderDrawColor(app->renderer, 72, 221, 215, 0xFF);
        SDL_RenderDebugTextFormat(app->renderer, 134.0f*2, 7.0f*2, "%s", app->all_coffee.orders[0]);
        SDL_RenderDebugTextFormat(app->renderer, 134.0f*2, 19.0f*2, "%s", app->all_coffee.orders[1]);       //tafel writings
        SDL_RenderDebugTextFormat(app->renderer, 134.0f*2, 31.0f*2, "%s", app->all_coffee.orders[2]);

        SDL_RenderDebugTextFormat(app->renderer, 2.0f*2, 115.0f*2, "%.0f", app->all_coffee.minuteur);       //timer
        render_basicUID(app);


    if (app->all_coffee.current_food_slot_texture != NULL)
    {
        if(!SDL_RenderTexture(app->renderer, app->all_coffee.current_food_slot_texture , NULL, &app->all_coffee.food_slot.rect)){
            SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
            app->running = false;}
    }
    
    


    if (app->all_coffee.object_in_hand.which != 0)
    {
        if(!SDL_RenderTexture(app->renderer, app->all_coffee.object_in_hand.texture , NULL, &app->all_coffee.object_in_hand.rect)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}
    }

    

    if (app->all_coffee.minuteur <= 0)
    {
       
        if(!SDL_RenderTexture(app->renderer, app->all_coffee.end_coffee_UID , NULL, &app->all_coffee.rect_end_coffee_UID)){
        SDL_Log("in coffee_Render(), SDL_RenderTexture: %s", SDL_GetError());
        app->running = false;}     //show end coffee UID
    }
   
    
    SDL_RenderPresent(app->renderer);
}

void coffee_update(App *app){
    switch (app->current_button_action)
    {
    case 10:  //blueberrycake
        app->all_coffee.object_in_hand.texture = app->all_coffee.blueberry_cake.texture;
        app ->all_coffee.object_in_hand.rect = app->all_coffee.blueberry_cake.rect;
        app->all_coffee.object_in_hand.which  = 10;
        break;
    case 11:  //strawberrycake
        app->all_coffee.object_in_hand.texture = app->all_coffee.strawberry_cake.texture;
        app ->all_coffee.object_in_hand.rect = app->all_coffee.strawberry_cake.rect;
        app->all_coffee.object_in_hand.which  = 11;
        break;
    case 12:  //raspberrycake
        app->all_coffee.object_in_hand.texture = app->all_coffee.raspberry_cake.texture;
        app ->all_coffee.object_in_hand.rect = app->all_coffee.raspberry_cake.rect;
        app->all_coffee.object_in_hand.which  = 12;
        break; 

    case 13:  //food slot
        app->all_coffee.current_food_slot_texture = app->all_coffee.object_in_hand.texture;
        app->all_coffee.object_in_hand.which  = 0;
        
        break; 
    default:
        break;
    }
    
    app->all_coffee.object_in_hand.rect.x = app->mouse.x    -   app->all_coffee.object_in_hand.rect.w/2;
    app->all_coffee.object_in_hand.rect.y = app->mouse.y    -   app->all_coffee.object_in_hand.rect.h/2;
}

void coffeeDestroy(App *app){
    SDL_DestroyTexture(app->all_coffee.bg);
    SDL_DestroyTexture(app->all_coffee.table);
    SDL_DestroyTexture(app->all_coffee.cake_oven);
    SDL_DestroyTexture(app->all_coffee.tableau);
    SDL_DestroyTexture(app->all_coffee.blueberry_cake.texture);
    SDL_DestroyTexture(app->all_coffee.raspberry_cake.texture);
    SDL_DestroyTexture(app->all_coffee.strawberry_cake.texture);
    SDL_DestroyTexture(app->all_coffee.food_slot.texture[0]);

    SDL_Log("[DEBUG] destroy coffee texture");
}

void coffeeKeyHandle(App *app, SDL_Event *event){
    switch (event->key.scancode)
    {

    case SDL_SCANCODE_RETURN:
        SDL_Log("sending order !");
        break;
    
    default:
        break;
    }
}