// Qualified inheritance (GNU extension): the base is const inside the
// derived class's member functions too; const_cast<Base &> (*this) (an
// extension: const_cast also converts to a qualified base) modifies it,
// also in constexpr and consteval functions.
// { dg-do compile { target c++20 } }
// { dg-options "" }

struct string {
  int member_variable = 0;
  constexpr int get () const { return member_variable; }
  constexpr void put (int i) { member_variable = i; }
};

struct eternal_string : public const string {
  constexpr void bad1 () { member_variable = 1; }	// { dg-error "read-only" }
  constexpr void bad2 () { put (1); }	// { dg-error "discards qualifiers of its base class" }
  constexpr void set ()
  { const_cast<string &> (*this).member_variable = 666; }
  consteval void set_ce ()
  { const_cast<string &> (*this).put (777); }
  void set_ptr () { const_cast<string *> (this)->member_variable = 888; }
  void bad3 () const { const_cast<string &> (*this).put (1); }	// OK: cast away const
};

consteval int f () { eternal_string e; e.set (); return e.get (); }
static_assert (f () == 666);
consteval int g () { eternal_string e; e.set_ce (); return e.get (); }
static_assert (g () == 777);
consteval int h (int i)
{
  eternal_string e;
  const_cast<string &> (e).member_variable = i;
  return e.get ();
}
static_assert (h (5) == 5);

// Modifying a genuinely const object is still not a constant expression.
consteval int k ()
{
  const eternal_string e;
  const_cast<string &> (e).member_variable = 5;	// { dg-error "modifying a const object" }
  return e.get ();
}
static_assert (k () == 5);	// { dg-error "non-constant|in .constexpr. expansion" }

// The extension only applies to bases reached through qualified
// base-specifiers.
struct plain : string {};
struct other {};
void
test (plain &p, eternal_string &e)
{
  const_cast<string &> (p);	// { dg-error "invalid .const_cast." }
  const_cast<other &> (e);	// { dg-error "invalid .const_cast." }
}

