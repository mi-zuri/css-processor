//
// Created by Michał on 2023-04-02.
//

#include <malloc.h>
#include "controllers.h"

int main() {
    // List of master structures (initialized with NULL values)
    List main_list = {NULL, NULL};
    main_controller(&main_list);
    return 0;
}

// group some snippets of code into smaller functions
// consider making the attribute assignment into 1 operation through a constructor function e.g.
//  Object* Object_new(int id, int value) {
//     Object* p = malloc(sizeof(Object));
//        p->id = id;
//        p->value = value;
//        return p;
//  }
//
//  ...
//  Object* p1 = Object_new(id++, myValue);
// address STOS warnings
// add proper malloc errors
// replace defined variables with enums