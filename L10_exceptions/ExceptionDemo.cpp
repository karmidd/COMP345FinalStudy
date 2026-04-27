// =============================================================================
// LECTURE 10: Exception Handling — full demo
// =============================================================================
#include "ExceptionDemo.h"

namespace miniwz {

namespace {  // local helpers — anonymous namespace = file-private

    // A function deep in the call stack that throws.
    void withdraw(double amount, double balance) {
        ScopeLogger sl("withdraw()");           // RAII guard
        std::cout << "  trying to withdraw $" << amount << "\n";
        if (amount > balance) {
            // throw constructs an exception object, then begins stack unwind
            throw InsufficientFundsException(amount, balance);
        }
        std::cout << "  withdrawal OK\n";
    }

    // An intermediate function that does NOT catch — exception passes through.
    // Its ScopeLogger destructor still runs during unwinding.
    void processTransaction(double amount, double balance) {
        ScopeLogger sl("processTransaction()");
        withdraw(amount, balance);
        std::cout << "  (this line is skipped if withdraw threw)\n";
    }

}   // anonymous namespace

void ExceptionDemo::runAll() {
    std::cout << "\n========== LECTURE 10: EXCEPTIONS ==========\n";

    // --- 1. Happy path: no exception thrown ----------------------
    std::cout << "\n[case 1: enough funds]\n";
    try {
        processTransaction(50.0, 100.0);
    } catch (const std::exception& e) {
        std::cout << "  caught: " << e.what() << "\n";
    }

    // --- 2. Exception path: stack unwinds, scope destructors run --
    std::cout << "\n[case 2: insufficient funds — watch the [exit] order]\n";
    try {
        ScopeLogger outer("try-block");
        processTransaction(500.0, 100.0);
        std::cout << "  (this line is skipped)\n";
    }
    catch (const InsufficientFundsException& e) {
        // SPECIFIC CATCH — matches our custom type before the generic one
        std::cout << "  caught InsufficientFunds: requested $"
                  << e.getRequested() << ", had $" << e.getAvailable() << "\n";
    }
    catch (const std::exception& e) {
        // GENERIC CATCH — would match anything derived from std::exception
        std::cout << "  caught std::exception: " << e.what() << "\n";
    }
    catch (...) {
        // CATCH-ALL — last resort. Loses the exception object.
        std::cout << "  caught unknown\n";
    }

    // --- 3. Order of catch blocks matters ------------------------
    // Catch blocks are tried IN ORDER. If you put `catch (std::exception&)`
    // BEFORE `catch (InsufficientFundsException&)`, the more general one
    // would match first and the specific one would never run. Some compilers
    // warn about this. Always: SPECIFIC FIRST, GENERAL LAST.

    // --- 4. Re-throwing -----------------------------------------
    std::cout << "\n[case 4: re-throw]\n";
    try {
        try {
            throw InsufficientFundsException(999, 0);
        } catch (const std::exception& e) {
            std::cout << "  inner caught, re-throwing...\n";
            throw;            // bare `throw;` re-throws the SAME object
                              // (preserves the original type — important!)
        }
    } catch (const InsufficientFundsException& e) {
        std::cout << "  outer caught the re-throw, type preserved\n";
    }

    // --- 5. RAII protects from leaks during unwinding -----------
    std::cout << "\n[case 5: RAII vs raw new]\n";
    try {
        // BAD pattern (commented out — would leak if throw happens between):
        //   int* p = new int(42);
        //   maybeThrow();        // if this throws, p is LEAKED
        //   delete p;
        //
        // GOOD pattern:
        //   std::unique_ptr<int> p = std::make_unique<int>(42);
        //   maybeThrow();        // if it throws, ~unique_ptr runs and frees
        // (See Lecture 2 for smart pointers)
        std::cout << "  use smart pointers / containers => no leaks on throw\n";
    } catch (...) {}

    // --- 6. noexcept --------------------------------------------
    // A function marked noexcept promises not to throw.
    // If it does throw anyway, std::terminate() runs immediately.
    auto safe = []() noexcept {
        return 42;
    };
    std::cout << "  noexcept lambda returns " << safe() << "\n";
}

}   // namespace miniwz
