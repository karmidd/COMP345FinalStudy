// =============================================================================
// LECTURE 4: Vehicle implementation
// =============================================================================
#include "Vehicle.h"

namespace miniwz {

// --- STATIC MEMBER DEFINITION -----------------------------------------------
// Static class members must be DEFINED somewhere outside the class body
// (exactly once across the whole program — that's the One Definition Rule).
// This line allocates the actual storage and gives it a starting value.
int Vehicle::totalCount = 0;

// --- DEFAULT CONSTRUCTOR ----------------------------------------------------
// Member INITIALIZATION LIST: the `:` clause runs BEFORE the body.
//   - More efficient than assigning in the body (default-construct + assign)
//   - REQUIRED for: const members, reference members, members without a
//     default constructor, base-class initialization
Vehicle::Vehicle()
    : name("Unnamed"),                  // initialize name string
      odometer(new int(0))              // allocate heap int, value 0
{
    ++totalCount;                       // bump the class-wide counter
    std::cout << "[Vehicle default-ctor] " << name << "\n";
}

// --- PARAMETERIZED CONSTRUCTOR ----------------------------------------------
Vehicle::Vehicle(const std::string& n, int km)
    : name(n),
      odometer(new int(km))
{
    ++totalCount;
    std::cout << "[Vehicle param-ctor] " << name << " @ " << km << "km\n";
}

// --- COPY CONSTRUCTOR (DEEP COPY) ★ KEY EXAM TOPIC --------------------------
// Without a custom copy constructor, the compiler generates a default one
// that does MEMBER-WISE COPY. For a pointer member, that means BOTH objects
// would point to the SAME heap memory — a SHALLOW COPY.
//
// Consequences of shallow copy with pointers:
//   - Both objects share state (modifying one affects the other)
//   - When BOTH destructors run, they BOTH call delete on the same address
//     -> DOUBLE FREE -> crash or memory corruption
//
// A DEEP COPY allocates a new heap object so the two Vehicles are independent.
Vehicle::Vehicle(const Vehicle& other)
    : name(other.name),
      odometer(new int(*other.odometer))    // NEW int, copy the VALUE
{
    ++totalCount;
    std::cout << "[Vehicle copy-ctor] cloned " << name << "\n";
}

// --- COPY ASSIGNMENT OPERATOR ★ KEY EXAM TOPIC ------------------------------
// Three things to handle correctly:
//   1. SELF-ASSIGNMENT CHECK   (a = a)
//        Without this, you'd delete your own data, then try to copy from
//        the freed memory.
//   2. RELEASE EXISTING RESOURCES
//        We already own an odometer; we must delete it before allocating new.
//   3. DEEP COPY of the other's resources
//   4. RETURN *this BY REFERENCE for chain assignment (a = b = c;)
Vehicle& Vehicle::operator=(const Vehicle& other) {
    std::cout << "[Vehicle operator=] " << name
              << " <- " << other.name << "\n";

    if (this == &other) {       // 1. self-assignment check
        return *this;           //    `this` is a pointer to the current object
    }

    delete odometer;            // 2. free the old resource (no leak)

    name     = other.name;      // 3. copy non-pointer members normally
    odometer = new int(*other.odometer);   // deep copy the pointer's pointee

    return *this;               // 4. enable chaining
}

// --- DESTRUCTOR -------------------------------------------------------------
// Cleans up resources. For every `new` there must be a `delete` somewhere.
Vehicle::~Vehicle() {
    std::cout << "[Vehicle dtor] " << name << "\n";
    delete odometer;            // free the heap int
    --totalCount;
}

int  Vehicle::getKm()    const { return *odometer; }
void Vehicle::drive(int km)    { *odometer += km; }

// `virtual` belongs in the .h declaration, not here. (Putting it on the
// definition is an error in some contexts.)
void Vehicle::describe() const {
    std::cout << "I am vehicle " << name
              << " with " << *odometer << " km\n";
}

int  Vehicle::howMany() { return totalCount; }

// --- FRIEND FUNCTION DEFINITION --------------------------------------------
// Notice this is NOT defined as Vehicle::operator<< — it's a FREE function.
// It's just a friend of Vehicle, which lets it touch v.name / v.odometer.
std::ostream& operator<<(std::ostream& os, const Vehicle& v) {
    os << "Vehicle{" << v.name << ", " << *v.odometer << "km}";
    return os;
}

// --- FRIEND CLASS METHOD ----------------------------------------------------
// Mechanic can read Vehicle's private state because Vehicle declared
// `friend class Mechanic;`.
void Mechanic::inspect(const Vehicle& v) const {
    std::cout << "Mechanic peeks: name=" << v.name
              << " odometer=" << *v.odometer << "\n";
}

}   // namespace miniwz
