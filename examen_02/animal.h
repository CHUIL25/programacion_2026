#ifndef ANIMAL_H
#define ANIMAL_H
#include <string>

class Animal {
public:
    std::string nombre;
    virtual void hablar(); // Virtual para polimorfismo
    virtual ~Animal() {}   // Siempre destructor virtual
};
#endif
