#include "Car.h"

namespace miniwz {

// CONSTRUCTOR CALL CHAIN:
//   1. Vehicle(name, km) runs first  -- base part initialized
//   2. doors(d) runs                  -- derived members initialized
//   3. Car constructor body runs
//
// You CANNOT skip the base constructor — if you don't list it, the
// compiler calls the default base constructor automatically.
Car::Car(const std::string& name, int km, int d)
    : Vehicle(name, km),     // CALL THE BASE CTOR — required for non-default
      doors(d)
{
    std::cout << "[Car ctor] " << getName() << " has " << doors << " doors\n";
}

void Car::describe() const {
    // Optionally call the base version explicitly:
    Vehicle::describe();
    std::cout << "  (and I'm specifically a Car with " << doors << " doors)\n";
}

void Car::honk()          { std::cout << "Beep!\n"; }
void Car::honk(int times) {
    for (int i = 0; i < times; ++i) std::cout << "Beep! ";
    std::cout << "\n";
}

// DESTRUCTION ORDER:
//   ~Car() runs first, then ~Vehicle() runs automatically.
//   This is the OPPOSITE of construction order. Always.
Car::~Car() {
    std::cout << "[Car dtor]\n";
}

}
