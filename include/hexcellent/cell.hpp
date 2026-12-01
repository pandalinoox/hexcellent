#pragma once

#include <cstdint>

#define SPAWN_RATE 3

/**
 * @brief Infection state of a single cell.
 */
enum class cell_status_t : uint8_t {
  HEALTHY_CELL,
  INFECTED_CELL,
};

using enum cell_status_t;

/**
 * @brief A single cell on the game board.
 *
 * Each cell holds a hex value picked at random on construction, an infection
 * status, and a spawn countdown that only advances while the cell is
 * infected. Cells start out healthy.
 */
class Cell {
private:
  unsigned int hex_val = 0;

  unsigned int curr_spawn_tick = SPAWN_RATE;

  cell_status_t status = HEALTHY_CELL;

  bool is_val_set = false; ///< Currently unused.

  /**
   * @brief Picks a random value from the fixed hex value pool and stores it
   *        in hex_val.
   *
   * Uses the RNG singleton, so results follow whatever seed it was given.
   */
  void initialize_hex_val();

public:
  /**
   * @brief Constructs a healthy cell with a random hex value.
   */
  Cell();

  /**
   * @brief Marks the cell as infected. Does nothing if already infected.
   */
  void infect();

  /**
   * @brief Marks the cell as healthy. Does not reset the spawn countdown.
   */
  void disinfect();

  /**
   * @brief Checks whether the cell is infected.
   *
   * @return true if the cell is infected, false if it is healthy.
   */
  bool is_infected();

  /**
   * @brief Returns the hex value shown on the cell.
   *
   * @return The value picked for this cell on construction.
   */
  unsigned int get_hex_value() const;

  /**
   * @brief Advances the spawn countdown by one tick.
   *
   * Does nothing if the cell is healthy. When the countdown hits zero it is
   * reset to SPAWN_RATE; the spawn itself is not implemented yet.
   */
  void update_spawn_tick();
};
