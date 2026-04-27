// =============================================================================
// LECTURE 4: Multiple Inheritance, the Diamond Problem, and Virtual Inheritance
// =============================================================================
// THE DIAMOND PROBLEM:
//
//          Person
//         /      \
//      Student   Employee
//         \      /
//        TeachingAssistant
//
// If Student and Employee both inherit from Person, and TA inherits from
// both Student and Employee — THEN a TA object would have TWO Person
// sub-objects. Calls like ta.getName() would be AMBIGUOUS, and you'd waste
// memory storing the same name twice.
//
// SOLUTION: VIRTUAL INHERITANCE.
//   Mark the inheritance from Person as `virtual` in Student and Employee.
//   This tells the compiler "share a single Person sub-object across the
//   diamond, no matter how many paths lead to it".
//
// Java comparison: Java disallows multiple INHERITANCE OF CLASSES entirely
// to avoid this problem. Java only allows multiple inheritance of INTERFACES,
// where there's no state to duplicate. So Java has no diamond problem at the
// class level — but neither does it have C++'s flexibility.
// =============================================================================
#ifndef DIAMOND_DEMO_H
#define DIAMOND_DEMO_H

#include <string>
#include <iostream>

namespace miniwz {

    // The shared base. Note `virtual` will be on the DERIVED side, not here.
    class Person {
    protected:
        std::string name;
    public:
        Person(const std::string& n) : name(n) {
            std::cout << "[Person ctor] " << name << "\n";
        }
        const std::string& getName() const { return name; }
        virtual ~Person() { std::cout << "[Person dtor]\n"; }
    };

    // `virtual public Person` — KEY KEYWORD. Without it, this would create
    // a separate Person sub-object inside any further-derived class.
    class Student : virtual public Person {
    public:
        Student(const std::string& n) : Person(n) {
            std::cout << "[Student ctor]\n";
        }
        ~Student() override { std::cout << "[Student dtor]\n"; }
    };

    class Employee : virtual public Person {
    public:
        Employee(const std::string& n) : Person(n) {
            std::cout << "[Employee ctor]\n";
        }
        ~Employee() override { std::cout << "[Employee dtor]\n"; }
    };

    // The diamond's bottom — inherits from both.
    // KEY RULE: with virtual inheritance, the MOST-DERIVED class is responsible
    // for calling the virtual base's constructor. Student and Employee's calls
    // to Person(...) are IGNORED when there's a class below them; only TA's
    // direct call to Person(...) actually runs.
    class TeachingAssistant : public Student, public Employee {
    public:
        TeachingAssistant(const std::string& n)
            : Person(n),       // ★ TA itself initializes the shared Person
              Student(n),      // these Person(n) calls inside Student/Employee
              Employee(n)      // are *ignored* because of virtual inheritance
        {
            std::cout << "[TA ctor]\n";
        }
        ~TeachingAssistant() override { std::cout << "[TA dtor]\n"; }
    };

    class DiamondDemo {
    public:
        static void runAll();
    };

}

#endif
