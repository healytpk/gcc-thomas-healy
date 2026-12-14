// { dg-do run { target c++11 } }
// { dg-require-effective-target cxx11_abi }

// std::basic_eternal_string and its typedefs for each character type.

#include <string>
#include <unordered_set>
#include <type_traits>
#include <testsuite_hooks.h>

static_assert(std::is_same<std::eternal_string,
			   std::basic_eternal_string<char>>::value, "");
static_assert(std::is_same<std::weternal_string,
			   std::basic_eternal_string<wchar_t>>::value, "");
#ifdef _GLIBCXX_USE_CHAR8_T
static_assert(std::is_same<std::u8eternal_string,
			   std::basic_eternal_string<char8_t>>::value, "");
#endif
static_assert(std::is_same<std::u16eternal_string,
			   std::basic_eternal_string<char16_t>>::value, "");
static_assert(std::is_same<std::u32eternal_string,
			   std::basic_eternal_string<char32_t>>::value, "");

template<typename C, std::size_t N>
void
check(const C (&lit)[N])
{
  using E = std::basic_eternal_string<C>;
  using S = std::basic_string<C>;
  static_assert(sizeof(E) == sizeof(S), "layout");
  static_assert(std::is_convertible<E&, const S&>::value, "const&");
  static_assert(!std::is_convertible<E&, S&>::value, "not &");
  static_assert(std::is_nothrow_copy_assignable<E>::value, "assignable");

  // An array keeps its null characters; a pointer ends at the first one.
  E a(lit);
  VERIFY( a.data() == lit );
  VERIFY( a.size() == N - 1 );
  VERIFY( a.capacity() >= a.size() );
  const C* p = lit;
  E b(p);
  VERIFY( b.data() == lit && b.size() == 2 );

  E c(a);
  VERIFY( c.data() == lit && c.size() == N - 1 );
  c = b;
  VERIFY( c.size() == 2 );
  c = lit;
  VERIFY( c.size() == N - 1 );
  c = p;
  VERIFY( c.size() == 2 );
  c = E();
  VERIFY( c.empty() );

  const S& r = a;
  VERIFY( r == S(lit, N - 1) );

  std::unordered_set<E> u{a, b, E(lit)};
  VERIFY( u.size() == 2 );
}

int
main()
{
  check("ab\0cd, which does not fit in the local buffer");
  check(L"ab\0cd");
#ifdef _GLIBCXX_USE_CHAR8_T
  check(u8"ab\0cd");
#endif
  check(u"ab\0cd");
  check(U"ab\0cd");
}
