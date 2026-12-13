// Qualified inheritance (GNU extension): modifying the const base through
// cvbase_cast, at compile time and at run time.
// { dg-do run { target c++20 } }
// { dg-options "" }

struct string {
  int member_variable = 0;
  constexpr int get () const { return member_variable; }
};

struct eternal_string : public const string {
  constexpr void set (int i)
  { cvbase_cast<string &> (*this).member_variable = i; }
  void set_ptr (int i) { cvbase_cast<string *> (this)->member_variable = i; }
};

consteval int f () { eternal_string e; e.set (666); return e.get (); }
static_assert (f () == 666);

int
main ()
{
  eternal_string e;
  e.set (666);
  if (e.get () != 666)
    __builtin_abort ();
  e.set_ptr (888);
  if (e.get () != 888)
    __builtin_abort ();
  const string &r = e;
  const_cast<string &> (r).member_variable = 999;
  if (e.get () != 999)
    __builtin_abort ();
}
