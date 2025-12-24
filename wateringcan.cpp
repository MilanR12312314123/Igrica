#include "WateringCan.h"

Texture2D WateringCanTex;
Texture2D invslotTex;

bool wateringCanInHand = false;
bool isWateringCanSelected = false;
double startingtime = GetTime();
double growthtime;
double endingtime;

void InitWateringCanTextures() {
    WateringCanTex = LoadTexture("zaboraviosamkakosezove.png");
    invslotTex = LoadTexture("slot.png");
    Texture2D fullgrown = LoadTexture("fullgrown.png");
}


void DrawWateringCanSlot() {
    DrawTextureEx(invslotTex, (Vector2){362, 555}, 0.0f, 1.7f, WHITE);
    DrawTextureEx(WateringCanTex, (Vector2){362, 560}, 0.0f, 0.13f, WHITE);
}


void DrawWateringCanInHand(int mousex, int mousey) {
    if (wateringCanInHand) {
        DrawTextureEx(WateringCanTex, (Vector2){mousex, mousey}, 0.0f, 0.13f, WHITE);
    }
}


bool HandleWateringCanInput() {
    if (IsKeyDown(KEY_THREE)) {
        HideCursor();
        wateringCanInHand = true;
        isWateringCanSelected = true;
        return true;
    }
    return false;
}


void UpdateWateringCanState(bool& seedinhand, bool& hoeinhand) {
    if (isWateringCanSelected && !IsKeyDown(KEY_THREE)) {
        wateringCanInHand = false;
        isWateringCanSelected = false;
        seedinhand = false;
        hoeinhand = false;
    }
}
void GrowingCrop(){






}

bool TryWaterPlant(int mousex, int mousey, int grassx, int grassy, int map[20][20]) {
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && wateringCanInHand) {
        int plantX = mousex / grassx;
        int plantY = mousey / grassy;

        if (plantX >= 0 && plantX < 20 && plantY >= 0 && plantY < 20) {
            if (map[plantX][plantY] == 2) {
                map[plantX][plantY] = 3;
                return true;
            }
        }
    }
    return false;
}


void UnloadWateringCanTextures() {
    UnloadTexture(WateringCanTex);
    UnloadTexture(invslotTex);
}
