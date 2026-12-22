#include "raylib.h"
const int MAX_BULLETS = 10;
const int screenWidth = 800;
const int screenHeight = 600;
float chrono = 0.5f;
int Score = 0;
bool SensAlien = true;
int totalAliens = 55;
int aliensRestant = totalAliens;
const int ALIEN_ROWS = 5;
const int ALIEN_COLS = 11;
float fleetStepTimer = 0.0f;
bool collision ;
bool Victoire = false ;
bool Defaite = false ;


struct Vaisseau{
    float x,y;
    float Vitesse;
    float hauteur, largeur;

};

struct Bullet{
    bool actif;
    const float vitesse = 300;
    const float hauteur = 20;
    const float largeur = 7;
    float x,y;
};

struct Alien{
    bool actif;
    float x,y;
    const float hauteur = 20;
    const float largeur = 40;
    Color color;
};



void UpdatePlayer(Vaisseau& player, Bullet bullets[], float dt, Sound fxLaser){
    chrono = chrono + dt;

    if ((IsKeyDown(KEY_LEFT) == true || IsKeyDown(KEY_A) == true) && player.x > 0) {
        player.x = player.x - (player.Vitesse * dt);
    }else if ((IsKeyDown(KEY_RIGHT) == true || IsKeyDown(KEY_D) == true)&& player.x < screenWidth-player.largeur ) {
        player.x = player.x + (player.Vitesse * dt);
    };

    for (int i = 0 ; i < MAX_BULLETS; i++) {
        if (bullets[i].actif == true){
            bullets[i].y = bullets[i].y - (bullets[i].vitesse * dt);
            if (bullets[i].y < 0 ){
                bullets[i].actif = false;
            };
        };
    };

    if (IsKeyDown(KEY_SPACE) == true && chrono >= 0.5f){
        
        for (int i = 0 ; i < MAX_BULLETS; i++) {
            if (bullets[i].actif == false){
                bullets[i].y = player.y - player.hauteur;
                bullets[i].x = player.x + player.largeur/2;
                PlaySound(fxLaser);
                bullets[i].actif = true;
                chrono = 0.0f;
                break;
            };
        };
    };
};

void UpdateAliens(Alien aliens[],Vaisseau& player, float dt, Bullet bullets[], Sound fxStep, Sound fxDeath, Sound fxWin, Sound fxLose){
    fleetStepTimer += dt;

    float interval = 0.05f + 0.45f * ((float)aliensRestant / (float)totalAliens);

    if (fleetStepTimer >= interval){
        bool bordTouche = false;
        PlaySound(fxStep);

        for (int i=0;i < totalAliens ;i++){
            if (aliens[i].actif == true) {
                if (aliens[i].x == 0 || aliens[i].x + aliens[i].largeur >= screenWidth){
                    bordTouche = true;
                    break;
                };
            };
        };
        if (bordTouche == true){
            SensAlien = !SensAlien;
            for (int i = 0; i < totalAliens; i++) {
                aliens[i].y += 18; 
                
                if (SensAlien == true) aliens[i].x += 10;
                else aliens[i].x -= 10;
            }
        }else {
            if (SensAlien == true){
                for (int i=0;i < totalAliens ;i++){

                    aliens[i].x += 10;
                }
            }else if (SensAlien == false){
                for (int i=0;i < totalAliens ;i++){
                    aliens[i].x -= 10;
                }
            }
            fleetStepTimer = 0.0f;
        }
        
    }
    for (int i=0 ; i<totalAliens; i++){
        if (aliens[i].actif == true) {

            if (aliens[i].y >= player.y && Defaite == false){
                PlaySound(fxLose);
                Defaite = true;
            }
            
            for ( int n=0 ; n<MAX_BULLETS; n++){
                if (aliens[i].actif == true && bullets[n].actif == true) {

                    Rectangle boxBullet = {bullets[n].x , bullets[n].y , bullets[n].largeur , bullets[n].hauteur};
                    Rectangle boxAlien = {aliens[i].x , aliens[i].y , aliens[i].largeur , aliens[i].hauteur};

                    if(CheckCollisionRecs(boxAlien , boxBullet)){
                        bullets[n].actif=false;
                        aliens[i].actif=false;
                        PlaySound(fxDeath);
                        aliensRestant -= 1;
                        Score +=10;
                    };
                };
            };
        };
    };
    if (aliensRestant == 0 && Victoire == false){
        PlaySound(fxWin);
        Victoire = true ;
    };

};

int main() {

    InitWindow(screenWidth, screenHeight, "Space Invaders - TP1");
    InitAudioDevice();
    Sound fxLaser = LoadSound("assets/laser.wav");
    Sound fxDeath = LoadSound("assets/alienDeath.wav");
    Sound fxStep = LoadSound("assets/step.wav");
    Sound fxWin = LoadSound("assets/win.wav");
    Sound fxLose = LoadSound("assets/lose.wav");

    SetTargetFPS(60);

    Vaisseau player;
    player.largeur = 100;
    player.hauteur = 50;
    player.Vitesse = 250;
    player.x = 500 - player.largeur;
    player.y = 500;

    Bullet bullets[MAX_BULLETS];
    for (int i = 0; i < MAX_BULLETS; i++) {
        bullets[i].actif = false;
    }

    Alien aliens[totalAliens];
    for (int row = 0; row < ALIEN_ROWS; row++) {
        for (int col = 0; col < ALIEN_COLS; col++) {
            int index = row * ALIEN_COLS + col;
            
            aliens[index].actif = true;
            
            aliens[index].x = 130.0f + (50.0f * col);
            aliens[index].y = 50.0f + (30.0f * row);
            
            if (row == 0) aliens[index].color = GREEN;
            else if (row == 1) aliens[index].color = YELLOW;
            else if (row == 2) aliens[index].color = MAGENTA;
            else if (row == 3) aliens[index].color = BLACK;
            else aliens[index].color = GRAY;
        };
    };

    while (!WindowShouldClose()) {
        // --- UPDATE ---
        float dt = GetFrameTime();

        if (Victoire == false && Defaite == false) {
            UpdatePlayer(player, bullets, dt, fxLaser);
            UpdateAliens(aliens,player, dt, bullets, fxStep, fxDeath, fxWin, fxLose);
        }
        
        // --- DRAW ---
        BeginDrawing();
       
            ClearBackground(RAYWHITE);
            DrawRectangle(player.x, player.y, player.largeur, player.hauteur, RED);
            for (int i = 0 ; i < MAX_BULLETS; i++) {
                if (bullets[i].actif == true){
                    DrawRectangle(bullets[i].x, bullets[i].y, bullets[i].largeur, bullets[i].hauteur, ORANGE);
                };
            };
            for (int i = 0 ; i < 55; i++) {
                if (aliens[i].actif == true){
                    DrawRectangle(aliens[i].x, aliens[i].y, aliens[i].largeur, aliens[i].hauteur, aliens[i].color);
                };
            };
            DrawText(TextFormat("Aliens restants : %d/%d", aliensRestant, totalAliens), 20, 20, 20, DARKGRAY);
            DrawText(TextFormat("Score : %d", Score), 20, 50, 20, DARKGRAY);
            if (Defaite == true){
                DrawText(TextFormat("Défaite"), 280, 350, 60, DARKGRAY);
            }
            if (Victoire == true){
                DrawText(TextFormat("Victoire"), 280, 350, 60, DARKGRAY);
            }

        EndDrawing();
    }


    UnloadSound(fxLaser);
    UnloadSound(fxDeath);
    UnloadSound(fxStep);
    UnloadSound(fxWin);
    UnloadSound(fxLose);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}