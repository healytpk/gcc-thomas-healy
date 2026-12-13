// Qualified inheritance (GNU extension) does not change the layout:
// a cv-qualified base takes the same space as an unqualified one.
// { dg-do compile { target c++11 } }
// { dg-options "" }

struct string {
  char *p;
  unsigned long len;
  char buf[16];
  unsigned long size () const { return len; }
};

struct eternal_string : public const string {
  unsigned long length () { return size (); }	// no data members
};
struct plain_string : public string {};
struct volatile_string : public const volatile string {};

static_assert (sizeof (eternal_string) == sizeof (string), "");
static_assert (alignof (eternal_string) == alignof (string), "");
static_assert (sizeof (volatile_string) == sizeof (string), "");
static_assert (sizeof (eternal_string) == sizeof (plain_string), "");
static_assert (__builtin_offsetof (eternal_string, len)
	       == __builtin_offsetof (string, len), "");
static_assert (__is_standard_layout (eternal_string), "");

// An empty qualified base still gets the empty base optimization.
struct empty {};
struct with_empty : public const empty { int i; };
static_assert (sizeof (with_empty) == sizeof (int), "");
