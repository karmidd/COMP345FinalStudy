// =============================================================================
// LECTURE 4: Classes — the full constructor / copy / inheritance tour
// =============================================================================
// This file demos:
//   - class vs struct
//   - constructor / destructor
//   - initialization list
//   - copy constructor + assignment operator (Rule of Three)
//   - shallow vs deep copy
//   - inline / static / const
//   - friends
// =============================================================================
#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <iostream>

namespace miniwz {

    // STRUCT vs CLASS:
    //   Only difference in C++ is default access:
    //     - struct: members are public by default
    //     - class:  members are private by default
    //   Convention: use `struct` for plain data bags, `class` for objects
    //   with behavior and invariants.
    struct Position {        // plain data — public by default
        double x = 0;
        double y = 0;
    };

    class Vehicle {
    private:
        std::string name;            // private = only this class can touch it
        int*        odometer;        // raw pointer — DELIBERATELY, to demo
                                     // shallow vs deep copy. (In real code,
                                     // use unique_ptr or just an int.)

        // STATIC member: belongs to the CLASS, not to any instance.
        // Shared by all Vehicle objects. There's only one in the whole program.
        static int  totalCount;

    public:
        // --- CONSTRUCTORS ---------------------------------------------------
        // Default constructor — no args.
        Vehicle();

        // Parameterized constructor with default value.
        // Marking single-arg ctors `explicit` prevents implicit conversions
        // like `Vehicle v = "Camry";` (which would otherwise silently work).
        explicit Vehicle(const std::string& n, int km = 0);

        // COPY CONSTRUCTOR — invoked when you copy-construct from another:
        //   Vehicle a = b;        Vehicle a(b);        f(b);  // pass-by-value
        // Signature MUST be `const T&` (almost always).
        // We need a custom one because of the raw pointer (deep copy).
        Vehicle(const Vehicle& other);

        // COPY ASSIGNMENT OPERATOR — invoked when you assign:
        //   a = b;     (where a already exists)
        // Returns *this by reference for chaining: a = b = c;
        Vehicle& operator=(const Vehicle& other);

        // DESTRUCTOR — runs when the object dies.
        // For polymorphic base classes, MUST be virtual (Lecture 7).
        // Vehicle is meant as a base, so:
        virtual ~Vehicle();

        // --- METHODS --------------------------------------------------------
        // INLINE: defining a method inside the class body makes it implicitly
        // inline — the compiler is hinted to inline the call (skip the function
        // call overhead). Useful for tiny accessors. Trade-off: code bloat.
        const std::string& getName() const { return name; }   // tiny -> inline

        int  getKm() const;     // declared here, defined in .cpp
        void drive(int km);     // mutates the object — NOT const

        // CONST method = doesn't modify *this. The compiler enforces this:
        // calling non-const methods or writing members from inside is an error.

        // VIRTUAL: enables polymorphism. See Lecture 7. Required for derived
        // classes to override, and for dynamic dispatch via base pointers.
        virtual void describe() const;

        // STATIC method: no `this` pointer. Called as `Vehicle::howMany()`.
        // Cannot access non-static members.
        static int howMany();

        // --- FRIEND ★ WEAK AREA --------------------------------------------
        // A `friend` declaration grants a free function or another class
        // ACCESS to private/protected members of this class.
        //
        // Use sparingly — friends break encapsulation. Common legitimate uses:
        //   1. Stream operators (<<, >>) which can't be members
        //   2. Tightly-coupled "helper" classes (e.g. Iterator <-> Container)
        //   3. Operator overloads where the left operand isn't this class
        //      (e.g. `int * Money` where the int is on the left)
        //
        // KEY POINTS to remember for the exam:
        //   - Friendship is GRANTED BY the class that has private data
        //   - Friendship is NOT inherited (a friend of Base is NOT a friend
        //     of Derived)
        //   - Friendship is NOT transitive (friend of friend ≠ friend)
        //   - Friendship is NOT reciprocal (A's friend B can see A's privates,
        //     but A cannot see B's unless B also declares A a friend)
        //   - A friend declaration can appear in either the public or private
        //     section — it doesn't matter, the meaning is the same
        //
        // Java comparison: Java has NO direct equivalent to friend. The closest
        // thing is package-private access (no modifier) which exposes members
        // to the same package — coarser and based on directory structure.
        friend std::ostream& operator<<(std::ostream& os, const Vehicle& v);
        friend class Mechanic;   // class friend — Mechanic can access Vehicle's privates
    };

    // A class that's been declared a friend of Vehicle.
    class Mechanic {
    public:
        // Note this can read Vehicle::name and Vehicle::odometer (private!)
        // ONLY because Vehicle declared `friend class Mechanic`.
        void inspect(const Vehicle& v) const;
    };

}   // namespace miniwz

#endif
