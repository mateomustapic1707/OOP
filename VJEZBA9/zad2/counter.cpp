#include "counter.h"
#include "animal.h"
#include <iostream>

void Counter::add(const Animal& animal) {
    std::cout << "dodan: " << animal.species() << '\n';
    total += animal.legs();
}