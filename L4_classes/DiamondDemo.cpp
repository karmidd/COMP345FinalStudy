// =============================================================================
// LECTURE 4: Driver demo — exercises Vehicle, Car, Diamond
// =============================================================================
#include "Vehicle.h"
#include "Car.h"
#include "DiamondDemo.h"

namespace miniwz {

void DiamondDemo::runAll() {
    std::cout << "\n========== LECTURE 4: CLASSES & INHERITANCE ==========\n";

    // --- Construction / static counter ---------------------------------
    {
        std::cout << "\n[basic construction]\n";
        Vehicle v1("Truck", 100);
        Vehicle v2;                                     // default ctor
        std::cout << "Vehicle::howMany() = "
                  << Vehicle::howMany() << "\n";        // 2

        // --- Friend usage ---------------------------------------------
        std::cout << "\n[friends]\n";
        std::cout << v1 << "\n";              // friend operator<<
        Mechanic m;
        m.inspect(v1);                         // friend class accessing privates

        // --- Copy ctor + deep copy ------------------------------------
        std::cout << "\n[copy construction]\n";
        Vehicle v3 = v1;          // copy ctor — DEEP COPY (separate odometer)
        v3.drive(50);              // modify v3 only
        std::cout << "v1 km = " << v1.getKm() << " (unchanged)\n";
        std::cout << "v3 km = " << v3.getKm() << " (changed)\n";

        // --- Copy assignment ------------------------------------------
        std::cout << "\n[copy assignment]\n";
        v2 = v1;                  // operator=
        std::cout << "v2 km after = v1: " << v2.getKm() << "\n";

        // Self-assignment — handled correctly
        v1 = v1;                  // no crash thanks to the self-check
    }       // v1, v2, v3 all destroy here — destructors print

    std::cout << "after scope, howMany() = "
              << Vehicle::howMany() << "\n";  // 0

    // --- Inheritance & overriding --------------------------------------
    {
        std::cout << "\n[inheritance]\n";
        Car c("Civic", 5000, 4);

        c.describe();          // Car::describe (overrides Vehicle::describe)

        // Polymorphism preview (full lecture 7):
        Vehicle* base = &c;
        base->describe();      // STILL calls Car::describe — virtual dispatch

        c.honk();              // overload 1
        c.honk(3);             // overload 2 — different signature

    }   // ~Car runs first, then ~Vehicle — ALWAYS this order

    // --- Diamond problem ----------------------------------------------
    {
        std::cout << "\n[diamond / virtual inheritance]\n";
        TeachingAssistant ta("Karima");
        std::cout << "ta.getName() = " << ta.getName() << "\n";
        // Without virtual inheritance, getName() would be AMBIGUOUS:
        //   "do you mean Student::Person::name or Employee::Person::name?"
        // With virtual inheritance there's only one Person sub-object.
    }
}

}   // namespace miniwz
