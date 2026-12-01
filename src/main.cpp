#include "hexcellent/gameboard.hpp"
#include <raylib.h>

#define FPS 60

#define SCREEN_HEIGHT 900
#define SCREEN_WIDTH 900

#define GRID_SIZE 9
#define CELL_BORDER_SIZE 2

#define SCREEN_PADDING 30
#define BOTTOM_PANEL_HEIGHT 100

#define INFECTION_RATE 2

using namespace std;

namespace testing_ui {

constexpr float BUTTON_WIDTH = 150.0F;
constexpr float BUTTON_HEIGHT = 45.0F;
constexpr float BUTTON_BORDER_SIZE = 2.0F;

constexpr int FONT_SIZE = 20;

constexpr int TICK_LABEL_GAP = 50;

constexpr Rectangle TICK_BUTTON = {
    (SCREEN_WIDTH - BUTTON_WIDTH) / 2.0F,
    SCREEN_HEIGHT - SCREEN_PADDING - BUTTON_HEIGHT,
    BUTTON_WIDTH,
    BUTTON_HEIGHT,
};

bool draw_button(Rectangle button, const char *text) {
  Vector2 mouse = GetMousePosition();
  bool hovered = CheckCollisionPointRec(mouse, button);
  DrawRectangleRec(button, hovered ? DARKGRAY : GRAY);
  DrawRectangleLinesEx(button, BUTTON_BORDER_SIZE, BLACK);
  float text_width = static_cast<float>(MeasureText(text, FONT_SIZE));
  DrawText(text, static_cast<int>(button.x + ((button.width - text_width) / 2)),
           static_cast<int>(button.y + ((button.height - FONT_SIZE) / 2)),
           FONT_SIZE, WHITE);
  return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void draw_tick_label(unsigned int curr_tick) {
  const char *text = TextFormat("Current Tick: %u", curr_tick);
  int text_width = MeasureText(text, FONT_SIZE);
  int xpos = static_cast<int>(TICK_BUTTON.x) - TICK_LABEL_GAP - text_width;
  int ypos =
      static_cast<int>(TICK_BUTTON.y + ((TICK_BUTTON.height - FONT_SIZE) / 2));
  DrawText(text, xpos, ypos, FONT_SIZE, BLACK);
}

void draw(GameBoard &game_board, unsigned int curr_tick) {
  draw_tick_label(curr_tick);
  if (draw_button(TICK_BUTTON, "Next Tick")) {
    game_board.update();
  }
}

} // namespace testing_ui

int main(void) {
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Infection Simulation");
  SetTargetFPS(FPS);

  size_t available_width = SCREEN_WIDTH - (2 * SCREEN_PADDING);
  size_t available_height =
      SCREEN_HEIGHT - (2 * SCREEN_PADDING) - BOTTOM_PANEL_HEIGHT;
  size_t cell_size =
      min(available_width / GRID_SIZE, available_height / GRID_SIZE);
  size_t board_width = GRID_SIZE * cell_size;
  size_t board_height = GRID_SIZE * cell_size;
  size_t board_start_x = (SCREEN_WIDTH - board_width) / 2;
  size_t board_start_y =
      SCREEN_PADDING + ((available_height - board_height) / 2);

  unsigned int curr_tick = 0;

  game_board_config_t config = {
      .board_size_r = GRID_SIZE,
      .board_size_c = GRID_SIZE,
      .cell_size = cell_size,
      .cell_border_size = CELL_BORDER_SIZE,
      .board_start_x = board_start_x,
      .board_start_y = board_start_y,
      .infection_rate = INFECTION_RATE,
      .curr_tick = curr_tick,
  };

  GameBoard game_board(config);

  while (!WindowShouldClose()) {
    BeginDrawing();
    ClearBackground(RAYWHITE);
    game_board.draw();
    testing_ui::draw(game_board, curr_tick);
    EndDrawing();
  }

  CloseWindow();

  return 0;
}
