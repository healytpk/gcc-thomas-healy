// Qualified inheritance (GNU extension): the base is const inside the
// derived class's member functions too; cvbase_cast modifies it, also in
// constexpr and consteval functions.  const_cast cannot convert to the
// base.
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
  { cvbase_cast<string &> (*this).member_variable = 666; }
  consteval void set_ce ()
  { cvbase_cast<string &> (*this).put (777); }
  void bad3 () { const_cast<string &> (*this); }	// { dg-error "invalid .const_cast." }
  void bad4 () { const_cast<string *> (this); }	// { dg-error "invalid .const_cast." }
};

consteval int f () { eternal_string e; e.set (); return e.get (); }
static_assert (f () == 666);
consteval int g () { eternal_string e; e.set_ce (); return e.get (); }
static_assert (g () == 777);

// Modifying a genuinely const object is still not a constant expression,
// even with standard casts.
consteval int k ()
{
  const eternal_string e;
  const_cast<string &> (static_cast<const string &> (e)).member_variable = 5;	// { dg-error "modifying a const object" }
  return e.get ();
}
static_assert (k () == 5);	// { dg-error "non-constant|in .constexpr. expansion" }
