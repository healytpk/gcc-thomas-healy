// Qualified inheritance (GNU extension): the implicit assignment operators
// skip a cv-qualified base that has no suitably qualified assignment
// operator, and call one if it does.
// { dg-do run { target c++11 } }
// { dg-options "" }

struct Plain {
  int v;
  Plain (int i) : v (i) {}
};

struct WithConstAssign {
  mutable int v;
  mutable int calls = 0;
  WithConstAssign (int i) : v (i) {}
  const WithConstAssign &operator= (const WithConstAssign &o) const
  { v = o.v; calls = calls + 1; return *this; }
};

struct VolAssign {
  int v;
  int calls = 0;
  VolAssign (int i) : v (i) {}
  VolAssign &operator= (const VolAssign &o) { v = o.v; calls = calls + 1; return *this; }
  volatile VolAssign &operator= (const volatile VolAssign &o) volatile
  { v = o.v; calls = calls + 1; return *this; }
};

struct A : public const Plain {
  int own;
  A (int b, int o) : Plain (b), own (o) {}
};

struct B : public const WithConstAssign {
  int own;
  B (int b, int o) : WithConstAssign (b), own (o) {}
};

struct V : public volatile VolAssign {
  int own;
  V (int b, int o) : VolAssign (b), own (o) {}
};

struct V2 : public volatile Plain {
  int own;
  V2 (int b, int o) : Plain (b), own (o) {}
};

int
main ()
{
  // Plain has no const operator=: the base is left unchanged.
  A a1 (1, 10), a2 (2, 20);
  a1 = a2;
  if (a1.v != 1 || a1.own != 20)
    __builtin_abort ();
  A a3 (3, 30);
  a1 = static_cast<A &&> (a3);
  if (a1.v != 1 || a1.own != 30)
    __builtin_abort ();

  // WithConstAssign has a const operator=: it is called.
  B b1 (1, 10), b2 (2, 20);
  b1 = b2;
  if (b1.v != 2 || b1.calls != 1 || b1.own != 20)
    __builtin_abort ();
  B b3 (3, 30);
  b1 = static_cast<B &&> (b3);
  if (b1.v != 3 || b1.calls != 2 || b1.own != 30)
    __builtin_abort ();

  // A volatile base: assigned with the volatile operator=, if any.
  V v1 (1, 10), v2 (2, 20);
  v1 = v2;
  if (v1.v != 2 || v1.calls != 1 || v1.own != 20)
    __builtin_abort ();
  V2 w1 (1, 10), w2 (2, 20);
  w1 = w2;
  if (w1.v != 1 || w1.own != 20)
    __builtin_abort ();
}
