// cvbase_cast is a keyword in every C++ mode.
// { dg-do compile { target c++11 } }
// { dg-options "-std=c++20 -pedantic-errors" }

struct S { int i; };
struct D : const S { void f () { cvbase_cast<S &> (*this).i = 1; } };
int cvbase_cast = 1;		// { dg-error "expected" }
int __cvbase_cast = 1;		// OK: not a keyword
