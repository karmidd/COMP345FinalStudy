// =============================================================================
// LECTURE 2: Pointers & References — THE COMPLETE TOUR
// =============================================================================
// Mental model first:
//
//   A POINTER is a variable that HOLDS A MEMORY ADDRESS.
//   It has its own address (it's a real variable in memory).
//   You can change what it points to. You can make it null.
//
//   A REFERENCE is an ALIAS for an existing variable.
//   It does NOT have its own identity — it's just another name.
//   Once bound at creation, it can NEVER be re-bound. It can never be null.
//
// Java comparison:
//   Java has neither "pointers" nor "references" in the C++ sense.
//   Java's "references" are actually closer to C++ pointers — they hold an
//   address, can be null, and can be reassigned. But Java hides the address
//   arithmetic and forbids pointer math entirely. Java has no equivalent
//   to C++ references (the alias kind).
// =============================================================================

#include "PointerDemo.h"
#include <iostream>
#include <memory>      // for smart pointers: unique_ptr, shared_ptr, weak_ptr
#include <string>

namespace miniwz {

// Helper classes for cast demo (defined here for simplicity; normally in .h)
class Animal {
public:
    virtual void speak() const { std::cout << "generic animal sound\n"; }
    virtual ~Animal() {}    // virtual destructor — see Lecture 7
};
class Dog : public Animal {
public:
    void speak() const override { std::cout << "Woof!\n"; }
    void fetch() const         { std::cout << "Dog fetches the ball.\n"; }
};
class Cat : public Animal {
public:
    void speak() const override { std::cout << "Meow!\n"; }
};

// =============================================================================
// 1. RAW POINTERS — basics
// =============================================================================
void PointerDemo::rawPointers() {
    std::cout << "\n--- raw pointers ---\n";

    int x = 42;          // an ordinary variable, lives on the stack
    int* p = &x;         // p holds the ADDRESS of x.
                         //   `int*`  = "pointer to int"
                         //   `&x`    = "address-of x" operator
    int  v = *p;         // *p is DEREFERENCE — "the int that p points to"
                         //   v is now 42

    std::cout << "x  = " << x  << "\n";    // 42
    std::cout << "&x = " << &x << "\n";    // some address like 0x7ffe...
    std::cout << "p  = " << p  << "\n";    // same address (p stores it)
    std::cout << "*p = " << *p << "\n";    // 42 — the value AT that address

    *p = 100;            // write through the pointer — modifies x itself
    std::cout << "after *p = 100, x = " << x << "\n";   // 100
}

// =============================================================================
// 2. POINTER ARITHMETIC
// =============================================================================
// Adding 1 to a pointer moves it forward by sizeof(pointed type) bytes,
// NOT by 1 byte. This is why `int*` + 1 jumps 4 bytes (on most platforms).
void PointerDemo::pointerArithmetic() {
    std::cout << "\n--- pointer arithmetic ---\n";

    int arr[5] = {10, 20, 30, 40, 50};

    int* p = arr;        // ARRAY DECAY: an array name implicitly converts
                         // to a pointer to its first element. So `p == &arr[0]`.

    std::cout << "*p     = " << *p     << "\n";    // 10
    std::cout << "*(p+1) = " << *(p+1) << "\n";    // 20  -- jumps 4 bytes
    std::cout << "p[2]   = " << p[2]   << "\n";    // 30  -- p[i] == *(p+i)

    // walk the array via pointer arithmetic
    for (int* it = arr; it != arr + 5; ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    // (This is exactly what STL iterators imitate — see Lecture 5.)
}

// =============================================================================
// 3. CONST and POINTERS — the four flavors
// =============================================================================
// Reading rule: read RIGHT-TO-LEFT, and `const` applies to whatever is on its
// LEFT (or to the right if it's the leftmost token).
//
//   int*       p   -> pointer to int                  (everything mutable)
//   const int* p   -> pointer to const int            (can't change the value)
//   int* const p   -> const pointer to int            (can't reseat p)
//   const int* const p -> const pointer to const int  (nothing changes)
// =============================================================================
void PointerDemo::constAndPointers() {
    std::cout << "\n--- const and pointers ---\n";

    int a = 1, b = 2;

    const int* p1 = &a;        // can't write *p1 = ...   but can do p1 = &b;
    p1 = &b;                   // OK — re-seating the pointer
    // *p1 = 99;               // ERROR — value is const through this pointer

    int* const p2 = &a;        // can write *p2 = ...     but CAN'T do p2 = &b;
    *p2 = 99;                  // OK — value is mutable
    // p2 = &b;                // ERROR — pointer is sealed

    const int* const p3 = &a;  // neither operation allowed
    (void)p3;

    std::cout << "a = " << a << " (modified through p2)\n";

    // WHY THIS MATTERS: when you write functions like
    //     void print(const std::string* s)
    // the `const` promises you won't modify the caller's string.
    // It's a contract the compiler enforces.
}

// =============================================================================
// 4. SPECIAL POINTER STATES — null, wild, dangling, void
// =============================================================================
void PointerDemo::specialPointers() {
    std::cout << "\n--- special pointer states ---\n";

    // (a) NULL POINTER — points to nothing. Always check before dereferencing.
    int* n = nullptr;       // modern C++ keyword. Use this, NOT `NULL` or `0`.
    if (n == nullptr) std::cout << "n is null — skipping deref\n";

    // (b) WILD POINTER — uninitialized. Holds garbage. NEVER dereference.
    // int* wild;          // would be uninitialized — pointing at random memory
    // *wild = 5;          // UNDEFINED BEHAVIOR — could crash or silently corrupt
    // (commented out so the program doesn't crash; the lesson is: ALWAYS init)

    // (c) DANGLING POINTER — used to point to valid memory, but that memory
    //     has since been freed or gone out of scope.
    int* d;
    {
        int local = 7;
        d = &local;        // d points to `local`...
    }                       // ...but `local` dies here at end of scope
    // *d is now DANGLING. Reading it is undefined behavior.
    // The compiler doesn't catch this — your program might "work" then crash.

    int* h = new int(99);   // allocate on the heap
    delete h;               // free it
    // h is now DANGLING — points to freed memory
    h = nullptr;            // BEST PRACTICE: nullify after delete to avoid bugs

    // (d) VOID POINTER — generic pointer, type-erased. You must cast before use.
    int   x = 42;
    void* vp = &x;                          // any pointer can become void*
    int*  back = static_cast<int*>(vp);     // cast back to the right type
    std::cout << "via void*: " << *back << "\n";
    // void* is a C-style hack; in modern C++, prefer templates or std::variant.
}

// =============================================================================
// 5. STACK vs HEAP — the two memory regions
// =============================================================================
//   STACK: automatic storage. Local variables. Allocated on function entry,
//          destroyed on function exit. Fast. Limited size (~MB).
//   HEAP:  dynamic storage (a.k.a. "free store"). Allocated by `new`, freed
//          by `delete`. Lives until you free it. Slower, much larger.
//
// Java comparison: in Java, `new` always allocates on the heap, and the GC
// frees it. Locals (primitives) are on the stack but objects always heap.
// In C++ you choose: `Foo f;` is on the stack; `Foo* f = new Foo;` is on the heap.
// =============================================================================
void PointerDemo::stackVsHeap() {
    std::cout << "\n--- stack vs heap ---\n";

    int onStack = 42;          // lives here, dies when function returns

    int* onHeap = new int(99); // allocated on the heap; survives until delete
    std::cout << "stack: " << onStack << "  heap: " << *onHeap << "\n";

    delete onHeap;             // YOU MUST FREE IT. Forgetting = MEMORY LEAK.
    onHeap = nullptr;          // good hygiene

    // ARRAYS:
    int* arr = new int[5];     // dynamic array on heap
    for (int i = 0; i < 5; ++i) arr[i] = i * i;
    delete[] arr;              // NOTE THE [] — for arrays you MUST use delete[]
                               // Mismatching new/delete and new[]/delete[]
                               // is undefined behavior.
}

// =============================================================================
// 6. REFERENCES
// =============================================================================
// A reference is an ALIAS — another name for an existing variable.
// Syntax: `int& r = x;` declares r as a reference to int, bound to x.
//
// Properties:
//   - Must be initialized at declaration (no "null reference")
//   - Cannot be re-bound to a different variable
//   - Reading/writing r reads/writes x
//
// When to use references vs pointers:
//   - References: when the thing must exist and won't change. Cleaner syntax.
//   - Pointers:   when you need null, re-seating, or arrays.
// =============================================================================
void PointerDemo::references() {
    std::cout << "\n--- references ---\n";

    int x = 5;
    int& r = x;        // r IS x. Not a copy, not a pointer — an alias.

    r = 10;            // changes x to 10 — same memory
    std::cout << "x = " << x << ", r = " << r << "\n";  // both 10

    int y = 99;
    r = y;             // !!! does NOT re-bind r to y.
                       // It assigns y's value (99) into x.
    std::cout << "after r = y: x = " << x << "\n";      // 100? no — 99

    // const reference — common as a function parameter for read-only access:
    const int& cr = x;
    // cr = 5;         // ERROR — can't write through a const reference
    std::cout << "cr = " << cr << "\n";
}

// =============================================================================
// 7. PARAMETER PASSING — the three modes
// =============================================================================
// Functions can take parameters in three ways. Pick based on what you need:
//
//   PASS BY VALUE       void f(Big x)        -- copies x. Cheap for ints,
//                                               EXPENSIVE for big objects.
//   PASS BY POINTER     void f(Big* x)       -- caller passes &thing. Can
//                                               be nullptr. Can re-seat.
//   PASS BY REFERENCE   void f(Big& x)       -- caller passes thing. Cannot
//                                               be null. Cleanest syntax.
//   PASS BY CONST REF   void f(const Big& x) -- read-only, no copy. ★ DEFAULT
//                                               for non-trivial inputs.
// =============================================================================
namespace {  // anonymous namespace — local to this translation unit
    void byValue(int x)        { x = 99;  /* modifies the LOCAL copy */ }
    void byPointer(int* x)     { if (x) *x = 99; /* modifies caller's var */ }
    void byReference(int& x)   { x = 99;  /* modifies caller's var */ }
    void byConstRef(const int& x) {
        // x = 99;  // ERROR — read-only
        std::cout << "  byConstRef sees " << x << "\n";
    }
}

void PointerDemo::parameterPassing() {
    std::cout << "\n--- parameter passing ---\n";

    int a = 1;  byValue(a);     std::cout << "after byValue:     a = " << a << "\n";  // 1
    int b = 1;  byPointer(&b);  std::cout << "after byPointer:   b = " << b << "\n";  // 99
    int c = 1;  byReference(c); std::cout << "after byReference: c = " << c << "\n";  // 99
    int d = 1;  byConstRef(d);
}

// =============================================================================
// 8. SMART POINTERS — the modern way
// =============================================================================
// Raw pointers are dangerous: leaks, double-free, dangling. Smart pointers
// AUTOMATE the cleanup. They use RAII (Resource Acquisition Is Initialization):
// the smart pointer owns the resource; when it goes out of scope, it frees it.
//
//   std::unique_ptr<T>  -- exclusive ownership. Cannot be copied, only moved.
//                          Use this 90% of the time.
//
//   std::shared_ptr<T>  -- shared ownership via reference counting. Multiple
//                          shared_ptrs can point to the same object; the last
//                          one freed deletes the object.
//
//   std::weak_ptr<T>    -- non-owning observer of a shared_ptr. Used to break
//                          circular references.
//
// Java comparison: Java's GC handles all this for you. C++ smart pointers
// give you DETERMINISTIC destruction (you know exactly when cleanup happens),
// which Java's GC cannot promise.
// =============================================================================
void PointerDemo::smartPointers() {
    std::cout << "\n--- smart pointers ---\n";

    // unique_ptr — single owner
    {
        std::unique_ptr<int> u = std::make_unique<int>(42);
        std::cout << "unique_ptr value: " << *u << "\n";
        // std::unique_ptr<int> u2 = u;   // ERROR — cannot copy
        std::unique_ptr<int> u2 = std::move(u);  // OK — TRANSFER ownership
        // u is now empty (nullptr); u2 owns the int
        std::cout << "after move, u is " << (u ? "not null" : "null") << "\n";
    }   // u2 goes out of scope here -> automatically deletes the int. No leak.

    // shared_ptr — counted ownership
    {
        std::shared_ptr<int> s1 = std::make_shared<int>(7);
        std::cout << "use_count: " << s1.use_count() << "\n";   // 1
        {
            std::shared_ptr<int> s2 = s1;     // copying INCREMENTS the count
            std::cout << "use_count: " << s1.use_count() << "\n";   // 2
        }   // s2 dies, count drops to 1
        std::cout << "use_count: " << s1.use_count() << "\n";   // 1
    }   // s1 dies, count drops to 0, the int is freed

    // weak_ptr — non-owning view
    std::shared_ptr<int> sp = std::make_shared<int>(123);
    std::weak_ptr<int>   wp = sp;             // doesn't bump the count
    if (auto locked = wp.lock()) {            // try to get a shared_ptr
        std::cout << "weak ptr saw value: " << *locked << "\n";
    }
    sp.reset();                                // delete the int
    if (wp.expired()) std::cout << "weak ptr correctly reports expired\n";
}

// =============================================================================
// 9. CASTS — static_cast, dynamic_cast, and friends
// =============================================================================
// C++ has FOUR named casts. Use these instead of C-style `(T)x` casts.
//
//   static_cast<T>(x)       -- compile-time cast. Numeric conversions, upcasts,
//                              and downcasts you SWEAR are safe. No runtime check.
//
//   dynamic_cast<T>(x)      -- runtime-checked downcast for polymorphic types.
//                              Returns nullptr if the cast fails (for pointers)
//                              or throws std::bad_cast (for references).
//                              Requires at least one virtual function in the base.
//
//   const_cast<T>(x)        -- adds or removes const. Use sparingly.
//
//   reinterpret_cast<T>(x)  -- bit-level reinterpretation. Dangerous, low-level.
//
// UPCASTING   (Derived* -> Base*)  -- always safe; no cast needed
// DOWNCASTING (Base*    -> Derived*) -- needs static_cast or (safer) dynamic_cast
// =============================================================================
void PointerDemo::casts() {
    std::cout << "\n--- casts ---\n";

    // Numeric conversion
    double d = 3.7;
    int    i = static_cast<int>(d);    // truncates to 3 (no rounding)
    std::cout << "double " << d << " -> int " << i << "\n";

    // Upcast — implicit, no cast needed
    Dog dog;
    Animal* a = &dog;       // Dog* implicitly converts to Animal*
    a->speak();             // Woof! (virtual dispatch)

    // Downcast with dynamic_cast — the SAFE way
    Animal* maybeDog = &dog;
    Dog* d1 = dynamic_cast<Dog*>(maybeDog);
    if (d1) { d1->fetch(); }          // succeeds — it really is a Dog

    Cat cat;
    Animal* maybeCat = &cat;
    Dog* d2 = dynamic_cast<Dog*>(maybeCat);
    if (!d2) std::cout << "dynamic_cast correctly returned nullptr\n";

    // static_cast for downcast — works but UNCHECKED. If you're wrong, UB.
    Dog* d3 = static_cast<Dog*>(maybeDog);    // OK because we know it's a Dog
    d3->fetch();
}

// =============================================================================
// Run all sub-demos in order
// =============================================================================
void PointerDemo::runAll() {
    std::cout << "\n========== LECTURE 2: POINTERS & REFERENCES ==========\n";
    rawPointers();
    pointerArithmetic();
    constAndPointers();
    specialPointers();
    stackVsHeap();
    references();
    parameterPassing();
    smartPointers();
    casts();
}

}   // namespace miniwz
