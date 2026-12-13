// Qualified inheritance (GNU extension): volatile, const volatile,
// indirect bases, templates and parsing.
// { dg-do compile { target c++11 } }
// { dg-options "" }

struct B {
  int i;
  void m ();
  void mc () const;
  void mv () volatile;
  void mcv () const volatile;
};

struct V : public volatile B {};
struct CV : private const volatile B { void f (); };
struct C : const public B {};		// qualifier before access: OK
struct C2 : const B {};			// no access-specifier: OK
struct D : public C {};			// B is const via C

void
test (V &v, D &d, C2 &c2)
{
  v.mv ();
  v.mcv ();
  v.m ();			// { dg-error "discards qualifiers" }
  v.mc ();			// { dg-error "discards qualifiers" }
  volatile B &vb = v;
  B &b1 = v;			// { dg-error "binding reference" }
  const B &b2 = v;		// { dg-error "binding reference" }

  d.mc ();
  d.m ();			// { dg-error "discards qualifiers" }
  const B &cb = d;
  B &b3 = d;			// { dg-error "binding reference" }
  C &c = d;
  d.i = 0;			// { dg-error "read-only" }

  c2.mc ();
  c2.m ();			// { dg-error "discards qualifiers" }
}

void
CV::f ()
{
  mcv ();
  mc ();			// { dg-error "discards qualifiers" }
  mv ();			// { dg-error "discards qualifiers" }
  const volatile B &b = *this;
  const B &b2 = *this;		// { dg-error "binding reference" }
}

// Templates.
template <class T> struct E : public const T { void g () { this->m (); } };	// { dg-error "discards qualifiers" }
template <class T> struct F : public T {};
template <class... Ts> struct P : public const Ts... {};
struct A { void am (); };

void
test_templates ()
{
  E<B> e;
  e.mc ();
  e.m ();			// { dg-error "discards qualifiers" }
  e.g ();
  F<const B> f;			// DR 484: qualifiers from a typedef or
  f.m ();			// template argument are ignored.
  B &fb = f;
  P<B, A> p;
  p.mc ();
  p.m ();			// { dg-error "discards qualifiers" }
  p.am ();			// { dg-error "discards qualifiers" }
}

typedef const B CB;
struct T : CB {};		// DR 484: ignored
void
test_typedef (T &t)
{
  t.m ();
  B &b = t;
}

struct Dup : const const B {};	// { dg-error "duplicate" }
struct Virt : virtual const B {};	// { dg-message "sorry, unimplemented" }

// A using-declaration does not make a non-const member function of a
// const base callable.
struct U : public const B {
  using B::m;
  using B::mc;
};
void
test_using (U &u)
{
  u.mc ();
  u.m ();			// { dg-error "discards qualifiers of its base class" }
}

// A qualified base that cannot be assigned at all still makes the
// implicit assignment operator deleted.
struct NoAssign { NoAssign &operator= (const NoAssign &) = delete; };
struct ND : public const NoAssign {};	// { dg-message "implicitly deleted|use of deleted" }
void
test_noassign (ND &a, const ND &b)
{
  a = b;			// { dg-error "deleted" }
}

// Neither copy assignment is trivial: the base is skipped or assigned
// with a const assignment operator, not copied bitwise.
struct Triv { int i; };
struct DT : public const Triv { int j; };
static_assert (!__is_trivially_assignable (DT &, const DT &), "");
static_assert (__is_assignable (DT &, const DT &), "");
static_assert (__is_trivially_constructible (DT, const DT &), "");
