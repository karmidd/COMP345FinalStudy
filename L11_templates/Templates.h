// =============================================================================
// LECTURE 11: Templates — generic programming in C++
// =============================================================================
// CONCEPT: METAPROGRAMMING.
//   A template is not code — it's a RECIPE for generating code. When the
//   compiler sees `MyVec<int>`, it INSTANTIATES the template: substitutes
//   `int` for `T` everywhere and generates a fresh copy of the code as if
//   you had written `MyVec<int>` by hand. Each distinct type creates a
//   distinct compiled instantiation.
//
// THE PROCESS:
//   1. PREPROCESSOR runs (#includes, macros)
//   2. TEMPLATE PROCESSOR sees template definitions and instantiations,
//      generates concrete code for each instantiation it can find
//   3. COMPILER compiles the generated code as normal
//   4. LINKER produces the executable
//
// WHY DEFINITIONS LIVE IN HEADERS:
//   The compiler needs to SEE the template body at every point of use to
//   generate code for it. If you put the body in a .cpp file, only that
//   .cpp would generate instantiations — every OTHER file would get linker
//   errors. So: template definitions go in headers (or in .tpp files
//   #included from the header).
//
// FUNCTION TEMPLATES vs CLASS TEMPLATES:
//   - function template: a generic function (`template<typename T> T max(T,T);`)
//   - class template:    a generic class    (`template<typename T> class Box;`)
//   - operator templates: generic operators (e.g. operator+ for any type)
//
// EXPLICIT SPECIALIZATION:
//   You can override the generic behavior for a specific type.
//   `template<> class Box<bool> { ... };` — special case for bool.
//
// CLASS TEMPLATES vs STATIC MEMBERS:
//   Each instantiation has its OWN static members. `Box<int>::count` and
//   `Box<double>::count` are different variables. Often surprises people.
//
// Java comparison: TEMPLATES ≠ JAVA GENERICS — important!
//   - Java generics use TYPE ERASURE: at runtime, `List<String>` is just
//     `List`. The type info is erased. There's only ONE compiled `List` class.
//   - C++ templates are COMPILE-TIME. `vector<int>` and `vector<string>`
//     are TWO distinct compiled types. Heavier compile times, but FULL
//     type info at runtime, and primitive types work directly (no boxing).
//   - Java generics work with REFERENCE types only (no `List<int>`).
//     C++ templates work with anything (primitives, classes, pointers, refs).
//   - Java generics support bounded wildcards (`<? extends Number>`).
//     C++ has SFINAE/concepts for similar constraints, but the model differs.
// =============================================================================
#ifndef TEMPLATES_H
#define TEMPLATES_H

#include <iostream>
#include <string>

namespace miniwz {

    // ====================================================================
    // FUNCTION TEMPLATE
    // ====================================================================
    // `template<typename T>` opens the template. T is a TYPE PARAMETER.
    // `typename` and `class` are equivalent here — both mean "T is a type".
    //
    // The compiler instantiates this for each distinct T it sees used.
    template<typename T>
    T myMax(T a, T b) {
        return (a > b) ? a : b;
        // Note: this requires that operator> is defined for T.
        // If you call myMax with a type that has no operator>, you get a
        // compile error AT THE INSTANTIATION SITE, not at the template
        // definition — confusing error messages are a known template pain.
    }

    // ====================================================================
    // OPERATOR TEMPLATE — same idea, applied to operators
    // ====================================================================
    // (Just the syntax — Money already has its operators in Lecture 9.)
    template<typename T>
    bool isEqual(const T& a, const T& b) { return a == b; }

    // ====================================================================
    // CLASS TEMPLATE — a generic Box that holds one value
    // ====================================================================
    template<typename T>
    class Box {
    private:
        T value;
        // Each `Box<X>` for distinct X has its OWN static member.
        // Box<int>::counter and Box<double>::counter are different vars.
        static int counter;
    public:
        Box(const T& v) : value(v) { ++counter; }

        T   get() const         { return value; }
        void set(const T& v)    { value = v; }

        static int getCount()   { return counter; }
    };

    // STATIC MEMBER DEFINITION — must include the template prefix
    // and the type parameter list. This line goes in the .h because of
    // template visibility rules.
    template<typename T>
    int Box<T>::counter = 0;

    // ====================================================================
    // EXPLICIT TEMPLATE SPECIALIZATION
    // ====================================================================
    // For a specific type, we can provide a completely custom implementation.
    // Syntax: `template<>` (empty angle brackets) followed by the specialized
    // version with concrete types filled in.
    //
    // Use case: when the generic code wouldn't make sense or be efficient
    // for a particular type. Classic example: vector<bool> uses bit-packing.
    template<>
    class Box<bool> {
    private:
        bool value;
        static int counter;
    public:
        Box(bool v) : value(v) { ++counter; }
        // Note we changed the semantics: here we PRINT when getting.
        bool get() const {
            std::cout << "  [Box<bool> specialization speaking]\n";
            return value;
        }
        void set(bool v)    { value = v; }
        static int getCount() { return counter; }
    };
    // The specialized class also needs its own static member definition:
    inline int Box<bool>::counter = 0;
    // Note: `inline` here lets us define this in the header without ODR
    // violations across translation units. Alternatively, put it in a .cpp.

    // ====================================================================
    // CLASS TEMPLATE WITH MULTIPLE PARAMETERS — Pair
    // ====================================================================
    template<typename A, typename B>
    class Pair {
    public:
        A first;
        B second;
        Pair(const A& a, const B& b) : first(a), second(b) {}
    };

    // ====================================================================
    // SMART POINTER FROM SCRATCH — the textbook template example
    // ====================================================================
    // Demonstrates how std::unique_ptr-like types are built. NOT production-
    // ready (missing move semantics, deleter customization, etc.) but it
    // shows the core idea: a small class template that owns a T* and
    // deletes it on destruction (RAII).
    template<typename T>
    class MyUniquePtr {
    private:
        T* ptr;

        // Disable copying — unique pointers must have a single owner.
        // The C++ idiom for this is `= delete`. (Pre-C++11 you'd declare
        // a private copy ctor/op= with no body.)
        MyUniquePtr(const MyUniquePtr&)            = delete;
        MyUniquePtr& operator=(const MyUniquePtr&) = delete;

    public:
        // explicit prevents implicit conversions from T*
        explicit MyUniquePtr(T* p = nullptr) : ptr(p) {}

        // Destructor — automatic cleanup. The whole point of RAII.
        ~MyUniquePtr() { delete ptr; }

        // Operators that mimic raw pointer behavior
        T& operator*()  const { return *ptr; }
        T* operator->() const { return ptr; }

        // Conversion to bool for `if (myPtr)` checks
        explicit operator bool() const { return ptr != nullptr; }

        T* get() const { return ptr; }

        // Release ownership — caller must now manage the pointer
        T* release() {
            T* tmp = ptr;
            ptr = nullptr;
            return tmp;
        }
    };

}   // namespace miniwz

#endif
