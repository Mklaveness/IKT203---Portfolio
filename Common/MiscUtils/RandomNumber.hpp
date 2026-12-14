#pragma once
#include <random>
#include <type_traits>


//Generic random number generator for integrals or decimal numbers
template <typename T>
T getRandomNumber(T min, T max)
{
    static std::mt19937 gen(std::random_device{}());
    //Checks if the template is an integral
    if constexpr(std::is_integral_v<T>) {
        std::uniform_int_distribution<T> Random(min,max);
        return Random(gen);
    }
    //Checks if the template has decimal numbers
    else if constexpr(std::is_floating_point_v<T>) {
        std::uniform_real_distribution<T> Random(min,max);
        return Random(gen);
    }
    //Compile error if T is not a number
    else { static_assert(std::is_integral_v<T> || std::is_floating_point_v<T>, "Wrong type in getRandomNumber"); }
}
