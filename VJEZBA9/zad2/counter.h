#pragma once
#include <cstddef>

class Animal;

class Counter {
    int total = 0;

public:
    void add(const Animal& animal);
    int total_legs() const { return total; }
};