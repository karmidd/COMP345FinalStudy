// =============================================================================
// LECTURE 11: Templates demo
// =============================================================================
#include "Templates.h"
#include "TemplateDemo.h"
#include <string>

namespace miniwz {

void TemplateDemo::runAll() {
    std::cout << "\n========== LECTURE 11: TEMPLATES ==========\n";

    // --- Function template -----------------------------------------
    std::cout << "\n[function template myMax]\n";
    std::cout << "myMax<int>(3, 7)         = " << myMax<int>(3, 7) << "\n";
    std::cout << "myMax(3.5, 2.1)          = " << myMax(3.5, 2.1) << "\n";
    // The compiler can DEDUCE T from the arguments; you don't always need <T>.
    std::cout << "myMax(string, string)    = "
              << myMax<std::string>("apple", "banana") << "\n";

    // --- Class template Box<T> ------------------------------------
    std::cout << "\n[class template Box]\n";
    Box<int>    bi(42);
    Box<double> bd(3.14);
    Box<std::string> bs("hello");

    std::cout << "Box<int>::get()    = " << bi.get() << "\n";
    std::cout << "Box<double>::get() = " << bd.get() << "\n";
    std::cout << "Box<string>::get() = " << bs.get() << "\n";

    // Each instantiation has its OWN static counter:
    Box<int>    bi2(99);
    std::cout << "Box<int>::counter    = " << Box<int>::getCount() << "\n";    // 2
    std::cout << "Box<double>::counter = " << Box<double>::getCount() << "\n"; // 1
    // Different types, different counters — KEY POINT.

    // --- Explicit specialization ----------------------------------
    std::cout << "\n[Box<bool> specialization]\n";
    Box<bool> bb(true);
    bool v = bb.get();        // calls the SPECIALIZED version (prints message)
    std::cout << "value: " << v << "\n";

    // --- Pair (multi-parameter) -----------------------------------
    std::cout << "\n[multi-parameter template Pair]\n";
    Pair<std::string, int> ageOf("Karima", 22);
    std::cout << ageOf.first << " is " << ageOf.second << "\n";

    // --- Custom smart pointer -------------------------------------
    std::cout << "\n[MyUniquePtr]\n";
    {
        MyUniquePtr<int> p(new int(123));
        std::cout << "*p = " << *p << "\n";
        if (p) std::cout << "p is non-null\n";

        // MyUniquePtr<int> q = p;   // ERROR — copying disabled (= delete)
    }   // p destroyed here -> destructor deletes the int automatically
    std::cout << "MyUniquePtr scope exited (int was freed)\n";
}

}   // namespace miniwz
