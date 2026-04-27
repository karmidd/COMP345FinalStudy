// =============================================================================
// LECTURE 4: Inheritance — Car IS-A Vehicle
// =============================================================================
#ifndef CAR_H
#define CAR_H

#include "Vehicle.h"

namespace miniwz {

    // INHERITANCE SYNTAX:
    //   class Derived : <access> Base { ... };
    //
    // Access specifiers control how Base's members appear in Derived:
    //   public  : public stays public, protected stays protected
    //             (most common — "is-a" relationship)
    //   protected: public/protected become protected
    //   private : public/protected become private
    //
    // Java comparison: Java only has public inheritance — `extends Base`.
    // C++'s private/protected inheritance has no Java equivalent.
    class Car : public Vehicle {
    private:
        int doors;

    public:
        // Constructor delegates to base class via init list:
        //   `: Vehicle(name, km), doors(d)`
        // The base class is constructed FIRST, then the derived members.
        // Destruction runs in REVERSE — derived first, then base.
        Car(const std::string& name, int km, int d);

        // OVERRIDE: redefine the virtual base method.
        // The `override` keyword (since C++11) is OPTIONAL but recommended:
        // it makes the compiler verify that you're really overriding something
        // (prevents typos and signature mismatches that silently create a new
        // method instead of overriding).
        void describe() const override;

        // OVERLOADING (same name, different parameters) is unrelated to
        // overriding — it's a static, compile-time mechanism.
        void honk();
        void honk(int times);   // OVERLOAD — different signature

        ~Car() override;
    };

}

#endif
