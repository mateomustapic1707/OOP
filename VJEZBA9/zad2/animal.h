#pragma once
#include <string>

class Animal {
public:
    virtual ~Animal() = default;
    virtual int legs() const = 0;
    virtual std::string species() const = 0;
};