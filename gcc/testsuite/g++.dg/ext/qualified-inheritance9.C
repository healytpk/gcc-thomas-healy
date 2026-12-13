// Qualified inheritance (GNU extension): cvbase_cast removes the
// qualifiers that qualified base-specifiers added, but not those of the
// object, and only in the members and friends of the class that wrote
// the qualified base-specifier.
// { dg-do compile { target c++20 } }
// { dg-options "" }

struct string {
  int member_variable = 0;
  constexpr int get () const { return member_variable; }
  constexpr void put (int i) { member_variable = i; }
};

class eternal_string : public const string {
  friend void friend_fn (eternal_string &);
public:
  constexpr void set (int i) { cvbase_cast<string &> (*this).member_variable = i; }
  constexpr void set2 (int i) { cvbase_cast<string *> (this)->put (i); }
  constexpr void set3 (int i) { __cvbase_cast<string &> (*this).put (i); }
  void lam () { [this] { cvbase_cast<string &> (*this).put (1); } (); }
  struct nested { void f (eternal_string &e) { cvbase_cast<string &> (e).put (1); } };
  template <class T> void tmpl (T i) { cvbase_cast<string &> (*this).put (i); }
  void inst () { tmpl (1); }

  void c1 () const
  {
    cvbase_cast<const string &> (*this);		// OK: keeps the object's const
    cvbase_cast<string &> (*this);	// { dg-error "casts away qualifiers of the object" }
  }
  void c2 ()
  {
    cvbase_cast<string &&> (static_cast<eternal_string &&> (*this));
    cvbase_cast<string &> (eternal_string ());	// { dg-error "rvalue" }
  }
};

void
friend_fn (eternal_string &e)
{
  cvbase_cast<string &> (e).put (1);
}

void
outsider (eternal_string &e)
{
  cvbase_cast<string &> (e);	// { dg-error "only be used in the members and friends" }
  cvbase_cast<const string &> (e);	// OK: removes nothing
  const_cast<string &> (e);	// { dg-error "invalid .const_cast." }
}

consteval int
f ()
{
  eternal_string e;
  e.set (666);
  e.set2 (e.get () + 1);
  e.set3 (e.get () + 1);
  return e.get ();
}
static_assert (f () == 668);

// Only for qualified bases.
struct plain : string { void f () { cvbase_cast<string &> (*this); } };	// { dg-error "not a cv-qualified base" }
struct other {};
struct E2 : const string { void f () { cvbase_cast<other &> (*this); } };	// { dg-error "not a cv-qualified base" }
void g (int *p) { cvbase_cast<int *> (p); }	// { dg-error "invalid .cvbase_cast." }

// Each class removes only the qualifiers it wrote.
struct A { int ai; };
struct B : public const A {
  void f () { cvbase_cast<A &> (*this).ai = 1; }
};
struct C : public const B {
  void f ()
  {
    cvbase_cast<B &> (*this);
    cvbase_cast<const A &> (*this);
    cvbase_cast<A &> (*this);	// { dg-error "only be used in the members and friends" }
  }
};

// Templates.
template <class T> struct ET : public const T {
  void f () { cvbase_cast<T &> (*this).put (2); }
};
template struct ET<string>;
template <class T>
auto h (T &t) -> decltype (cvbase_cast<string &> (t)) { return cvbase_cast<string &> (t); }	// { dg-error "only be used" }
void use_h (eternal_string &e) { h (e); }	// { dg-error "no matching" }
