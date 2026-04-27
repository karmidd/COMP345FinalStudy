// =============================================================================
// LECTURE 1: Program structure, headers, includes, namespaces
// =============================================================================
//
// This is the HEADER file (.h). Headers contain DECLARATIONS — they tell other
// files "this thing exists, here's its shape". The actual code lives in .cpp.
//
// Java comparison: Java has no separate header/cpp split. A single .java file
// contains both declaration and implementation. C++ separates them so the
// compiler can compile each .cpp independently (translation units) and the
// linker combines them later.
// =============================================================================

// --- INCLUDE GUARD ---------------------------------------------------------
// Without this, if Greeter.h gets #included twice in the same .cpp file
// (e.g. once directly, once indirectly through another header), the compiler
// would see the class definition TWICE and throw a redefinition error.
//
// #ifndef = "if not defined" — only process this block if GREETER_H isn't set
// #define = define it now, so next time we skip the block
// #endif  = closes the #ifndef
//
// Modern alternative: `#pragma once` (one line, compiler-specific but widely
// supported). The course style appears to use both forms; we'll use guards.
#ifndef GREETER_H
#define GREETER_H

#include <string>   // <...> = search system/standard include paths
                    // "..." = search local project paths first, then system

// --- NAMESPACE -------------------------------------------------------------
// A namespace is a named scope. It prevents name collisions between libraries.
// Without namespaces, two libraries both defining `class Logger` would clash.
//
// Java comparison: namespaces ≈ Java packages, but namespaces are PURELY a
// naming mechanism — they don't correspond to directories or compilation units
// like Java packages do. You can re-open a namespace across multiple files.
namespace miniwz {                  // we'll put all our project code here

    class Greeter {                 // DECLARATION only — no method bodies
    private:
        std::string name;           // std:: = the standard library namespace
                                    // We could `using namespace std;` but
                                    // never do that in a header — it pollutes
                                    // the namespace of every file that
                                    // includes us.
    public:
        Greeter(const std::string& n);   // constructor declaration
        /*
        *  Breaking down the parameter const std::string& n:
          - std::string — the type; a standard library string.
          - & — pass by reference. Instead of copying the string, the constructor receives a reference (alias) to the original. This avoids an unnecessary copy.
          - const — the reference is read-only. The constructor promises not to modify the string passed in. This is the standard C++ idiom for "I need to read this string, not own or change it."
          - n — the parameter name. Based on the private member name and the implementation pattern, n is the name/greeting string that gets stored in this->name.

          In short: it takes a name (as a cheap, read-only reference to a string) and stores it in the object. The const & combo is the idiomatic C++ way to accept a string input without copying it.

         */
        void sayHello() const;            // method declaration
                                          // `const` after the method = "this
                                          // method doesn't modify the object"
    };

}   // namespace miniwz

#endif  // GREETER_H -- closes the include guard
