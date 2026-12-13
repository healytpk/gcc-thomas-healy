// { dg-do run { target c++11 } }
// { dg-require-effective-target cxx11_abi }

// std::eternal_string: a non-owning std::string that is inherited as const.

#include <string>
#include <sstream>
#include <type_traits>
#include <testsuite_hooks.h>
#include <replacement_memory_operators.h>

static_assert(__cpp_qualified_inheritance >= 202612L, "feature macro");
static_assert(sizeof(std::eternal_string) == sizeof(std::string), "layout");
static_assert(std::is_convertible<std::eternal_string&,
				  const std::string&>::value, "const&");
static_assert(!std::is_convertible<std::eternal_string&,
				   std::string&>::value, "not &");
static_assert(std::is_nothrow_copy_constructible<std::eternal_string>::value,
	      "copy constructible");
static_assert(std::is_nothrow_copy_assignable<std::eternal_string>::value,
	      "copy assignable");
static_assert(std::is_nothrow_move_assignable<std::eternal_string>::value,
	      "move assignable");
static_assert(std::is_nothrow_assignable<std::eternal_string&,
					 const char*>::value,
	      "assignable from const char*");
static_assert(std::is_nothrow_constructible<std::eternal_string,
					    const char*>::value, "noexcept");

const char long_text[] = "a string that would not fit in the local buffer";

void
test01()
{
  // No copy is made, and the capacity is the length.
  __gnu_test::counter::reset();
  {
    std::eternal_string e(long_text);
    VERIFY( e.data() == long_text );
    VERIFY( e.c_str() == long_text );
    VERIFY( e.size() == sizeof(long_text) - 1 );
    VERIFY( e.capacity() == e.size() );
    VERIFY( e == long_text );

    std::eternal_string c(e);
    VERIFY( c.data() == long_text );
    VERIFY( c.capacity() == c.size() );

    std::eternal_string s("short");
    // Never less than the capacity of the local buffer.
    VERIFY( s.size() == 5 && s.capacity() == 15 );
    std::eternal_string empty("");
    VERIFY( empty.empty() && empty.capacity() == 15 );
    std::eternal_string def;
    VERIFY( def.empty() );
    std::eternal_string cd(def);
    VERIFY( cd.empty() );
  }
  // Nothing was allocated, and nothing was freed.
  VERIFY( __gnu_test::counter::count() == 0 );
  VERIFY( __gnu_test::counter::get()._M_increments == 0 );
}

const char other_text[] = "another string that is too long to be local";

void
test03()
{
  // Assignment refers to other characters; it copies and frees nothing.
  __gnu_test::counter::reset();
  {
    std::eternal_string e(long_text);
    std::eternal_string o(other_text);
    e = o;
    VERIFY( e.data() == other_text && e == other_text );
    VERIFY( o.data() == other_text );
    VERIFY( e.capacity() == e.size() );

    e = long_text;
    VERIFY( e.data() == long_text && e.size() == sizeof(long_text) - 1 );

    e = "abc";
    VERIFY( e == "abc" && e.capacity() == 15 );

    std::eternal_string def;
    e = def;		// Back to empty.
    VERIFY( e.empty() );
    def = o;
    VERIFY( def.data() == other_text );

    e = e;		// Self-assignment.
    VERIFY( e.empty() );
    def = def;
    VERIFY( def.data() == other_text );

    std::eternal_string m;
    m = std::move(o);
    VERIFY( m.data() == other_text && o.data() == other_text );
  }
  VERIFY( __gnu_test::counter::count() == 0 );
  VERIFY( __gnu_test::counter::get()._M_increments == 0 );
}

void
test02()
{
  // The const members of std::string are all available.
  const std::eternal_string e("the quick brown fox jumps over the lazy dog");
  VERIFY( e.find("fox") == 16 );
  VERIFY( e.substr(4, 5) == "quick" );
  VERIFY( e[0] == 't' && e.back() == 'g' );
  std::ostringstream os;
  os << e;
  VERIFY( os.str() == e );
  const std::string& r = e;
  VERIFY( r.data() == e.data() );

  // A std::string copied from it owns a copy.
  std::string s = e;
  VERIFY( s == e && s.data() != e.data() );
  s += "!";
  VERIFY( e.back() == 'g' );
}

int
main()
{
  test01();
  test02();
  test03();
}
