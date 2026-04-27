// =============================================================================
// LECTURE 7: Polymorphism — virtual, pure virtual, abstract, slicing, vtable
// =============================================================================
// POLYMORPHISM (Greek: "many forms") = the ability for code written against
// a base type to behave differently depending on the actual derived type.
//
// In C++ this requires THREE things working together:
//   1. A base class with VIRTUAL methods
//   2. Derived classes that OVERRIDE them
//   3. Access through a POINTER OR REFERENCE to the base type
//      (NOT a value — see "object slicing" below)
//
// HOW IT WORKS — vtables:
//   Each class with virtual methods has a hidden VTABLE (virtual function
//   table) — basically an array of function pointers, one per virtual method.
//   Each object has a hidden VPTR pointing to its class's vtable.
//   When you call obj->method(), the runtime:
//     1. follows obj's vptr to the vtable
//     2. looks up `method` at a fixed offset
//     3. calls the right function
//   THIS IS DYNAMIC DISPATCH. It costs one extra indirection vs a direct call.
//
// Java comparison: in Java EVERY method is virtual by default. You have to
// say `final` to opt OUT. C++ is the opposite — methods are NOT virtual
// unless you explicitly mark them. Hence Java has no "object slicing"
// problem because all objects are accessed through reference (pointers).
// =============================================================================
#ifndef SHAPE_H
#define SHAPE_H

#include <iostream>
#include <string>

namespace miniwz {

    // --- ABSTRACT BASE CLASS ---------------------------------------------
    // A class with at least one PURE VIRTUAL method (= 0) is abstract.
    // You CANNOT instantiate an abstract class directly:
    //    Shape s;        // ERROR: cannot instantiate abstract class
    //    Shape* s = ...; // OK — pointer to concrete derived
    class Shape {
    public:
        // PURE VIRTUAL: no body, "= 0" forces derived classes to override.
        // This is exactly Java's `abstract method`.
        virtual double area() const = 0;
        virtual std::string name() const = 0;

        // Regular virtual with a default body — derived MAY override.
        virtual void describe() const {
            std::cout << name() << " with area " << area() << "\n";
        }

        // VIRTUAL DESTRUCTOR — ABSOLUTELY ESSENTIAL for polymorphic bases. ★
        // If you `delete basePtr` without a virtual destructor, only the BASE
        // destructor runs — derived resources LEAK. With virtual destructor,
        // the right destructor (and then the base's) runs in correct order.
        virtual ~Shape() = default;
    };

    // --- CONCRETE DERIVED CLASSES ---------------------------------------
    class Circle : public Shape {
    private:
        double radius;
    public:
        explicit Circle(double r) : radius(r) {}
        double area() const override { return 3.14159 * radius * radius; }
        std::string name() const override { return "Circle"; }
    };

    class Rectangle : public Shape {
    private:
        double w, h;
    public:
        Rectangle(double w_, double h_) : w(w_), h(h_) {}
        double area() const override { return w * h; }
        std::string name() const override { return "Rectangle"; }

        // Override the regular virtual too
        void describe() const override {
            std::cout << "I'm a " << w << "x" << h << " rectangle "
                      << "(area " << area() << ")\n";
        }
    };

    class PolyDemo {
    public:
        static void runAll();
    };

}

#endif
