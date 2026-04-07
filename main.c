#include "raylib.h"
#include "src/core.h"
#include "src/util.h"

#include <stdlib.h>
#include <time.h>
#include <stdio.h>

Game game = {
  state : GAMESTATE_MENU,
  difficulty : DIFFICULTY_EASY,
  requestExit : false,
  playthrough : {},
  menu : {
    selectedButton : 0,
    buttons : {
        {
          position : {x : 32, y : 32},
          size : {x : 240, y : 52},
          text : "Start Game!",
          selected : false,
        },
        {
          position : {x : 32, y : 100},
          size : {x : 240, y : 52},
          text : "Difficulty: Easy!",
          selected : false,
        },
        {
          position : {x : 32, y : 168},
          size : {x : 240, y : 52},
          text : "Exit",
          selected : false,
        },
        {
          position : {x : 32, y : 240},
          size : {x : 240, y : 52},
          text : "Full Screen",
          selected : false,
        },
    }
  }
};

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
void setupGame(void);
void updateAndDraw(void);
int main(void) {
  // Initialization
  //--------------------------------------------------------------------------------------
  const int screenWidth = 1800;
  const int screenHeight = 1080;

  InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

  setupGame();

  SetTargetFPS(60); // Set our game to run at 60 frames-per-second

  //--------------------------------------------------------------------------------------

  // Main game loop
  while (!game.requestExit) // Detect window close button or ESC key
  {
    if (WindowShouldClose()) {
      game.requestExit = true;
    }

    updateAndDraw();
  }

  // De-Initialization
  //--------------------------------------------------------------------------------------

  CloseWindow(); // Close window and OpenGL context
  //--------------------------------------------------------------------------------------

  return 0;
}

void updateGame(void);
void drawFrame(void);

void updateAndDraw(void) {
  updateGame();
  drawFrame();
}

void drawMenu(void);
void drawFinalScreen(void);
void drawPauseMenu(void);
void drawWorld(Playthrough* world);

void drawFrame(void) {
  BeginDrawing();

  ClearBackground(RAYWHITE);

  switch (game.state) {
  case GAMESTATE_MENU:
    drawMenu();
    break;
  case GAMESTATE_FINISHED:
    drawFinalScreen();
    break;
  case GAMESTATE_PAUSED:
    drawPauseMenu();
    break;
  case GAMESTATE_STARTED:
    drawWorld(&game.playthrough);
    break;
  }

  EndDrawing();
}

void updateMenu(void);
void updateFinalScreen(void);
void updatePauseMenu(void);
void updateWorld(void);

void updateGame(void) {
  switch (game.state) {
  case GAMESTATE_MENU:
    updateMenu();
    break;
  case GAMESTATE_FINISHED:
    updateFinalScreen();
    break;
  case GAMESTATE_PAUSED:
    updatePauseMenu();
  case GAMESTATE_STARTED:
    updateWorld();
    break;
  }
}

//------------------------------------------------------------------------------------
// Game setup and teardown functions
//------------------------------------------------------------------------------------

void setupGame(void) {}

//------------------------------------------------------------------------------------
// Game update functions
//------------------------------------------------------------------------------------

void toggleDifficulty(void);
void startGame(void);

void updateMenu(void) {
  unsigned int currentButton = game.menu.selectedButton;
  int pressedKey = GetKeyPressed();
  if (pressedKey == KEY_UP) {
    if (currentButton != 0) {
      currentButton--;
    }
  } else if (pressedKey == KEY_DOWN) {
    if (currentButton < MENU_BUTTON_COUNT - 1) {
      currentButton++;
    }
  }
  game.menu.selectedButton = currentButton;

  if (pressedKey == KEY_ENTER) {
    switch (currentButton) {
    case 0:
      // Start game
      startGame();
      break;
    case 1:
      // Set Difficulty
      toggleDifficulty();
      break;
    case 2:
      // Exit game
      game.requestExit = true;
      break;
    case 3:
      ToggleFullscreen();
      break;
    }
  }
}

void toggleDifficulty(void) {
  int currentDifficulty = game.difficulty;
  if (currentDifficulty < DIFFICULTY_HARD) {
    game.difficulty = currentDifficulty + 1;
  } else {
    game.difficulty = DIFFICULTY_EASY;
  }

  char *difficultyText;
  switch (game.difficulty) {
  case DIFFICULTY_EASY:
    difficultyText = "Easy";
    break;
  case DIFFICULTY_MEDIUM:
    difficultyText = "Medium";
    break;
  case DIFFICULTY_HARD:
    difficultyText = "Hard";
    break;
  }

  game.menu.buttons[1].text = TextFormat("Difficulty: %s", difficultyText);
}

void updateFinalScreen(void) {}

void updatePauseMenu(void) {}

void updateViewPort(Vector2 playerPosition);
void updateWorld(void) {
  
}

void updateViewPort(Vector2 playerPosition) {
  Vector2 centerScreen = {playerPosition.x  +ENTITY_WIDTH / 2, playerPosition.y + ENTITY_WIDTH / 2};
  Vector2 screen = {
    .x = GetScreenWidth(),
    .y = GetScreenHeight(),
  };
  
  Rectangle viewPort = {
    .height = screen.x,
    .width = screen.y,
    .x = centerScreen.x - screen.x / 2,
    .y = centerScreen.y - screen.y / 2,
  };

  game.playthrough.world.viewPort = viewPort;
}

void startGame(void) {

  int maxLives = 0;
  Vector2 bounds;
  if (game.difficulty == DIFFICULTY_EASY) {
    maxLives = 9;
  }
  if (game.difficulty == DIFFICULTY_MEDIUM) {
    maxLives = 7;
  }
  if (game.difficulty == DIFFICULTY_HARD) {
    maxLives = 4;
  }

  game.playthrough = (Playthrough) {
    .lives = maxLives, .maxLives = maxLives, .state = PLAYTHROUGH_STATE_LOBBY,
    .locker = { 0 },
    .player = {
        .inventory = { 0 },
        .entity = &game.playthrough.world.entities[0],
    },
    .world = {
        .bounds = {.x = MAX_WORLD_SIZE, .y = MAX_WORLD_SIZE },
        .viewPort = { 0 },
        .entities = {
          {
            .x = 100,
            .y = 100,
          }
        },
        .worldElements = {
          {
            .location = { 50, 50 },
            .size = { 20, 20 },
            .color = GREEN,
          }
        }
    }
  };

  updateViewPort(*game.playthrough.player.entity);

  game.state = GAMESTATE_STARTED;
}

//------------------------------------------------------------------------------------
// Drawing functions
//------------------------------------------------------------------------------------

void drawButton(Button button, bool value);
void drawMenu(void) {
  for (int i = 0; i < MENU_BUTTON_COUNT; i++) {
    Button button = game.menu.buttons[i];
    drawButton(button, game.menu.selectedButton == i);
  }
}

void drawFinalScreen(void) {}

void drawPlayer(Vector2 *playerPosition, Player player);
void drawRelativeRect(Rectangle viewPort, Rectangle rect, Color color); 
void drawWorld(Playthrough *playthrough) {
  
  World world = playthrough->world;

  Vector2 *playerPosition = &world.entities[PLAYER_ENTITY_INDEX];
  drawPlayer(playerPosition, playthrough->player);

  /// Drawing all elements
  for (int i = 0; i < MAX_WORLD_ELEMENTS; i++) {
    FixedWorldElement element = world.worldElements[i];
    if (element.size.x == 0 && element.size.y == 0) {
      continue;
    }
    
    drawRelativeRect(
      world.viewPort,
      (Rectangle) {
        .x = element.location.x,
        .y = element.location.y,
        .width = element.size.x,
        .height = element.size.y,
      },
      element.color
    );
  }
}

void drawPauseMenu(void) {}

void drawButton(Button button, bool selected) {
  int fontSize = 20;

  Rectangle rectangle = {
    x : button.position.x,
    y : button.position.y,
    width : button.size.x,
    height : button.size.y,
  };

  int textWidth = MeasureText(button.text, fontSize);

  Color color;
  switch (selected) {
  case true:
    color = BLUE;
    break;
  case false:
    color = GRAY;
    break;
  }

  DrawRectangleRounded(rectangle, 0.5f, 1, color);

  DrawText(button.text, rectangle.x + (rectangle.width / 2) - (textWidth / 2),
           rectangle.y + 16, fontSize, BLACK);
}

void drawPlayer(Vector2 *playerPosition, Player player) {
  
}

void drawRelativeRect(Rectangle viewPort, Rectangle rect, Color color) {

  Rectangle rectToDraw = { 0 };
  mapRectToViewPort(viewPort, rect, &rectToDraw);
  
  DrawRectangle(rectToDraw.x, rectToDraw.y, rectToDraw.width, rectToDraw.height, color);
}