// =============================================================================
// LECTURE 10: Exception Handling
// =============================================================================
// MENTAL MODEL:
//   Exceptions are an OUT-OF-BAND control flow mechanism for ERROR conditions.
//   Instead of returning an error code (which the caller might forget to
//   check), you THROW an exception. The runtime UNWINDS THE STACK looking
//   for a `catch` block that handles the type. Local objects are destroyed
//   along the way (stack unwinding).
//
// SYNTAX:
//   try   { ...code that might throw...    }
//   throw expr;          // raise an exception
//   catch (Type& e)      { ...handle...    }    // catch by reference!
//   catch (...)          { ...catch-all... }
//
// REGULAR vs EXCEPTIONAL execution flow:
//   Regular: each function returns normally to its caller.
//   Exceptional: throw skips over normal returns until a matching catch is
//   found. If NO matching catch exists, std::terminate() runs and the
//   program dies.
//
// STACK UNWINDING:
//   As the exception propagates up, every local variable in each scope being
//   exited is properly destroyed (their destructors run). This is the key
//   guarantee — exceptions don't leak resources IF you use RAII (smart
//   pointers, container objects). With raw `new`/`delete`, an exception
//   between them WILL LEAK.
//
// CATCH BY REFERENCE:
//   Always `catch (const T& e)`, not `catch (T e)`:
//     - Catching by value SLICES exceptions (loses derived-class info)
//     - Catching by reference works polymorphically
//
// EXCEPTION SPECIFICATION:
//   Old C++:  void f() throw(Bad);  -- "may throw Bad" — DEPRECATED
//   Modern:   void f() noexcept;    -- "promises NOT to throw"
//   `noexcept` lets the compiler optimize and is required on move ops/dtors
//   for some standard library guarantees.
//
// OVERHEAD:
//   - Throwing IS expensive (stack walk, RTTI lookup).
//   - In modern compilers, the "happy path" (no throw) has near-zero overhead.
//   - Lesson: exceptions for EXCEPTIONAL cases, not normal control flow.
//
// CUSTOM EXCEPTIONS:
//   Standard practice: derive from std::exception or std::runtime_error.
//   Override `what()` to return a description.
//
// Java comparison:
//   Java has CHECKED exceptions: the compiler forces you to declare or catch
//   them. C++ has no checked exceptions. Java requires `extends Exception`,
//   C++ doesn't require any base class — but inheriting std::exception is
//   strong convention. C++ catches by reference; Java catches by reference
//   automatically since all objects are references.
// =============================================================================
#ifndef EXCEPTION_DEMO_H
#define EXCEPTION_DEMO_H

#include <iostream>
#include <stdexcept>      // for std::runtime_error
#include <string>

namespace miniwz {

    // --- CUSTOM EXCEPTION CLASS -------------------------------------
    // Inherit from std::runtime_error so we get .what() for free and
    // can be caught by `catch (const std::exception& e)`.
    class InsufficientFundsException : public std::runtime_error {
    private:
        double requested;
        double available;
    public:
        InsufficientFundsException(double req, double avail)
            : std::runtime_error("Insufficient funds"),
              requested(req), available(avail) {}

        double getRequested() const { return requested; }
        double getAvailable() const { return available; }
    };

    // --- A class that demonstrates RAII protection during unwinding ---
    // Its destructor will run automatically when the stack unwinds.
    class ScopeLogger {
        std::string label;
    public:
        ScopeLogger(const std::string& l) : label(l) {
            std::cout << "  [enter " << label << "]\n";
        }
        ~ScopeLogger() {
            std::cout << "  [exit  " << label << "]\n";
        }
    };

    class ExceptionDemo {
    public:
        static void runAll();
    };

}

#endif
