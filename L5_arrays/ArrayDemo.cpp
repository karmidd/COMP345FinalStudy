// =============================================================================
// LECTURE 5: Arrays and STL
// =============================================================================
#include "ArrayDemo.h"
#include <iostream>
#include <array>     // std::array — static-size array class
#include <vector>    // std::vector — dynamic array
#include <list>      // std::list — doubly-linked list
#include <map>       // std::map — sorted associative container

namespace miniwz {

// =============================================================================
// 1. STATIC (stack-allocated) ARRAYS
// =============================================================================
// Memory layout: contiguous, on the stack, fixed size known at compile time.
// Java comparison: Java arrays are always heap objects with a `.length` field.
// C-style arrays have NO .length — you must track size yourself.
void ArrayDemo::staticArrays() {
    std::cout << "\n--- static arrays ---\n";

    int a[5] = {10, 20, 30, 40, 50};   // size MUST be compile-time constant
    int n = sizeof(a) / sizeof(a[0]);  // common idiom to get array length
                                       // works ONLY before array decay

    for (int i = 0; i < n; ++i) std::cout << a[i] << " ";
    std::cout << "\n";

    // 2D array — array of arrays
    int grid[2][3] = {
        {1, 2, 3},
        {4, 5, 6}
    };
    std::cout << "grid[1][2] = " << grid[1][2] << "\n";   // 6
}

// =============================================================================
// 2. DYNAMIC (heap-allocated) ARRAYS
// =============================================================================
void ArrayDemo::dynamicArrays() {
    std::cout << "\n--- dynamic arrays ---\n";

    int n = 5;                    // size CAN be a runtime value
    int* arr = new int[n];         // allocate n ints on the heap

    for (int i = 0; i < n; ++i) arr[i] = i * 10;
    for (int i = 0; i < n; ++i) std::cout << arr[i] << " ";
    std::cout << "\n";

    delete[] arr;                  // ★ must use delete[] for arrays
                                   // delete (no []) for single objects from new
                                   // Mismatching them = undefined behavior.
}

// =============================================================================
// 3. ARRAY DECAY into a pointer
// =============================================================================
// When you pass an array to a function (or assign to a pointer), it DECAYS
// into a pointer to its first element. The size info is LOST.
//
// This is why C-style functions take a separate `size` parameter:
//   void print(int* arr, int size);
// =============================================================================
namespace {
    // These two signatures are EQUIVALENT after decay:
    //    void show(int arr[5])   <-- the [5] is just decoration, ignored
    //    void show(int arr[])    <-- equivalent
    //    void show(int* arr)     <-- this is what the compiler sees
    void show(int arr[], int size) {
        // sizeof(arr) here is sizeof(int*) — usually 8, NOT 5*sizeof(int).
        // The size info was lost on decay. That's why we pass `size` explicitly.
        for (int i = 0; i < size; ++i) std::cout << arr[i] << " ";
        std::cout << "\n";
    }
}

void ArrayDemo::arrayDecay() {
    std::cout << "\n--- array decay ---\n";
    int local[5] = {1, 2, 3, 4, 5};
    std::cout << "sizeof(local) inside this function = "
              << sizeof(local) << " bytes (5 ints, before decay)\n";
    show(local, 5);   // local decays to int* here
}

// =============================================================================
// 4. STL CONTAINERS — modern, safer alternatives
// =============================================================================
// The STL gives you containers that:
//   - know their own size
//   - manage their own memory
//   - work with iterators and algorithms
//
// Key containers:
//   std::array<T, N>   -- static-size array, but with .size(), iterators, etc
//   std::vector<T>     -- dynamic array; the workhorse
//   std::list<T>       -- doubly-linked list
//   std::map<K, V>     -- sorted key-value (red-black tree)
//   std::unordered_map -- hash map
//
// Java comparison:
//   std::vector       ≈ ArrayList<T>
//   std::list         ≈ LinkedList<T>
//   std::map          ≈ TreeMap<K,V>
//   std::unordered_map ≈ HashMap<K,V>
// =============================================================================
void ArrayDemo::stlContainers() {
    std::cout << "\n--- STL containers ---\n";

    // std::array — fixed size known at compile time, but with full STL interface
    std::array<int, 4> sa = {1, 2, 3, 4};
    std::cout << "std::array size = " << sa.size() << "\n";

    // std::vector — dynamic array, can grow
    std::vector<int> v = {10, 20, 30};
    v.push_back(40);                 // grows the vector
    std::cout << "vector: ";
    for (int x : v) std::cout << x << " ";   // RANGE-FOR loop (C++11)
    std::cout << "\n";

    // std::map — sorted key->value
    std::map<std::string, int> ages;
    ages["Karima"] = 22;             // insert via [] operator
    ages["Bob"]    = 30;
    for (const auto& [name, age] : ages) {   // STRUCTURED BINDING (C++17)
        std::cout << name << " -> " << age << "\n";
    }
}

// =============================================================================
// 5. ITERATORS — generalized "pointers" into containers
// =============================================================================
// An iterator is an object that points into a container. You advance it
// with ++, dereference it with *, and compare with == / !=.
//
// Every container exposes:
//   .begin()  -- iterator to first element
//   .end()    -- iterator ONE PAST the last element (sentinel)
//
// So `it != container.end()` is the standard loop condition.
//
// Java comparison: Java's Iterator<T> has hasNext() / next(). The C++ style
// `it != end()` is structurally similar but uses operators instead.
// =============================================================================
void ArrayDemo::iterators() {
    std::cout << "\n--- iterators ---\n";

    std::vector<int> v = {5, 6, 7, 8};

    // Classic iterator loop:
    for (std::vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // Same loop, modern style with `auto`:
    for (auto it = v.begin(); it != v.end(); ++it) std::cout << *it << " ";
    std::cout << "\n";

    // Range-for is just syntactic sugar over begin/end:
    for (int x : v) std::cout << x << " ";
    std::cout << "\n";

    // const iterator — can read but not write:
    for (auto it = v.cbegin(); it != v.cend(); ++it) {
        // *it = 99;  // ERROR — const iterator
        std::cout << *it << " ";
    }
    std::cout << "\n";
}

void ArrayDemo::runAll() {
    std::cout << "\n========== LECTURE 5: ARRAYS & STL ==========\n";
    staticArrays();
    dynamicArrays();
    arrayDecay();
    stlContainers();
    iterators();
}

}   // namespace miniwz
