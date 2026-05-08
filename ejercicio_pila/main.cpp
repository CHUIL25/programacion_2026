#include "custom_stack.h"
#include <iostream>
int main() {
CustomStack mi_pila;
mi_pila.push(1);
std::cout << "mi_pila.top:" <<mi_pila.top()<<std::endl;
return 0;
}
