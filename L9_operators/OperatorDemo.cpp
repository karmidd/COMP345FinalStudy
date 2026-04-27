// =============================================================================
// LECTURE 9: Operator Overloading — driver demo
// =============================================================================
#include "OperatorDemo.h"
#include "Money.h"

namespace miniwz {

void OperatorDemo::runAll() {
    std::cout << "\n========== LECTURE 9: OPERATOR OVERLOADING ==========\n";

    Money a(1050);              // $10.50
    Money b(225);               // $2.25

    // Member operators
    std::cout << "a = " << a << "\n";              // friend operator<<
    std::cout << "b = " << b << "\n";
    std::cout << "a + b = " << (a + b) << "\n";    // member operator+
    std::cout << "a - b = " << (a - b) << "\n";    // member operator-

    Money c;
    c += a;                                         // operator+=
    std::cout << "c after += a: " << c << "\n";

    // Comparison
    std::cout << "a > b? "  << (a > b)  << "\n";   // 1 (true)
    std::cout << "a == b? " << (a == b) << "\n";   // 0

    // Free / friend operator with int on the LEFT
    Money d = 3 * a;                                // calls free operator*
    std::cout << "3 * a = " << d << "\n";          // $31.50

    // Subscript
    std::cout << "digits of " << a << ": ";
    std::cout << a[0] << a[1] << a[2] << a[3] << "\n";  // 0501

    // Pre/post increment
    Money e(100);
    Money f = e++;        // postfix: f gets old e (100), then e becomes 101
    Money g = ++e;        // prefix:  e becomes 102, g gets new e (102)
    std::cout << "e = " << e << ", f = " << f << ", g = " << g << "\n";

    // Self-assignment safety (operator=)
    a = a;                // no crash thanks to self-check

    // Custom new/delete
    std::cout << "[heap-allocate Money]\n";
    Money* hp = new Money(99999, "USD");        // calls Money::operator new
    std::cout << "*hp = " << *hp << "\n";
    delete hp;                                  // calls Money::operator delete
}

}   // namespace miniwz
