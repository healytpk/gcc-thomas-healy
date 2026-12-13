// Qualified inheritance: cvbase_cast removes the qualifiers that
// qualified inheritance added (to a direct or indirect base), never those
// of the object, and only in a non-static member function, on an object
// of that member function's class; it can cast away const only in a
// non-const member function and volatile only in a non-volatile one.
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
  constexpr eternal_string () { cvbase_cast<string &> (*this).put (1); }	// constructors too
  constexpr ~eternal_string () { cvbase_cast<string &> (*this).put (0); }
  constexpr void set (int i) { cvbase_cast<string &> (*this).member_variable = i; }
  constexpr void set2 (int i) { cvbase_cast<string *> (this)->put (i); }
  void other (eternal_string &e) { cvbase_cast<string &> (e).put (1); }
  void lam () { [this] { cvbase_cast<string &> (*this).put (1); } (); }
  template <class T> void tmpl (T i) { cvbase_cast<string &> (*this).put (i); }
  void inst () { tmpl (1); }
  void rv () { cvbase_cast<string &&> (static_cast<eternal_string &&> (*this)); }

  void c1 () const { cvbase_cast<string &> (*this); }	// { dg-error "cannot cast away .const. in a .const. member function" }
  void c1b () const { cvbase_cast<const string &> (*this); }	// OK: nothing cast away
  void c2 () volatile { cvbase_cast<volatile string &> (*this).member_variable = 2; }	// OK: const in a volatile function
  void c3 () const { [this] { cvbase_cast<string &> (*this); } (); }	// { dg-error "cannot cast away .const." }
  void c4 () const & { cvbase_cast<string &> (*this); }	// { dg-error "cannot cast away .const." }
  void c5 (eternal_string &e) const { cvbase_cast<string &> (e); }	// { dg-error "cannot cast away .const." }
  void r1 () & { cvbase_cast<string &> (*this); }	// OK: ref-qualifier only
  static void s (eternal_string &e) { cvbase_cast<string &> (e); }	// { dg-error "non-static member function" }
  void ce (const eternal_string &e) { cvbase_cast<string &> (e); }	// { dg-error "casts away qualifiers of the object" }
  void ce2 (const eternal_string &e) { cvbase_cast<const string &> (e); }
  void tmp () { cvbase_cast<string &> (eternal_string ()); }	// { dg-error "rvalue" }
  struct nested {
    void f (eternal_string &e) { cvbase_cast<string &> (e); }	// { dg-error "only be applied to an object of type" }
  };
};

void
friend_fn (eternal_string &e)
{
  cvbase_cast<string &> (e);	// { dg-error "non-static member function" }
}

void
outsider (eternal_string &e)
{
  cvbase_cast<const string &> (e);	// { dg-error "non-static member function" }
}

struct unrelated {
  void f (eternal_string &e) { cvbase_cast<string &> (e); }	// { dg-error "only be applied to an object of type" }
};

consteval int
f ()
{
  eternal_string e;
  e.set (666);
  e.set2 (e.get () + 1);
  return e.get ();
}
static_assert (f () == 667);

// Only for bases with qualified inheritance on the path.
struct plain : string { void f () { cvbase_cast<string &> (*this); } };	// { dg-error "not a cv-qualified base" }
struct other {};
struct E2 : const string { void f () { cvbase_cast<other &> (*this); } };	// { dg-error "not a cv-qualified base" }
struct E3 : const string { void f (int *p) { cvbase_cast<int *> (p); } };	// { dg-error "invalid .cvbase_cast." }

// The base need not be a direct base, and all the qualifiers of
// qualified inheritance on the path are removed.
struct A { int ai; };
struct AB : A {};
struct B : public const AB {
  void f () { cvbase_cast<A &> (*this).ai = 1; }	// A is const via AB
};
struct C : public const B {
  void f ()
  {
    cvbase_cast<B &> (*this);
    cvbase_cast<A &> (*this).ai = 2;
  }
};
struct V : public volatile B {
  void f () { cvbase_cast<A &> (*this).ai = 3; }	// removes const and volatile
};

// Templates.
template <class T> struct ET : public const T {
  void f () { cvbase_cast<T &> (*this).put (2); }
  void g () const { cvbase_cast<T &> (*this); }	// { dg-error "cannot cast away .const." }
};
template struct ET<string>;

// Const may be cast away in a volatile member function, and volatile in
// a const member function.
struct CV : public const volatile string {
  int f () const { return cvbase_cast<const string &> (*this).get (); }	// OK
  void g () volatile { cvbase_cast<volatile string &> (*this).member_variable = 1; }	// OK
  void g2 (CV &o) volatile { cvbase_cast<string &> (o).put (1); }	// { dg-error "cannot cast away .volatile. in a .volatile. member function" }
  void h () const { cvbase_cast<volatile string &> (*this); }	// { dg-error "cannot cast away .const." }
  void i () volatile { cvbase_cast<const string &> (*this); }	// { dg-error "cannot cast away .volatile." }
  void j () const volatile { const volatile string *p = &cvbase_cast<const volatile string &> (*this); (void) p; }	// OK: nothing cast away
  void k () const volatile { cvbase_cast<const string &> (*this); }	// { dg-error "cannot cast away .volatile." }
  void l () { cvbase_cast<string &> (*this).put (1); }	// OK
};
