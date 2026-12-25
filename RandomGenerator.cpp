#include "RandomGenerator.h"
#include <stdexcept>

RandomGenerator::RandomGenerator()
    :engine(std::random_device{}()){
}

int RandomGenerator::GetInt(int minValue, int maxValue){
    if (minValue > maxValue) throw std::invalid_argument("minValue не может быть больше maxValue");
    std::uniform_int_distribution<int> distribution(minValue, maxValue);
    return distribution(engine);
}