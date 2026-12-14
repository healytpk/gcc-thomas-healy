// { dg-do compile { target c++20 } }
// { dg-require-effective-target cxx11_abi }

#include <string>

// No memory is allocated, so an eternal_string can be a constexpr variable.
constexpr std::eternal_string greeting = "hello, world, from a long string";
static_assert( greeting.size() == 32 );
static_assert( greeting.capacity() == 32 );
static_assert( greeting.starts_with("hello") );

constexpr const char text[] = "a string that does not fit in the local buffer";

constexpr bool
test01()
{
  std::eternal_string e(text);
  if (e.data() != text || e.capacity() != e.size())
    return false;
  std::eternal_string c(e);
  if (c.data() != text || c != e)
    return false;
  std::string s = e;	// An owning copy.
  s += '!';
  return s.size() == e.size() + 1 && e.back() == 'r';
}

static_assert( test01() );

constexpr bool
test02()
{
  const char* p = "short";
  std::eternal_string e(p);
  return e.data() == p && e.size() == 5 && e.capacity() == 15;
}

static_assert( test02() );

constexpr bool
test03()
{
  std::eternal_string e(text);
  std::eternal_string f("short");
  e = f;
  if (e != "short" || e.data() != f.data())
    return false;
  e = text;
  if (e.data() != text)
    return false;
  e = std::eternal_string();
  return e.empty();
}

static_assert( test03() );

// Null characters in an array are part of the string.
constexpr std::eternal_string nulls = "a\0b\0c";
static_assert( nulls.size() == 5 );
static_assert( nulls[1] == '\0' && nulls[4] == 'c' );

constexpr bool
test04()
{
  std::eternal_string e = "one\0two";
  if (e.size() != 7)
    return false;
  const char* p = "one\0two";
  e = p;
  if (e.size() != 3)
    return false;
  e = "x\0y";
  return e.size() == 3;
}

static_assert( test04() );
