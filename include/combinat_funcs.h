# ifndef COMBINAT_FUNCS_H_INCLUDE
# define COMBINAT_FUNCS_H_INCLUDE

# include <algorithm>
# include <cmath>

namespace combinat
{
  int gcd(int a, int b, int& x, int& y);

  template <typename T>
  T binary_gcd(T a, T b)
  {
    if ( a == 0 ) return b;
    if ( b == 0 ) return a;

    a = ((a < 0) ? -a : a);
    b = ((b < 0) ? -b : b);

    int az = __builtin_ctz(a);
    int bz = __builtin_ctz(b);
    int shift = std::min(az, bz);
    b >>= bz;

    while ( a != 0 ) {
      a >>= az;
      int diff = b - a;
      az = __builtin_ctz(diff);
      b = std::min(a, b);
      a = std::abs(diff);
    }

    return b << shift;
  }

  template <typename T>
  T modular_inverse(T a, T modulus)
  {
    int x, y;
    (void)gcd((int)a, (int)modulus, x, y);
    x = (x < 0) ? (modulus + x) : x;
    return (T)x;
  }
}

# endif
