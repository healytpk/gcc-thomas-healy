// Qualified inheritance (GNU extension) is diagnosed with -pedantic.
// { dg-do compile }
// { dg-options "-pedantic" }

struct B {};
struct D : public const B {};	// { dg-warning "ISO C\\+\\+ forbids cv-qualifiers in a base-specifier" }
