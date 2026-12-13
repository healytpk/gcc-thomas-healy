// { dg-do compile { target c++11 } }
// { dg-require-effective-target cxx11_abi }

#include <string>

void
test01()
{
  std::eternal_string e("abc");
  e += "d";		// { dg-error "no match" }
  e.clear();		// { dg-error "discards qualifiers" }
  e[0] = 'x';		// { dg-error "read-only" }
  std::string& r = e;	// { dg-error "discards qualifiers" }
  e = e;		// OK, refers to the same characters.
  e = "xyz";		// OK, refers to other characters.
  std::string s = e;	// OK, a copy.
  s += "d";
  e = s;		// { dg-error "no match" }
  std::eternal_string f(s);	// { dg-error "conversion|no match" }
}

// { dg-prune-output "invalid conversion" }
// { dg-prune-output "no type named" }
