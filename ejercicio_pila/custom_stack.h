#ifndef CUSTOM_STACK_H
#define CUSTOM_STACK_H

#include <vector>
#include <iostream>

class CustomStack {
private:
    std::vector<int> datos;

public:
    CustomStack() = default;
    ~CustomStack() = default;

    bool empty() {
        return datos.empty();
    }

    int size() {
        return static_cast<int>(datos.size());
    }

    int top() {
        if (empty()) {
            std::cout << "La pila esta vacia.";
            return -1;
        }
        return datos.back();
    }

    void push(int valor) {
        datos.push_back(valor);
    }

    void pop() {
        if (empty()) {
            std::cout << "La pila esta vacia.";
            return;
        }
        datos.pop_back();
    }
};

#endif