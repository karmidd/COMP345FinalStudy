// =============================================================================
// LECTURE 9: Money — implementation of free (friend) operators
// =============================================================================
#include "Money.h"

namespace miniwz {

// --- friend operator<< ------------------------------------------------------
// Defined as a free function (no Money:: prefix) because it's NOT a member.
// It IS a friend, so it can access m.cents and m.currency directly.
std::ostream& operator<<(std::ostream& os, const Money& m) {
    long whole = m.cents / 100;
    long frac  = (m.cents < 0 ? -m.cents : m.cents) % 100;
    os << whole << ".";
    if (frac < 10) os << "0";
    os << frac << " " << m.currency;
    return os;
}

// --- free operator* with int on the LEFT -----------------------------------
// The signature `int * Money` means the LEFT operand is int. A member operator
// would require the LEFT operand to be Money — impossible. So this MUST be a
// free function. We made it a friend to read m.cents.
//
// (We could also have made it not-a-friend by using the public getCents().
//  Friend is convenient when access through public methods would be awkward.)
Money operator*(int n, const Money& m) {
    return Money(n * m.cents, m.currency);
}

}   // namespace miniwz
