// Qualified inheritance (GNU extension): a const base class subobject.
// { dg-do compile { target c++11 } }
// { dg-options "" }

struct string {
  int len;
  mutable int cache;
  string () : len (0), cache (0) {}
  string (const char *) : len (1), cache (0) {}
  int size () const { return len; }
  void append (const char *) { ++len; }	// { dg-message "in call to" }
  void touch () const { cache = 1; }
};

struct eternal_string : public const string {	// { dg-error "discards qualifiers" "deleted operator=" }
  eternal_string (const char *s) : string (s) {}
  int count = 0;
  void reset () { count = 0; }		// own non-const member function: OK
  int length () const { return size (); }
  void bad1 () { append ("x"); }	// { dg-error "discards qualifiers of its base class" }
  void bad2 () { len = 3; }		// { dg-error "read-only" }
  void ok () { cache = 3; }		// mutable member: OK
};

void f (const string &);
void g (string &);			// { dg-message "initializing argument" }
void h (const string *);
void k (string *);			// { dg-message "initializing argument" }

int o (string &);
long o (const string &);

void
test (eternal_string &es)
{
  es.size ();
  es.touch ();
  es.reset ();
  es.count = 1;
  es.append ("y");		// { dg-error "discards qualifiers of its base class" }
  f (es);
  g (es);			// { dg-error "binding reference" }
  h (&es);
  k (&es);			// { dg-error "invalid conversion" }
  string &r = es;		// { dg-error "binding reference" }
  const string &cr = es;
  string *p = &es;		// { dg-error "invalid conversion" }
  const string *cp = &es;
  es.len = 1;			// { dg-error "read-only" }
  es.cache = 2;
  string copy = es;		// slicing copy: OK
  static_cast<string &> (es);	// { dg-error "invalid 'static_cast'|invalid .static_cast." }
  static_cast<const string &> (es);
  static_assert (__is_same (decltype (o (es)), long), "");
  int string::*pm = &string::len;
  es.*pm = 1;			// { dg-error "read-only" }
  void (string::*pmf) (const char *) = &string::append;
  (es.*pmf) ("z");		// { dg-error "invalid conversion|discards" }
  void (string::*cpmf) () const = &string::touch;
  (es.*cpmf) ();
}

void
test_ptr (eternal_string *ep)
{
  ep->size ();
  ep->append ("y");		// { dg-error "discards qualifiers of its base class" }
}

// Unqualified inheritance is unaffected.
struct plain : public string {};
void
test_plain (plain &p)
{
  p.append ("y");
  g (p);
  k (&p);
  p.len = 1;
}

// The implicit copy assignment operator is deleted, as for a const member.
void
test_assign (eternal_string &a, const eternal_string &b)
{
  a = b;			// { dg-error "deleted" }
  eternal_string c (b);
  eternal_string d (static_cast<eternal_string &&> (a));
}
