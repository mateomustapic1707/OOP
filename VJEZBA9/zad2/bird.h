#pragma once
#include "animal.h"

class Bird : public Animal {
public:
    int legs() const override { return 2; }
};

class Sparrow : public Bird {
public:
    std::string species() const override { return "vrabac"; }
};