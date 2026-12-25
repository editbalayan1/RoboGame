#pragma once
#include <random>

class RandomGenerator{
    private:
        std::mt19937 engine;
    public:
        RandomGenerator();
        int GetInt(int minValue, int maxValue);
};