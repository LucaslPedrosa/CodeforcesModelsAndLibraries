
// Without actually dividing on CPU algorithms.
// requires A < MOD*2
#include <concepts>
template <std::signed_integral T>
inline T mod(T a, T MOD)
{
  T tmp = a - MOD;
  return tmp >= 0 ? tmp : a;
}

// without underflow on unsigned.
template <typename T>
inline T mod(T a, T MOD)
{
  if (a >= MOD)
    a -= MOD;
  return a;
}


// Normal mod.
template <typename T>
inline T mod2(T a, T MOD)
{
  return a % MOD;
}
