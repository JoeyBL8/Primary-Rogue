#ifndef GAME_CORE_H
#define GAME_CORE_H

#include "raylib.h"

#include <stdlib.h>
#include <time.h>
#include <stdio.h>

// -- UI Elements -- //

#define MENU_BUTTON_COUNT 4

typedef struct Buttton {
  Vector2 position;
  Vector2 size;
  const char *text;
  bool selected;
} Button;

typedef struct Menu {
  Button buttons[MENU_BUTTON_COUNT];
  unsigned int selectedButton;
} Menu;

// -- Game Constants -- //

// Game enums

enum GameState {
  GAMESTATE_MENU,
  GAMESTATE_STARTED,
  GAMESTATE_PAUSED,
  GAMESTATE_FINISHED,
};

enum Difficulty {
  DIFFICULTY_EASY,
  DIFFICULTY_MEDIUM,
  DIFFICULTY_HARD,
};

enum PlaythroughState {
  PLAYTHROUGH_STATE_LOBBY,
  PLAYTHROUGH_STATE_ROUND,
};

// World rules
#define MAX_WORLD_SIZE 1024
#define MAX_WORLD_ELEMENTS 10000
#define MAX_ENTITY_COUNT 1024

// Player rules
#define MAX_LOCKER_COUNT 28
#define MAX_PLAYER_INVENTORY 36
#define PLAYER_ENTITY_INDEX 1

// -- Game Items -- //

typedef struct Item {
  int amount;
} Item;

typedef struct FixedWorldElement {
  Vector2 location;
  Vector2 size;
  Color color;
} FixedWorldElement;

typedef struct Player {
  Item inventory[MAX_PLAYER_INVENTORY];
  Vector2 *entity;
} Player;

typedef struct World {
  Vector2 entities[MAX_ENTITY_COUNT];
  FixedWorldElement worldElements[MAX_WORLD_ELEMENTS];
  Vector2 bounds;
  Rectangle viewPort;
} World;

typedef struct Playthrough {
  int lives;
  int maxLives;
  enum PlaythroughState state;
  World world;
  Player player;
  Item locker[MAX_LOCKER_COUNT];
} Playthrough;

typedef struct Game {
  enum GameState state;
  enum Difficulty difficulty;
  Playthrough playthrough;
  Menu menu;
  bool requestExit;
} Game;

// -- Drawing Constants -- //

#define ENTITY_WIDTH 32

// -- init methods -- //

void setupGame(void);
void updateAndDraw(void);

#endif