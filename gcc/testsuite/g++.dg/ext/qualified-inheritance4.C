// Qualified inheritance (GNU extension): run-time behaviour.
// { dg-do run { target c++11 } }
// { dg-options "" }

struct string {
  int len;
  int moved_from = 0;
  string (int n) : len (n) {}
  string (const string &o) : len (o.len) {}
  string (string &&o) : len (o.len) { o.moved_from = 1; }
  int size () const { return len; }
};

struct eternal_string : public const string {
  int hits = 0;
  eternal_string (int n) : string (n) {}
  int get () { ++hits; return size (); }
};

int
main ()
{
  eternal_string a (3);
  if (a.get () != 3 || a.hits != 1)
    __builtin_abort ();
  const string &r = a;
  if (r.size () != 3 || &r != static_cast<const string *> (&a))
    __builtin_abort ();
  // The implicit move constructor copies the const base subobject.
  eternal_string b (static_cast<eternal_string &&> (a));
  if (b.size () != 3 || a.moved_from)
    __builtin_abort ();
}
