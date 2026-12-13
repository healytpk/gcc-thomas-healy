// Qualified inheritance is accepted without a diagnostic even with
// -pedantic-errors, and __cpp_qualified_inheritance is defined.
// { dg-do compile }
// { dg-options "-pedantic-errors" }

#ifndef __cpp_qualified_inheritance
#error __cpp_qualified_inheritance not defined
#elif __cpp_qualified_inheritance != 202612L
#error bad __cpp_qualified_inheritance value
#endif

struct B { int i; };
struct D : public const B {};
