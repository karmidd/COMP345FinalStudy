// =============================================================================
// LECTURE 1: Implementation file (.cpp)
// =============================================================================
// The .cpp file contains DEFINITIONS — the actual code. This file gets
// compiled into one translation unit. Other .cpp files that #include
// Greeter.h get the declarations, and the linker connects them to these
// definitions at link time.
// =============================================================================

#include "Greeter.h"     // pull in our own header so the compiler can verify
                         // that our definitions match the declarations
#include <iostream>      // for std::cout

namespace miniwz {

    // --- CONSTRUCTOR DEFINITION --------------------------------------------
    // Syntax: ClassName::ConstructorName(params)
    // The :: is the SCOPE RESOLUTION OPERATOR — it tells the compiler "this
    // function belongs to class Greeter inside namespace miniwz".
    //
    // The `: name(n)` part is a MEMBER INITIALIZATION LIST (more on this in
    // Lecture 4). It initializes `name` directly with `n`, instead of
    // default-constructing then assigning. More efficient and required for
    // const members and references.
    Greeter::Greeter(const std::string& n) : name(n) {
        // body can be empty when the init list does all the work
    }

    // --- METHOD DEFINITION -------------------------------------------------
    // The trailing `const` MUST match the declaration in the header.
    // Inside a const method, you can't modify member variables.
    void Greeter::sayHello() const {
        std::cout << "Hello, " << name << "! [from miniwz::Greeter]\n";
    }

}   // namespace miniwz
