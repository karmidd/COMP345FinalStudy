// =============================================================================
// MiniWarzone — main driver
// Runs the demo for each lecture in order. Each demo prints a clear banner.
// =============================================================================
#include <iostream>

// L1 — basics, namespaces, headers, includes
#include "L1_basics/Greeter.h"

// L2 — pointers, references, smart pointers, casts (★ weak area)
#include "L2_pointers/PointerDemo.h"

// L3 — I/O streams, file streams, << >> overloading
#include "L3_streams/StreamDemo.h"

// L4 — classes, ctors, copy, friends, inheritance, diamond
#include "L4_classes/Vehicle.h"
#include "L4_classes/Car.h"
#include "L4_classes/DiamondDemo.h"

// L5 — arrays (static/dynamic), STL, iterators
#include "L5_arrays/ArrayDemo.h"

// L6 — MVC + Observer
#include "L6_mvc/CounterMVC.h"

// L7 — polymorphism, virtual, slicing, function pointers
#include "L7_polymorphism/PolyDemo.h"

// L8 — design patterns: Strategy, Adapter (★ weak area)
#include "L8_patterns/PatternsDemo.h"

// L9 — operator overloading, friends in operators (★ weak area)
#include "L9_operators/OperatorDemo.h"

// L10 — exception handling
#include "L10_exceptions/ExceptionDemo.h"

// L11 — templates (★ weak area)
#include "L11_templates/TemplateDemo.h"

int main() {
    std::cout << "=================================================\n";
    std::cout << "       MiniWarzone — COMP 345 Final Demo         \n";
    std::cout << "=================================================\n";

    // --- L1: a tiny taste --------------------------------------------
    std::cout << "\n========== LECTURE 1: BASICS ==========\n";
    miniwz::Greeter g("Karima");        // miniwz:: = our project namespace
    g.sayHello();

    // --- L2 through L11 ----------------------------------------------
    miniwz::PointerDemo::runAll();      // L2
    miniwz::StreamDemo::runAll();       // L3
    miniwz::DiamondDemo::runAll();      // L4 (covers Vehicle/Car/Diamond)
    miniwz::ArrayDemo::runAll();        // L5
    miniwz::MVCDemo::runAll();          // L6
    miniwz::PolyDemo::runAll();         // L7
    miniwz::PatternsDemo::runAll();     // L8
    miniwz::OperatorDemo::runAll();     // L9
    miniwz::ExceptionDemo::runAll();    // L10
    miniwz::TemplateDemo::runAll();     // L11

    std::cout << "\n=================================================\n";
    std::cout << "  All 11 lecture demos completed successfully.   \n";
    std::cout << "=================================================\n";
    return 0;
}
