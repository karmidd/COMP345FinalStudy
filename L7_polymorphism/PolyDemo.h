// =============================================================================
// LECTURE 7: PolyDemo declaration (Shape classes are in Shape.h)
// =============================================================================
#ifndef POLY_DEMO_H
#define POLY_DEMO_H

namespace miniwz {
    // PolyDemo's full declaration is currently inside Shape.h (along with
    // Shape, Circle, Rectangle). This file just re-exports it via include.
    // We keep it here so main.cpp has one consistent include style:
    //     #include "L7_polymorphism/PolyDemo.h"
}
#include "Shape.h"

#endif
