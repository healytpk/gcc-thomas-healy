// cvbase_cast is a GNU keyword: with -std=c++NN only __cvbase_cast is
// available, and cvbase_cast is an ordinary identifier.
// { dg-do compile { target c++11 } }
// { dg-options "-std=c++20" }

int cvbase_cast = 1;
struct S { int i; };
struct D : const S { void f () { __cvbase_cast<S &> (*this).i = 1; } };
