#include "hexcellent/rng.hpp"

RNG::RNG() : engine(std::random_device{}()) {}

RNG &RNG::get_instance() {
  static RNG instance;
  return instance;
}

void RNG ::set_seed(unsigned int value) { engine.seed(value); }

int RNG ::get_int(int min_val, int max_val) {
  uniform_int_distribution<int> dist(min_val, max_val);
  return dist(engine);
}

size_t RNG::get_size_t(size_t min_val, size_t max_val) {
  uniform_int_distribution<size_t> dist(min_val, max_val);
  return dist(engine);
}
