#include "hexcellent/cell.hpp"

#include "hexcellent/rng.hpp"

#include <array>

using namespace std;

const auto hex_val_pool = to_array<unsigned int>({
    0x1C,
    0x55,
    0x7A,
    0xBD,
    0xE9,
    0xFF,
});

void Cell::initialize_hex_val() {
  size_t idx = RNG::get_instance().get_size_t(0, hex_val_pool.size() - 1);

  hex_val = hex_val_pool[idx];
}

Cell::Cell() { initialize_hex_val(); };

void Cell::infect() { status = INFECTED_CELL; }

void Cell::disinfect() { status = HEALTHY_CELL; }

bool Cell::is_infected() { return status == INFECTED_CELL; }

unsigned int Cell::get_hex_value() const { return hex_val; }

void Cell::update_spawn_tick() {
  if (!this->is_infected()) {
    return;
  }
  curr_spawn_tick--;
  if (curr_spawn_tick == 0) {
    // spawn
    curr_spawn_tick = SPAWN_RATE;
  }
}
