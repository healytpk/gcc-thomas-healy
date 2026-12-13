// Qualified inheritance (GNU extension): the qualifiers of a base-specifier
// don't apply within the class that wrote it (its member functions,
// nested classes, lambdas in them, and friends), but do apply elsewhere,
// including in classes derived from it.
// { dg-do compile { target c++11 } }
// { dg-options "" }

struct string {
  int len;
  void append (const char *);
  int size () const;
};

class eternal_string : public const string {
  friend void friend_fn (eternal_string &);
  friend struct friend_class;
public:
  void m1 () { append ("x"); len = 1; }
  void m2 () { [this] { append ("x"); string &r = *this; } (); }
  static void s (eternal_string &e) { e.append ("x"); string *p = &e; }
  struct nested {
    void f (eternal_string &e) { e.append ("x"); e.len = 2; }
  };
  template <class T> void t (T x) { append (x); }
  void inst () { t ("x"); }
  void other (eternal_string &e) { e.append ("x"); }
};

void
friend_fn (eternal_string &e)
{
  e.append ("x");
  string &r = e;
}

struct friend_class {
  void f (eternal_string &e) { e.append ("x"); }
};

void
outsider (eternal_string &e)
{
  e.size ();
  e.append ("x");		// { dg-error "discards qualifiers of its base class" }
  string &r = e;		// { dg-error "discards qualifiers of its base class" }
}

// A class derived from eternal_string sees its string as const.
struct derived : eternal_string {
  void f ()
  {
    size ();
    append ("x");		// { dg-error "discards qualifiers of its base class" }
    len = 1;			// { dg-error "read-only" }
    m1 ();			// but can use eternal_string's own members
  }
};

// Two levels: each class waives only its own base-specifier.
struct A { void am (); int ai; };
struct B : public const A {
  void f () { am (); ai = 1; }
};
struct C : public const B {
  void f ()
  {
    am ();			// { dg-error "discards qualifiers of its base class" }
    ai = 1;			// { dg-error "read-only" }
    B::f ();			// OK: C wrote "const B", so B is mutable here
  }
};
void
outsider (C &c)
{
  c.B::f ();			// { dg-error "discards qualifiers of its base class" }
}
