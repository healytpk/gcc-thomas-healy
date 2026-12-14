// { dg-do compile { target c++20 } }
// { dg-require-effective-target cxx11_abi }

// An array must end with a null character.

#include <string>

constexpr char not_terminated[3] = { 'a', 'b', 'c' };
constexpr std::eternal_string e(not_terminated); // { dg-error "in 'constexpr' expansion" }

// { dg-error "non-'constexpr' function" "" { target *-*-* } 0 }
// { dg-prune-output "__glibcxx_assert" }
