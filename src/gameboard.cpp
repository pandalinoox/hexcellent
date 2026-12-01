#include "hexcellent/gameboard.hpp"
#include <raylib.h>

#include "hexcellent/rng.hpp"

#define FONT_SIZE_DIVISOR 3

using enum cell_status_t;

void GameBoard::initialize_cell_grid() {
  cell_grid.clear();
  cell_grid.reserve(board_size_r);
  for (size_t row = 0; row < board_size_r; row++) {
    cell_row_t curr_row;
    curr_row.reserve(board_size_c);
    for (size_t col = 0; col < board_size_c; col++) {
      curr_row.emplace_back();
    }
    cell_grid.emplace_back(std::move(curr_row));
  }
}

Cell &GameBoard::get_cell_by_pos(cell_position_t cell_pos) {
  return cell_grid[cell_pos.row][cell_pos.col];
}

bool GameBoard::is_cell_infected(cell_position_t cell_pos) {
  return get_cell_by_pos(cell_pos).is_infected();
}

vector<cell_position_t> GameBoard::get_healthy_adjs(cell_position_t cell_pos) {
  vector<cell_position_t> adjacents;

  size_t row = cell_pos.row;
  size_t col = cell_pos.col;

  if (row > 0 && !is_cell_infected({row - 1, col})) {
    adjacents.push_back({row - 1, col});
  }
  if (row < board_size_r - 1 && !is_cell_infected({row + 1, col})) {
    adjacents.push_back({row + 1, col});
  }
  if (col > 0 && !is_cell_infected({row, col - 1})) {
    adjacents.push_back({row, col - 1});
  }
  if (col < board_size_c - 1 && !is_cell_infected({row, col + 1})) {
    adjacents.push_back({row, col + 1});
  }

  return adjacents;
}

bool GameBoard::infect_adj(cell_position_t cell_pos) {
  vector<cell_position_t> adjs = get_healthy_adjs(cell_pos);

  if (adjs.empty()) {
    return false;
  }

  size_t idx = RNG::get_instance().get_size_t(0, adjs.size() - 1);
  cell_position_t new_infected_pos = adjs[idx];
  get_cell_by_pos(new_infected_pos).infect();
  infected_positions.insert(new_infected_pos);

  return true;
}

cell_position_t GameBoard::get_random_infected() {
  size_t idx = RNG::get_instance().get_size_t(0, infected_positions.size() - 1);
  auto pos = next(infected_positions.begin(), static_cast<int>(idx));

  return *pos;
}

void GameBoard::run_infection() {
  if (infected_positions.empty()) {
    return;
  }

  bool flag = false;

  while (!flag) {
    cell_position_t pos = get_random_infected();
    flag = infect_adj(pos);
  }
}

void GameBoard::update_infected_cell_val() {
  for (cell_position_t pos : infected_positions) {
    cell_grid[pos.row][pos.col].update_spawn_tick();
  }
}

GameBoard::GameBoard(game_board_config_t &config)
    : board_size_r(config.board_size_r), board_size_c(config.board_size_c),
      cell_size(config.cell_size), cell_border_size(config.cell_border_size),
      board_start_x(config.board_start_x), board_start_y(config.board_start_y),
      infection_rate(config.infection_rate), curr_tick(config.curr_tick),
      font_size(static_cast<int>(cell_size / FONT_SIZE_DIVISOR)) {

  initialize_cell_grid();

  cell_position_t center = {board_size_r / 2, board_size_c / 2};
  cell_grid[center.row][center.col].infect();

  infected_positions.insert(center);
}

void GameBoard::update() {
  curr_tick++;
  update_infected_cell_val();
  if (infection_rate > 0 && curr_tick % infection_rate == 0) {
    run_infection();
  }
}

void GameBoard::draw() {
  for (size_t row = 0; row < board_size_r; row++) {
    for (size_t col = 0; col < board_size_c; col++) {

      Rectangle cell = {
          static_cast<float>(board_start_x + (col * cell_size)),
          static_cast<float>(board_start_y + (row * cell_size)),
          static_cast<float>(cell_size),
          static_cast<float>(cell_size),
      };

      if (is_cell_infected({row, col})) {
        DrawRectangleRec(cell, RED);
      } else {
        DrawRectangleRec(cell, GREEN);
      }

      DrawRectangleLinesEx(cell, static_cast<float>(cell_border_size), BLACK);

      const char *text = TextFormat("%X", cell_grid[row][col].get_hex_value());
      float text_width = static_cast<float>(MeasureText(text, font_size));
      DrawText(
          text, static_cast<int>(cell.x + ((cell.width - text_width) / 2)),
          static_cast<int>(cell.y +
                           ((cell.height - static_cast<float>(font_size)) / 2)),
          font_size, WHITE);
    }
  }
}
