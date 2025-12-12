#pragma once

#include "globals.h"
#include <stdlib.h>
#include <stdio.h>

// --- Map color configuration ---
// Change these arrays to adapt which RGB values in the source PNG count as walls/visible walls, food, etc.
static const int V_R_OPTS[] = {24, 158};
static const int V_G_OPTS[] = {29, 66};
static const int V_B_OPTS[] = {215, 137};

static const int W_R_OPTS[] = {24, 91, 90};
static const int W_G_OPTS[] = {29, 238, 30};
static const int W_B_OPTS[] = {215, 5};

static const int FOOD_RGB[] = {155, 151, 0};
static const int POWERUP_RGB[] = {235, 22, 18};
static const int GHOST_START_RGB[] = {146, 30, 64};
static const int GHOST_WALL_RGB[] = {183, 144, 156};

static bool colorInOptions(unsigned char value, const int *opts, int optCount)
{
    for (int i = 0; i < optCount; i++) if (value == (unsigned char)opts[i]) return true;
    return false;
}

static bool pixelMatchesSets(Color pix, const int *rOpts, int rCount, const int *gOpts, int gCount, const int *bOpts, int bCount)
{
    return colorInOptions(pix.r, rOpts, rCount) && colorInOptions(pix.g, gOpts, gCount) && colorInOptions(pix.b, bOpts, bCount);
}

int getWallPositions();
int getVisibleWallPositions();
int getFoodPositions();
void getGhostStartPositions();
int getPowerUpPositions();

int loadMap()
{
    map = LoadImage("../assets/maps/map4-8.png");
    windowWidth = map.width;
    windowHeight = map.height;
    pixels = LoadImageColors(map);

    wallsX = (int*)malloc(map.width * map.height * sizeof (int));
    wallsY = (int*)malloc(map.width * map.height * sizeof (int));

    visibleWallsX = (int*)malloc(map.width * map.height * sizeof (int));
    visibleWallsY = (int*)malloc(map.width * map.height * sizeof (int));

    foodsX = (int*)malloc(map.width * map.height * sizeof (int));
    foodsY = (int*)malloc(map.width * map.height * sizeof (int));
    showFood = (bool*)malloc(map.width * map.height * sizeof (bool));
    
    powerUpX = (int*)malloc(map.width * map.height * sizeof (int));
    powerUpY = (int*)malloc(map.width * map.height * sizeof (int));
    showPowerUp = (bool*)malloc(map.width * map.height * sizeof (bool));

    ghostStartX = (int*)malloc(sizeof(int) * 4);
    ghostStartY = (int*)malloc(sizeof(int) * 4);

    int counter = getWallPositions();
    sizeOfFoodArray = getFoodPositions();
    sizeOfVisibleWallArray = getVisibleWallPositions();
    numPowerups = getPowerUpPositions();
    getGhostStartPositions();
    return counter;
};

int getVisibleWallPositions()
{
    int counter = 0;
    for(int i = 0; i < map.height; i++)
    {
        for(int j = 0; j < map.width; j++)
        {
            Color pix = pixels[(i*map.width) + j];
            if (pixelMatchesSets(pix, V_R_OPTS, sizeof(V_R_OPTS)/sizeof(V_R_OPTS[0]), V_G_OPTS, sizeof(V_G_OPTS)/sizeof(V_G_OPTS[0]), V_B_OPTS, sizeof(V_B_OPTS)/sizeof(V_B_OPTS[0])))
            {
                visibleWallsX[counter] = j;
                visibleWallsY[counter] = i;
                counter++;
            }
        }
    }
    visibleWallsX = (int *)realloc(visibleWallsX, sizeof(int) * counter);
    visibleWallsY = (int *)realloc(visibleWallsY, sizeof(int) * counter);

    return counter;
}

int getWallPositions()
{
    int counter = 0;
    int skip = pacWideRight.width;
    int skip2 = pacWideRight.width / 2;
    int skip4 = pacWideRight.width / 4;
    int skip8 = pacWideRight.width / 8;
    int skip12 = pacWideRight.width / 12;

    for(int i = 0; i < map.height; i++)
    {
        for(int j = 0; j < map.width; j++)
        {
            // vertical optimisation: keep the original heuristic but operate on the blue channel options
            Color pixUp = pixels[((i+1)*map.width) + j];
            Color pixDown = pixels[((i-1)*map.width) + j];
            if (colorInOptions(pixUp.b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0])) && colorInOptions(pixDown.b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0])))
                if(i%2 == 0 || i%3 == 0 || i%5 == 0 || i%7 == 0 || i%11 == 0 || i%13 == 0 || i%17 == 0 || i%19 == 0 || i%23 == 0 || i%29 == 0)
                    continue;

            // detect walls using the configurable component sets
            Color pix = pixels[(i*map.width) + j];
            if (pixelMatchesSets(pix, W_R_OPTS, sizeof(W_R_OPTS)/sizeof(W_R_OPTS[0]), W_G_OPTS, sizeof(W_G_OPTS)/sizeof(W_G_OPTS[0]), W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0])))
            {
                // Add wall to wall array
                wallsX[counter] = j;
                wallsY[counter] = i;
                counter++;

                // horizontal optimisation: look ahead using the blue-channel options
                if (colorInOptions(pixels[(i*map.width) + j + skip].b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0]))) j += skip - 1;
                else if (colorInOptions(pixels[(i*map.width) + j + skip2].b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0]))) j += skip2 - 1;
                else if (colorInOptions(pixels[(i*map.width) + j + skip4].b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0]))) j += skip4 - 1;
                else if (colorInOptions(pixels[(i*map.width) + j + skip8].b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0]))) j += skip8 - 1;
                else if (colorInOptions(pixels[(i*map.width) + j + skip12].b, W_B_OPTS, sizeof(W_B_OPTS)/sizeof(W_B_OPTS[0]))) j += skip12 - 1;
            }
        }
    }
    wallsX = (int *)realloc(wallsX, sizeof(int) * counter);
    wallsY = (int *)realloc(wallsY, sizeof(int) * counter);

    return counter;
}

void getGhostStartPositions()
{
    int counter = 0;
    bool foundWall = false;

    for(int i = 0; i < map.height; i++)
    {
        for(int j = 0; j < map.width; j++)
        {
            //ghosts
            if(pixels[(i*map.width) + j].r == 146)
            {
                if(pixels[(i*map.width) + j].g == 30)
                {
                    if(pixels[(i*map.width) + j].b == 64)
                    {
                        ghostStartX[counter] = j;
                        ghostStartY[counter] = i;
                        counter++;
                    }
                }
            }
            //ghostWalls
            if(pixels[(i*map.width) + j].r == 183 && foundWall == false)
            {
                if(pixels[(i*map.width) + j].g == 144)
                {
                    if(pixels[(i*map.width) + j].b == 156)
                    {
                        ghostWallX = j;
                        ghostWallY = i;
                        foundWall = true;
                    }
                }
            }
        }
    }
}

int getFoodPositions()
{
    int counter = 0;

    for(int i = 0; i < map.height; i++)
    {
        for(int j = 0; j < map.width; j++)
        {
            if(pixels[(i*map.width) + j].r == 155)
            {
                if(pixels[(i*map.width) + j].g == 151)
                {
                    if(pixels[(i*map.width) + j].b == 0)
                    {
                        foodsX[counter] = j;
                        foodsY[counter] = i;
                        showFood[counter] = true;
                        counter++;

                        j+=4;
                    }
                }
            }
        }
        i+=3;
    }
    foodsX = (int *)realloc(foodsX, sizeof(int) * counter);
    foodsY = (int *)realloc(foodsY, sizeof(int) * counter);
    showFood = (bool *)realloc(showFood, sizeof(bool) * counter);

    return counter;
};

int getPowerUpPositions()
{
    int counter = 0;

    for(int i = 0; i < map.height; i++)
    {
        for(int j = 0; j < map.width; j++)
        {
            if(pixels[(i*map.width) + j].r == 235)
            {
                if(pixels[(i*map.width) + j].g == 22)
                {
                    if(pixels[(i*map.width) + j].b == 18)
                    {
                        powerUpX[counter] = j;
                        powerUpY[counter] = i;
                        showPowerUp[counter] = true;
                        counter++;

                        j+=4;
                    }
                }
            }
        }
        i+=3;
    }
    powerUpX = (int *)realloc(powerUpX, sizeof(int) * counter);
    powerUpY = (int *)realloc(powerUpY, sizeof(int) * counter);
    showPowerUp = (bool *)realloc(showPowerUp, sizeof(bool) * counter);

    return counter;
};