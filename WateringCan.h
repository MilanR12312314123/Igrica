#ifndef WATERINGCAN_H_INCLUDED
#define WATERINGCAN_H_INCLUDED

#include "raylib.h"

extern Texture2D WateringCanTex;
extern Texture2D invslotTex;
extern bool wateringCanInHand;
extern bool isWateringCanSelected;


void InitWateringCanTextures();


void DrawWateringCanSlot();
void DrawWateringCanInHand(int mousex, int mousey);
void GrowingCrop();

bool HandleWateringCanInput();
void UpdateWateringCanState(bool& seedinhand, bool& hoeinhand);
bool TryWaterPlant(int mousex, int mousey, int grassx, int grassy, int map[20][20]);


void UnloadWateringCanTextures();

#endif
