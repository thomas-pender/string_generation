# include <config.h>

# include <combinat_funcs.h>

namespace combinat
{
  int gcd(int a, int b, int& x, int& y)
  {
    if ( b == 0 ) {
      x = 1; y = 0;
      return a;
    }
    if ( a == 0 ) {
      x = 0; y = 1;
      return b;
    }

    a = a < 0 ? -a : a;
    b = b < 0 ? -b : b;

    int x1, y1;
    int d = gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (y1 * (a / b));
    return d;
  }
}
