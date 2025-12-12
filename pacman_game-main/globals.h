#pragma once

#include <raylib.h>

enum eDirection{LEFT,RIGHT,UP,DOWN,STOP};
enum eDirection dir;
enum eDirection eyesDir;
// Window
int windowWidth = 700;
int windowHeight = 700;

// --- Audio ---
Music start;
Sound credit;
Sound munch1;
Sound munch2;

Music siren1;
Music siren2;
Sound siren3;
Sound siren4;
Sound siren5;

// --- Pacman sprites / animations ---
Texture2D pacWide;
Texture2D pacNarrow;

Texture2D pacWideUp;
Texture2D pacNarrowUp;
Texture2D pacWideDown;
Texture2D pacNarrowDown;
Texture2D pacWideLeft;
Texture2D pacNarrowLeft;
Texture2D pacWideRight;
Texture2D pacNarrowRight;
Texture2D pacClosed;

// death animation frames
Texture2D pacDeath1;
Texture2D pacDeath2;
Texture2D pacDeath3;
Texture2D pacDeath4;
Texture2D pacDeath5;
Texture2D pacDeath6;
Texture2D pacDeath7;
Texture2D pacDeath8;
Texture2D pacDeath9;
Texture2D pacDeath10;
Texture2D pacDeath11;

// --- Ghost textures ---
// blinky
Texture2D blinkyL1;
Texture2D blinkyL2;
Texture2D blinkyR1;
Texture2D blinkyR2;
Texture2D blinkyU1;
Texture2D blinkyU2;
Texture2D blinkyD1;
Texture2D blinkyD2;

// clyde
Texture2D clydeL1;
Texture2D clydeL2;
Texture2D clydeR1;
Texture2D clydeR2;
Texture2D clydeU1;
Texture2D clydeU2;
Texture2D clydeD1;
Texture2D clydeD2;

// inky
Texture2D inkyL1;
Texture2D inkyL2;
Texture2D inkyR1;
Texture2D inkyR2;
Texture2D inkyU1;
Texture2D inkyU2;
Texture2D inkyD1;
Texture2D inkyD2;

// pinky
Texture2D pinkyL1;
Texture2D pinkyL2;
Texture2D pinkyR1;
Texture2D pinkyR2;
Texture2D pinkyU1;
Texture2D pinkyU2;
Texture2D pinkyD1;
Texture2D pinkyD2;

// vulnerable / eaten sprites
Texture2D blueGhost1;
Texture2D blueGhost2;
Texture2D whiteGhost1;
Texture2D whiteGhost2;

// UI / misc textures
Texture2D powerup;
Texture2D heart;
Texture2D font200;

Texture2D eyesLeft;
Texture2D eyesRight;
Texture2D eyesUp;
Texture2D eyesDown;

// --- Gameplay flags / state ---
bool updateAiMovement = true;
bool allowUserInput = true;
bool showedPoints = false;

// Animation frame counters for ghosts
int blinkyFrameCounter = 0;
int clydeFrameCounter = 0;
int inkyFrameCounter = 0;
int pinkyFrameCounter = 0;

// Global frame counter
long long int frame = 0;

// Menu / game state
bool paused = false;
bool startMenu = true;
bool playStartScene = false;

// Pacman animation control
bool drawPac = true;
int animCounter = 0;
const int animMax = 4;
bool drawWide = true;
bool drawNarrow = false;
bool drawClosed = false;
bool drawNarrow2 = false;

// Pacman death animation
int deathFrameCounter = 0;
const int deathAnimMax = 8;
bool dead = false;

// --- Map / level data ---
Image map;
Color* pixels;
int* wallsX;
int* wallsY;
int* visibleWallsX;
int* visibleWallsY;
int* foodsX;
int* foodsY;
bool* showFood;
int* powerUpX;
int* powerUpY;
bool* showPowerUp;

// Pac position (initial values preserved)
int pacX = 65;
int pacY = 13;

// Sizes and counters
int sizeOfFoodArray;
int sizeOfWallArray;
int sizeOfVisibleWallArray;
int numPowerups = 0;
int score = 0;
int highScore = 0;

int pacWidth = 31;
int pacHeight = 31;

// Ghost spawn positions (arrays)
int* ghostStartX;
int* ghostStartY;

// Individual ghost positions and dimensions
int blinkyX;
int blinkyY;
int blinkyWidth = 30;
int blinkyHeight = 30;

int clydeX;
int clydeY;
int clydeWidth = 30;
int clydeHeight = 30;

int inkyX;
int inkyY;
int inkyWidth = 30;
int inkyHeight = 30;

int pinkyX;
int pinkyY;
int pinkyWidth = 30;
int pinkyHeight = 30;

// Ghost movement directions
enum eDirection blinkyDir;
enum eDirection clydeDir;
enum eDirection inkyDir;
enum eDirection pinkyDir;

// Which ghosts are currently visible
bool showBlinky = true;
bool showClyde = true;
bool showInky = true;
bool showPinky = true;

// Ghost spawn wait timers (initial values preserved)
int blinkyWait = 100;
int clydeWait = 800;
int inkyWait = 400;
int pinkyWait = 1200;

int blinkyTimeInSpawn;
int clydeTimeInSpawn;
int inkyTimeInSpawn;
int pinkyTimeInSpawn;

int maxTimeInSpawn = 250;

// Ghost internal state
bool blinkyCrossedWall = false;
bool clydeCrossedWall = false;
bool inkyCrossedWall = false;
bool pinkyCrossedWall = false;

bool blinkyDead = false;
bool clydeDead = false;
bool inkyDead = false;
bool pinkyDead = false;

int ghostWallX;
int ghostWallY;

// --- Power-up state ---
bool poweredUp = false;
int poweredUpDuration = 0;
int poweredUpMaxDuration = 350;

// Lives and collision flag
int lives = 3;
bool collided = false;
