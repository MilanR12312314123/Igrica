#include "raylib.h"
#include "WateringCan.h"


int grassx = 30;
int grassy = 30;
float velicinatrave = 0.1f;

Texture2D Grass;
Texture2D *GrassPtr;
Texture2D Dirt;
Texture2D *DirtPtr;
Texture2D PlantedDirt;
Texture2D *PlantedDirtPtr;
Texture2D Wateredplant;
Texture2D *WateredplantPtr;
Texture2D Path;
Texture2D *PathPtr;
Texture2D fullgrown;
Texture2D *fullgrownPtr;


int map[20][20];

void initmap(int m[20][20]) {
    for (int i = 0; i < 20; i++){
        for (int k  = 0; k < 20; k++){
            m[i][k] = 1;
        }
    }
}

void drawmap() {
    for (int n = 0; n < 20; n++){
        for (int p = 0; p < 20; p++){
            if (map[n][p] == 1){
                DrawTextureEx(*GrassPtr,(Vector2){n * grassx, p * grassy},0.0f,velicinatrave,WHITE);
            }
            if (map [n][p] == 0) {
                DrawTextureEx(*DirtPtr,(Vector2){n * grassx, p * grassy}, 0.0f, 0.15f, WHITE);
            }
            if (map [n][p]== 2){
                DrawTextureEx(*PlantedDirtPtr,(Vector2){n *grassx,  p* grassy}, 0.0f, 0.15f, WHITE);
            }
            if (map [n][p] == 3){
                DrawTextureEx(*WateredplantPtr,(Vector2){n * grassx, p * grassy}, 1.0f, 0.049f, WHITE);
            }
             if (map [n][p] == 4){
                DrawTextureEx(*PathPtr, (Vector2){n * grassx, p * grassy}, 1.0f, 0.1f, WHITE);
        }
            if (map[n][p] == 5){
                DrawTextureEx(*fullgrownPtr, (Vector2){n * grassx, p * grassy}, 1.0f, 0.5f,WHITE);
            }
    }
}
}

int main() {
    InitWindow(600, 600, "Igrica");
    SetTargetFPS(60);
    InitWateringCanTextures();
    Path = LoadTexture("path.png");
    PathPtr = &Path;
    Grass = LoadTexture("Grass.png");
    GrassPtr = &Grass;
    fullgrownPtr = &fullgrown;

    PlantedDirt = LoadTexture("dirt_planted_resized.png");
    PlantedDirtPtr = &PlantedDirt;

    Dirt = LoadTexture("Dirt.png");
    DirtPtr = &Dirt;

    initmap(map);
    Wateredplant = LoadTexture("wateredplant.png");
    WateredplantPtr = &Wateredplant;
    Texture2D WateringCan = LoadTexture("zaboraviosamkakosezove.png");
    Texture2D BoyF = LoadTexture("BoyF.png");
    Texture2D BoyL = LoadTexture("BoyL.png");
    Texture2D BoyR = LoadTexture("BoyR.png");
    Texture2D BoyB = LoadTexture("BoyB.png");
    Texture2D Seed = LoadTexture("seeds.png");
    Texture2D invslot = LoadTexture("slot.png");
    Texture2D hoe = LoadTexture("hoe.png");

    bool seedinhand = false;
    float size = 0.15f;
    Texture2D current = BoyF;
    double x, y;
    x = 350;
    y = 350;
    bool hoeinhand = false;
    bool dirtplaced = false;
    int seedcount = 16;
    double velocity = 5;
    int dirtplacedx = 0;
    int dirtplacedy = 0;
    bool seedplaced = false;
    int pathplacedx = 0;
    int pathplacedy = 0;

    int seedplacedx = 0;
    int seedplacedy = 0;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);


        drawmap();

        int mousex = GetMouseX();
        int mousey = GetMouseY();

        // Draw player character
        DrawTextureEx(current, (Vector2){x, y}, 0.0f, size, WHITE);

        // Draw inventory
        DrawTextureEx(invslot, (Vector2){280, 555}, 0.0f, 1.7f, WHITE);
        DrawTextureEx(invslot, (Vector2){320, 555}, 0.0f, 1.7f, WHITE);
        DrawTextureEx(hoe, (Vector2){285, 565}, 0.0f, 0.13f, WHITE);
        DrawTextureEx(Seed, (Vector2){325, 565}, 0.0f, 0.1f, WHITE);
        DrawText(TextFormat("%d", seedcount), 345, 570, 15, WHITE);
        DrawWateringCanSlot();
        // Player movement
        if (IsKeyDown(KEY_W)){
            size = 0.04f;
            current = BoyB;
            y -= velocity;
        }
        if (IsKeyDown(KEY_S)){
            size = 0.15f;
            current = BoyF;
            y += velocity;
        }
        if (IsKeyDown(KEY_A)){
            size = 0.15f;
            current = BoyL;
            x -= velocity;
        }
        if (IsKeyDown(KEY_D)){
            size = 0.15f;
            current = BoyR;
            x += velocity;
        }

        // Hoe mechanics
        if (IsKeyDown(KEY_ONE)){
            HideCursor();
            DrawTextureEx(hoe, (Vector2){mousex, mousey}, 0.0f, 0.15f, WHITE);
            hoeinhand = true;
            seedinhand = false;
        }
        else {
            hoeinhand = false;
        }


        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && hoeinhand == true){

            dirtplacedx = mousex / grassx;
            dirtplacedy = mousey / grassy;

            if (dirtplacedx >= 0 && dirtplacedx < 20 && dirtplacedy >= 0 && dirtplacedy < 20) {

                if (map[dirtplacedx][dirtplacedy] == 1) {
                    map[dirtplacedx][dirtplacedy] = 0;
                    dirtplaced = true;
                }
            }
        }

        // Seed mechanics
        if (IsKeyDown(KEY_TWO)){
            HideCursor();
            DrawTextureEx(Seed, (Vector2){mousex, mousey}, 0.0f, 0.15f, WHITE);
            seedinhand = true;
            hoeinhand = false;
        }
        else if (!IsKeyDown(KEY_ONE) && !IsKeyDown(KEY_TWO)){
            ShowCursor();
        }


        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && seedinhand == true && seedcount > 0){

            seedplacedx = mousex / grassx;
            seedplacedy = mousey / grassy;


            if (seedplacedx >= 0 && seedplacedx < 20 && seedplacedy >= 0 && seedplacedy < 20) {

                if (map[seedplacedx][seedplacedy] == 0) {
                    map[seedplacedx][seedplacedy] = 2;
                    seedplaced = true;
                    seedcount--;
                }
            }
        }
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT) && hoeinhand == true){
            seedplacedx = mousex / grassx;
            seedplacedy = mousey / grassy;



            map[seedplacedx][seedplacedy] = 4;
        }

        if (HandleWateringCanInput()) {
            seedinhand = false;
            hoeinhand = false;
        }
        UpdateWateringCanState(seedinhand, hoeinhand);
         DrawWateringCanInHand(mousex, mousey);
         if (TryWaterPlant(mousex, mousey, grassx, grassy, map)) {
            GrowingCrop();
        }
        if (x < 0) x = 0;
        if (x > 600 - 30) x = 600 - 30;
        if (y < 0) y = 0;
        if (y > 600 - 30) y = 600 - 30;

        EndDrawing();
    }

    UnloadWateringCanTextures();
    UnloadTexture(Grass);
    UnloadTexture(Dirt);
    UnloadTexture(PlantedDirt);
    UnloadTexture(BoyF);
    UnloadTexture(BoyL);
    UnloadTexture(BoyR);
    UnloadTexture(BoyB);
    UnloadTexture(Seed);
    UnloadTexture(invslot);
    UnloadTexture(hoe);
    UnloadWateringCanTextures();
    CloseWindow();
    return 0;
}
