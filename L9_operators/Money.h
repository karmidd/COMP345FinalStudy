// =============================================================================
// LECTURE 9: Operator Overloading
// =============================================================================
// CONCEPT: C++ lets you give MEANING to operators (+, -, ==, <<, [], etc) for
// your own types. This is syntactic sugar — `a + b` is just `operator+(a, b)`.
//
// Operators can be defined two ways:
//   1. AS A MEMBER FUNCTION: `T T::operator+(const T& other) const;`
//      The left operand IS *this. Right operand is the parameter.
//   2. AS A FREE (NON-MEMBER) FUNCTION: `T operator+(const T& a, const T& b);`
//      Both operands are parameters. May or may not be a friend.
//
// WHY USE FREE OPERATORS?
//   When the LEFT operand isn't your class. Example: `std::cout << myObj`
//   has cout (an ostream) on the left. You can't add a method to ostream,
//   so operator<< MUST be a free function. Often a friend so it can read
//   private members.
//
//   Also: free operators allow IMPLICIT CONVERSION on BOTH sides:
//       Money m;  m + 5     -- works either as member or free
//       5 + m              -- works ONLY as free function (member would
//                             require 5 to be a Money, but member ops can't
//                             convert the LHS — only RHS via param)
//
// WHICH OPERATORS MUST BE MEMBERS?
//   = (assignment)   [] (subscript)  () (call)  -> (arrow)
//   These four are language-mandated members. Everything else is your choice.
//
// LIMITATIONS:
//   - Cannot create new operators (no `**`).
//   - Cannot change precedence or associativity.
//   - Cannot overload `.` `::` `?:` `sizeof` and a few others.
//   - At least one operand must be a user-defined type (you can't
//     redefine `int + int`).
//
// Java comparison: Java has NO operator overloading at all (except `+` for
// strings, which is built-in). You write `a.add(b)` instead. That's why C++
// code can be more concise but also harder to read when overloads are abused.
// =============================================================================
#ifndef MONEY_H
#define MONEY_H

#include <iostream>
#include <string>

namespace miniwz {

    class Money {
    private:
        long cents;                  // store as cents to avoid float errors
        std::string currency;
    public:
        Money(long c = 0, const std::string& cur = "CAD")
            : cents(c), currency(cur) {}

        long getCents() const { return cents; }
        const std::string& getCurrency() const { return currency; }

        // ====================================================================
        // ARITHMETIC OPERATORS — as members
        // ====================================================================
        // `const` after the parameter list = "this method doesn't modify *this"
        // Why return BY VALUE (Money), not by reference? Because the result is
        // a NEW object — returning a reference would be a reference to a
        // local, which would dangle.
        Money operator+(const Money& other) const {
            // (real code would check currencies match; skipping for brevity)
            return Money(cents + other.cents, currency);
        }
        Money operator-(const Money& other) const {
            return Money(cents - other.cents, currency);
        }

        // ====================================================================
        // COMPOUND ASSIGNMENT — modifies *this, returns by reference
        // ====================================================================
        // Convention: return *this so you can chain (a += b += c).
        // Note return type is `Money&` (reference) — we're handing back the
        // SAME object, not a copy.
        Money& operator+=(const Money& other) {
            cents += other.cents;
            return *this;            // *this dereferences the `this` pointer
                                     // to give us the actual object
        }

        // ====================================================================
        // COMPARISON — usually members or friends, returning bool
        // ====================================================================
        bool operator==(const Money& other) const {
            return cents == other.cents && currency == other.currency;
        }
        bool operator!=(const Money& other) const { return !(*this == other); }
        bool operator< (const Money& other) const { return cents <  other.cents; }
        bool operator> (const Money& other) const { return other < *this; }

        // ====================================================================
        // ASSIGNMENT OPERATOR — a refresher (full version was in Lecture 4)
        // ====================================================================
        // Because Money has no pointer members, the COMPILER-GENERATED
        // operator= would actually be fine. But here's the explicit form so
        // we hit the four exam-relevant points:
        //   1. self-assignment check
        //   2. release old resources (n/a here — no pointers)
        //   3. copy each member
        //   4. return *this BY REFERENCE for chaining (a = b = c)
        Money& operator=(const Money& other) {
            if (this == &other) return *this;     // 1. self-check
            cents    = other.cents;               // 3. copy members
            currency = other.currency;
            return *this;                          // 4. enable chaining
        }

        // ====================================================================
        // SUBSCRIPT [] — must be a member. Often comes in two flavors:
        //   non-const version: returns T& so caller can write
        //   const version: returns const T& or T for read-only access
        // (Money has no array, so we make [] return a 'digit' for fun)
        // ====================================================================
        int operator[](size_t i) const {
            // returns the i-th decimal digit of cents (0 = ones)
            long x = cents;
            for (size_t k = 0; k < i; ++k) x /= 10;
            return static_cast<int>(x % 10);
        }

        // ====================================================================
        // INCREMENT — both prefix and postfix
        // ====================================================================
        // PREFIX  (++m): no parameter,  returns Money& (the new value)
        // POSTFIX (m++): dummy int param to disambiguate, returns Money (old)
        //
        // Postfix is generally LESS efficient (must save a copy of the old
        // value). Prefer prefix when you don't need the old value.
        Money& operator++()    { ++cents; return *this; }       // ++m
        Money  operator++(int) { Money old(*this); ++cents; return old; }  // m++

        // ====================================================================
        // FRIENDS ★ WEAK AREA — declared inside the class body
        // ====================================================================
        // operator<< CAN'T be a member (left operand is ostream, not Money).
        // We declare it `friend` so it can read `cents` and `currency` directly.
        friend std::ostream& operator<<(std::ostream& os, const Money& m);

        // operator* with int on the LEFT must be a free function. We make it
        // a friend so it can access private members.
        friend Money operator*(int n, const Money& m);

        // -------------------------------------------------------------------
        // RECAP OF FRIEND RULES (also in Lecture 4):
        //   - friendship is GRANTED by the class with private data
        //   - NOT inherited:    friend of Base is NOT a friend of Derived
        //   - NOT transitive:   friend of friend is NOT a friend
        //   - NOT reciprocal:   X's friend Y can see X's privates, but X
        //                       cannot see Y's unless Y also says so
        //   - placement (public/private section) doesn't matter — same effect
        // -------------------------------------------------------------------

        // ====================================================================
        // operator new and operator delete (advanced — covered in slides)
        // ====================================================================
        // You can override how memory allocation happens for your class.
        // Useful for memory pools, debugging allocations, etc.
        // The signature is fixed:
        static void* operator new(size_t size) {
            std::cout << "[Money::new] allocating " << size << " bytes\n";
            return ::operator new(size);    // delegate to global operator new
        }
        static void operator delete(void* ptr) noexcept {
            std::cout << "[Money::delete] freeing memory\n";
            ::operator delete(ptr);
        }
    };

}

#endif
