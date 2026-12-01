#pragma once

#include "hexcellent/cell.hpp"
#include <cstddef>
#include <set>
#include <vector>

using namespace std;

/**
 * @brief Row and column of a cell in the board grid.
 */
struct cell_position_t {
  size_t row;
  size_t col;

  /**
   * @brief Orders positions by row, then by column.
   *
   * Lets cell_position_t be used as a key in std::set and std::map.
   *
   * @param[in] other Position to compare against.
   * @return true if this position comes before other.
   */
  bool operator<(const cell_position_t &other) const {
    if (row != other.row) {
      return row < other.row;
    }
    return col < other.col;
  }
};

/**
 * @brief Settings used to build a GameBoard.
 */
struct game_board_config_t {
  size_t board_size_r;
  size_t board_size_c;

  size_t cell_size;
  size_t cell_border_size;

  size_t board_start_x;
  size_t board_start_y;

  unsigned int infection_rate;
  unsigned int &curr_tick;
};

using cell_row_t = vector<Cell>;
using cell_grid_t = vector<cell_row_t>;

/**
 * @brief Grid of cells that runs and draws the infection simulation.
 *
 * On construction the center cell is infected. Each update() advances the
 * tick counter and, every infection_rate ticks, infects one healthy cell next
 * to a randomly chosen infected cell.
 */
class GameBoard {
private:
  size_t board_size_r;
  size_t board_size_c;

  size_t cell_size;
  size_t cell_border_size;

  size_t board_start_x;
  size_t board_start_y;

  unsigned int infection_rate;
  unsigned int &curr_tick;

  int font_size;

  cell_grid_t cell_grid;

  set<cell_position_t> infected_positions;

  /**
   * @brief Fills cell_grid with board_size_r by board_size_c healthy cells.
   *
   * Clears any existing cells first.
   */
  void initialize_cell_grid();

  /**
   * @brief Returns the cell at the given position.
   *
   * No bounds checking is done.
   *
   * @param[in] cell_pos Position of the cell; must be inside the grid.
   * @return Reference to the cell at cell_pos.
   */
  Cell &get_cell_by_pos(cell_position_t cell_pos);

  /**
   * @brief Checks whether the cell at the given position is infected.
   *
   * @param[in] cell_pos Position of the cell; must be inside the grid.
   * @return true if that cell is infected.
   */
  bool is_cell_infected(cell_position_t cell_pos);

  /**
   * @brief Lists the healthy cells directly above, below, left and right of
   *        a position.
   *
   * Neighbors outside the grid are skipped. Diagonals are not included.
   *
   * @param[in] cell_pos Position to look around; must be inside the grid.
   * @return Positions of healthy neighbors, possibly empty.
   */
  vector<cell_position_t> get_healthy_adjs(cell_position_t cell_pos);

  /**
   * @brief Infects one random healthy neighbor of a position.
   *
   * The newly infected position is added to infected_positions.
   *
   * @param[in] cell_pos Position whose neighbor gets infected.
   * @return true if a neighbor was infected, false if it had no healthy
   *         neighbors.
   */
  bool infect_adj(cell_position_t cell_pos);

  /**
   * @brief Picks a random position from infected_positions.
   *
   * @pre infected_positions is not empty.
   * @return A randomly chosen infected position.
   */
  cell_position_t get_random_infected();

  /**
   * @brief Spreads the infection to one new cell.
   *
   * Keeps picking random infected cells until one of them manages to infect
   * a neighbor. Does nothing if no cells are infected.
   *
   * @warning Never returns once every cell is infected, since no infected
   *          cell has a healthy neighbor left.
   */
  void run_infection();

  /**
   * @brief Advances the spawn countdown of every infected cell by one tick.
   */
  void update_infected_cell_val();

public:
  /**
   * @brief Builds the board from a config and infects the center cell.
   *
   * All values are copied out of config, except curr_tick, which stays bound
   * to the variable config.curr_tick refers to.
   *
   * @param[in] config Board settings. Only the variable behind
   *            config.curr_tick needs to outlive the board.
   */
  GameBoard(game_board_config_t &config);

  /**
   * @brief Advances the simulation by one tick.
   *
   * Increments curr_tick, advances the spawn countdown of infected cells,
   * and spreads the infection when curr_tick is a multiple of
   * infection_rate.
   */
  void update();

  /**
   * @brief Draws every cell with its border and hex value.
   *
   * Infected cells are drawn red, healthy ones green. Must be called between
   * raylib's BeginDrawing() and EndDrawing().
   */
  void draw();
};
