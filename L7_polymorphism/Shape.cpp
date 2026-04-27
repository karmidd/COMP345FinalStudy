// =============================================================================
// LECTURE 7: Polymorphism in action — slicing, dispatch, function pointers
// =============================================================================
#include "Shape.h"
#include <vector>

namespace miniwz {

// --- VALUE SEMANTICS and OBJECT SLICING ---------------------------------
// When you store/pass a derived object BY VALUE in a base-typed variable,
// the derived part is "sliced off" — only the base sub-object is copied.
// The vptr is also reset to point to the BASE's vtable, so virtual calls
// no longer reach the derived methods.
//
// This is uniquely a C++ problem. Java can't slice because all variables
// of class type are references (pointers under the hood).

namespace {
    // Pass by value -> slices
    void byValue(/*Shape s*/) {
        // We can't even do this because Shape is abstract — but if Shape
        // had a default body for area(), this would compile and silently
        // call Shape::area() instead of Circle::area().
    }

    // Pass by reference -> polymorphic, no slicing
    void byRef(const Shape& s) { s.describe(); }

    // Pass by pointer -> also polymorphic
    void byPtr(const Shape* s) { s->describe(); }
}

// --- FUNCTION POINTERS --------------------------------------------------
// A function pointer holds the address of a function. Syntax is hairy:
//   ReturnType (*name)(ParamTypes...)
// Modern C++ prefers std::function or lambdas, but raw fn ptrs still appear.
//
// Vtables are essentially ARRAYS OF FUNCTION POINTERS — that's the link
// between this topic and virtual dispatch.

namespace {
    int add(int a, int b) { return a + b; }
    int mul(int a, int b) { return a * b; }
}

void PolyDemo::runAll() {
    std::cout << "\n========== LECTURE 7: POLYMORPHISM ==========\n";

    // --- Polymorphism through pointers --------------------------------
    std::cout << "\n[via base pointer]\n";
    Shape* shapes[] = { new Circle(5), new Rectangle(3, 4) };
    for (Shape* s : shapes) {
        s->describe();   // VIRTUAL DISPATCH — calls the right derived method
    }
    // Cleanup — virtual destructor ensures derived dtor runs
    for (Shape* s : shapes) delete s;

    // --- Polymorphism through references ------------------------------
    std::cout << "\n[via reference]\n";
    Circle    c(2);
    Rectangle r(5, 6);
    byRef(c);     // Circle::describe (inherited default uses virtual area())
    byRef(r);     // Rectangle::describe (overridden)
    byPtr(&c);

    // --- Object slicing demo (would happen with non-abstract base) ----
    std::cout << "\n[slicing illustration]\n";
    // We can't actually demo slicing with Shape (it's abstract).
    // The principle: if Shape were concrete and we did:
    //     Shape arr[2] = { Circle(5), Rectangle(3,4) };  // WOULD SLICE
    // each element would just be a Shape with no Circle/Rectangle data.
    // Lesson: store POINTERS (or smart pointers) in heterogeneous collections.
    std::cout << "  use pointers (or smart pointers) for polymorphic storage\n";

    // --- Function pointers --------------------------------------------
    std::cout << "\n[function pointers]\n";
    int (*op)(int, int);             // declare a function pointer
    op = add;                         // point at add
    std::cout << "op(3, 4) = " << op(3, 4) << "\n";   // 7
    op = mul;                         // re-seat
    std::cout << "op(3, 4) = " << op(3, 4) << "\n";   // 12
    // This re-seating is exactly what polymorphism does internally,
    // but at the per-method level via vtables.
}

}   // namespace miniwz
