#include "Randomizer.h"
#include <random>

int randomIndex(int count) {
    static std::mt19937 engine{std::random_device{}()};  
    std::uniform_int_distribution<int> distribution(0, count - 1);
    return distribution(engine);
}