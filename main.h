#ifndef MAIN_H
#define MAIN_H

#include <SDL3/SDL.h>


typedef struct {
    int ax;
    int ay;

    int bx;
    int by;
}Hitbox;

typedef struct{
    float x;
    float y;
}Pos;


typedef struct {
    SDL_Texture *ciel;
    SDL_Texture *bg_3;
    SDL_Texture *bg_2;
    SDL_Texture *bg_1;
    SDL_Texture *sol;
    SDL_Texture *forground;

    Hitbox sol_hitbox;

    SDL_FRect rect_sol;
    SDL_FRect rect_ciel;
    SDL_FRect rect_bg1;
    SDL_FRect rect_bg2;
    SDL_FRect rect_bg3;
    SDL_FRect rect_forground;

    

}Background;

 
typedef struct{
    
    SDL_Texture *idle[4];
    SDL_Texture *walk[8];
    SDL_Texture *sprint[11];
    SDL_Texture *jump[4];
    SDL_Texture *dash;
    SDL_Texture *fall[2];
    SDL_Texture *attack1[5];
    SDL_Texture *noAttack[2];
    
}Sprite_texture;


typedef struct {
    int blocked_left;
    int blocked_right;
    int onObject;

    bool isJumping;
    bool isFalling;
    bool isWalking;
    bool isAttacking;
    bool isSprinting;

    int state;  //0 = idle; 1 = walk; 2-4 = jump/fall; 5 = attack
}All_state;

typedef struct{
    SDL_Texture *texture[2];
    SDL_FRect rect;
    Hitbox hitbox;
}Button;

typedef struct{
    SDL_Texture *nemesis;

    Button achiv;
    Button setting;
    Button sound;
    Button quit;
    Button play;


    SDL_Texture *bg;

    SDL_FRect rect_nemesis;

    SDL_FRect rect_bg;

}Menu_texture;





typedef struct{
    Pos pos;
    SDL_FRect rect;
    Hitbox hitbox;
    SDL_Texture *texture;

}Interactiv_Object;

typedef struct{
    SDL_Texture *texture;
    int which;
    SDL_FRect rect;
}Object_In_Hand;

typedef struct{
    int money;
    int sanity;
    int energy;
}Player;

typedef struct{
    int which;
    Button food_slot;
    Interactiv_Object object;
}Food_Slot;

typedef struct{
    SDL_Texture *end_coffee_UID;
    SDL_FRect rect_end_coffee_UID;

    float minuteur;
    SDL_FRect coffee_rect;

    SDL_Texture *bg;
    SDL_Texture *tableau;
    SDL_Texture *table;
    
    Food_Slot food_slot[3];

    char *orders[10];
    

    
    SDL_Texture *cake_oven;
    Interactiv_Object blueberry_cake;
    Interactiv_Object strawberry_cake;
    Interactiv_Object raspberry_cake;

    Object_In_Hand object_in_hand;


    int num_sold;
}Coffee;


typedef struct{
    Pos pos;
}Camera;

typedef struct{
    float x;
    float y;
}Mouse;


typedef struct{
    
    Sprite_texture textures;
    SDL_Texture *texture_actuel;
    int heading;

    Uint64 vitesseX;
    float vitesseY;
    SDL_FRect rect;
    Pos pos;
    Hitbox hitbox;

    All_state all_state;

}Sprite;

typedef struct {
    SDL_FRect rect;
    Pos pos;
    SDL_Texture *texture;
    Hitbox hitbox;
    char* path;
    bool onObject;
    
}Objet;

typedef struct {
    bool running;
    bool fullscreen;
    bool paused;

    float moyenne_FPS;
    Uint32 nombreFrames;
    Uint64 debutMoyenne;
    

    Interactiv_Object cafee;
    Coffee all_coffee;


    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_FRect window_rect;

    Background background;
    Sprite mizuki;
    Menu_texture menu;

    Camera camera;
    Mouse mouse;

    int current_scene;  //0 = menu; 1 = game; 2 = cafee;
    int current_button;
    int current_button_action;
    int current_interactiv; //1-19 == ville || 20-29 == cafee

    Objet allObjets[100];
    int nbrObjet;

    Player player;

    

    Uint64 lastTime;
}App;

void keyHandle(SDL_Event *event, App *app);
void Render_game(App *app, float deltaTime);
void Update_game (App *app, float deltaTime);

void create_object(App *app, int h, int w, int x, int y, char* path);
SDL_Texture* create_texture(App *app, char *path);
SDL_Texture* create_texturePNG(App *app, char *path);

float gestionTemp(App *app);
void animation(App *app, float deltaTime);

bool checkCollisionX(App *app, int i);
void checkCollisionY(App *app, int i);
int checkCollisionInteractiv(App *app);

void hitboxRefrech(App *app);
void saut(App *app);
void fall(App *app, float deltaTime);

void background_animation(App *app);
void camera_animation(App *app);

void Menu_uid(App *app);
int button_check(App *app, SDL_Event *event);


int coffee_init(App* app);
int coffee_main(App* app, float deltaTime);
void coffee_render(App *app);
void coffee_update(App *app);
void coffeeDestroy(App *app);
void coffeeKeyHandle(App *app, SDL_Event *event);

void render_basicUID(App *app); //render les level, money etc


#endif