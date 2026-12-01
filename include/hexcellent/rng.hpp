#pragma once

#include <cstddef>
#include <random>

using namespace std;

/**
 * @brief Process-wide random number generator.
 *
 * A singleton wrapping a single mt19937 engine, so every part of the program
 * draws from the same sequence and one set_seed() call makes a whole run
 * reproducible. Get it through get_instance(); it cannot be copied.
 */
class RNG {
private:
  mt19937 engine;

  /**
   * @brief Constructs the generator, seeded from std::random_device.
   */
  RNG();

public:
  RNG(const RNG &) = delete;
  RNG operator=(const RNG &) = delete;

  /**
   * @brief Returns the single RNG instance, creating it on first use.
   *
   * @return Reference to the shared generator.
   */
  static RNG &get_instance();

  /**
   * @brief Reseeds the engine so later values follow a fixed sequence.
   *
   * @param[in] value Seed for the engine.
   */
  void set_seed(unsigned int value);

  /**
   * @brief Returns a uniformly distributed int in [min_val, max_val].
   *
   * Both bounds are inclusive.
   *
   * @param[in] min_val Smallest value that can be returned.
   * @param[in] max_val Largest value that can be returned; must be at least
   *            min_val.
   * @return A random int between min_val and max_val.
   */
  int get_int(int min_val, int max_val);

  /**
   * @brief Returns a uniformly distributed size_t in [min_val, max_val].
   *
   * Both bounds are inclusive.
   *
   * @param[in] min_val Smallest value that can be returned.
   * @param[in] max_val Largest value that can be returned; must be at least
   *            min_val.
   * @return A random size_t between min_val and max_val.
   */
  size_t get_size_t(size_t min_val, size_t max_val);
};
