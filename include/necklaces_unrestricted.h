# ifndef NECKLACES_UNRESTRICTED_H
# define NECKLACES_UNRESTRICTED_H

# include <vector>
# include <mutex>

# include <necklaces_aux_defs.h>

namespace combinat
{
  namespace neck_unrestricted
  {
    template <typename T>
    void Necklace_in(unsigned t, unsigned p,
                     neck_t<T> &N, T &args,
                     std::vector<unsigned> &a,
                     std::mutex *mtx)
    {
      if ( t > N.n ) {
        if ( N.n % p == 0 )
          neck_aux::strprint<T>(a, N, args, mtx);
        return;
      }
      a[t] = a[t - p];
      Necklace_in(t + 1, p, N, args, a, mtx);
      for ( unsigned j{a[t - p] + 1}; j <= N.k; j++ ) {
        a[t] = j;
        Necklace_in(t + 1, t, N, args, a, mtx);
      }
    }

    template <typename T>
    void NecklaceUnlabeled_in(unsigned t, unsigned p, unsigned c,
                              neck_t<T> &N, T &args,
                              std::vector<unsigned> &a,
                              std::mutex *mtx)
    {
      if ( t > N.n ) {
        if ( N.n % p == 0 )
          neck_aux::strprint<T>(a, N, args, mtx);
        return;
      }
      if ( a[t - c] == 1 ) {
        if ( a[t - p] == 1 ) {
          a[t] = 1;
          NecklaceUnlabeled_in(t + 1, p, t, N, args, a, mtx);
        }

        a[t] = 2;
        if ( a[t - p] == 2 )
          NecklaceUnlabeled_in(t + 1, p, c, N, args, a, mtx);
        else
          NecklaceUnlabeled_in(t + 1, t, c, N, args, a, mtx);
      }
      else if ( a[t - c] == 2 && a[t - p] == 1 ) {
        a[t] = 1;
        NecklaceUnlabeled_in(t + 1, p, c, N, args, a, mtx);
      }
    }

    static inline
    int check_rev(unsigned t, unsigned i, std::vector<unsigned> const& a)
    {
      for ( unsigned j{i + 1}; j <= ((t + 1) >> 1U); j++ ) {
        if ( a[j] < a[t - j + 1] ) return 0;
        if ( a[j] > a[t - j + 1] ) return -1;
      }
      return 1;
    }

    template <typename T>
    void Bracelet_in(unsigned t, unsigned p, unsigned r, unsigned u, unsigned v,
                     bool RS, neck_t<T> &N, std::vector<unsigned> &a, T &args,
                     std::mutex *mtx)
    {
      if ( t - 1 > ((N.n + r + 1) >> 1U) ) {
        if ( a[t - 1] > a[N.n - t + 2 + r] ) RS = false;
        else if ( a[t - 1] < a[N.n - t + 2 + r] ) RS = true;
      }

      if ( t > N.n ) {
        if ( RS == false && N.n % p == 0 )
          neck_aux::strprint<T>(a, N, args, mtx);
        return;
      }

      a[t] = a[t - p];
      if ( a[t] == a[1] ) v++;
      else v = 0;

      if ( u == t - 1 && a[t - 1] == a[1] ) u++;

      if ( t == N.n && u != N.n && a[N.n] == a[1] ) {}
      else if ( u == v ) {
        switch ( check_rev(t, u, a) ) {
        case 0: Bracelet_in(t + 1, p , r, u, v, RS, N, a, args, mtx); break;
        case 1: Bracelet_in(t + 1, p, t, u, v, false, N, a, args, mtx); break;
        }
      }
      else Bracelet_in(t + 1, p, r, u, v, RS, N, a, args, mtx);

      if ( u == t ) u--;

      for ( unsigned j{a[t - p] + 1}; j <= N.k; j++ ) {
        a[t] = j;
        if ( t == 1 ) Bracelet_in(t + 1, t, r, 1, 1, RS, N, a, args, mtx);
        else Bracelet_in(t + 1, t, r, u, 0, RS, N, a, args, mtx);
      }
    }

    static inline
    int check_rev_unlabelled(unsigned t, unsigned i,
                             std::vector<unsigned> const& a,
                             std::vector<unsigned> const& ac)
    {
      for ( unsigned j{i + 1}; j <= ((t + 1) >> 1U); j++ ) {
        if ( ac[j] > a[t - j + 1] ) return 0;
        if ( ac[j] < a[t - j + 1] ) return -1;
      }
      return 1;
    }

    template <typename T>
    void BraceletUnlabeled_in(unsigned t, unsigned p, unsigned c,
                              unsigned r, unsigned u, unsigned v, bool RS,
                              unsigned rc, unsigned vc, bool RLc,
                              neck_t<T> &N, std::vector<unsigned> &a,
                              std::vector<unsigned> &ac, T &args,
                              std::mutex *mtx)
    {
      unsigned vc2{};

      if ( t - 1 > ((N.n + r + 1) >> 1U) ) {
        if ( a[t - 1] > a[N.n - t + 2 + r] ) RS = false;
        else if ( a[t - 1] < a[N.n - t + 2 + r] ) RS = true;
      }

      if ( t - 1 > ((N.n + rc + 1) >> 1U) ) {
        if ( a[t - 1] < ac[N.n - t + 2 + rc] ) RLc = false;
        else if ( a[t - 1] > ac[N.n - t + 2 + rc] ) RLc = true;
      }

      if ( t > N.n ) {
        if ( RS == false && RLc == false && N.n % p == 0 )
          neck_aux::strprint<T>(a, N, args, mtx);
        return;
      }

      unsigned c2{c};
      bool depth{false};
      if ( a[t - c] == 1 ) {
        if ( a[t - p] == 1 ) {
          a[t] = 1;
          ac[t] = 2;
          c = t;
          depth = true;
        }
        else {
          a[t] = 2;
          ac[t] = 1;
        }
      }
      else if ( a[t - c] == 2 && a[t - p] == 1 ) {
        a[t] = 1;
        ac[t] = 2;
      }

      if ( a[t] == a[1] ) {
        v++;
        vc2 = 0;
      }
      else {
        vc2 = vc + 1;
        v = 0;
      }

      if ( u == t - 1 && a[t - 1] == a[1] ) u++;

      if ( t == N.n && u != N.n && a[N.n] == a[1] ) {}
      else if ( u == v ) {
        switch ( check_rev(t, u, a) ) {
        case 0:
          BraceletUnlabeled_in(t + 1, p, c, r, u, v, RS, rc, vc2, RLc,
                                N, a, ac, args, mtx);
          break;
        case 1:
          BraceletUnlabeled_in(t + 1, p, c, t, u, v, false, rc, vc2, RLc,
                                N, a, ac, args, mtx);
          break;
        }
      }
      else if ( u == vc2 ) {
        switch( check_rev_unlabelled(t, u, a, ac) ) {
        case 0:
          BraceletUnlabeled_in(t + 1, p, c, r, u, v, RS, rc, vc2, RLc,
                                N, a, ac, args, mtx);
          break;
        case 1:
          BraceletUnlabeled_in(t + 1, p, c, r, u, v, RS, t, vc2, false,
                                N, a, ac, args, mtx);
          break;
        }
      }
      else BraceletUnlabeled_in(t + 1, p, c, r, u, v, RS, rc, vc2, RLc,
                                 N, a, ac, args, mtx);

      if ( u == t ) u--;

      if ( depth ) {
        c = c2;
        a[t] = 2;
        ac[t] = 1;
        vc2 = vc + 1;
        if ( u == vc2 ) {
          switch( check_rev_unlabelled(t, u, a, ac) ) {
          case 0:
            BraceletUnlabeled_in(t + 1, t, c, r, u, 0, RS, rc, vc2, RLc,
                                 N, a, ac, args, mtx);
            break;
          case 1:
            BraceletUnlabeled_in(t + 1, t, c, r, u, 0, RS, t, vc2, false,
                                 N, a, ac, args, mtx);
            break;
          }
        }
        else
          BraceletUnlabeled_in(t + 1, t, c, r, u, 0, RS, rc, vc2, RLc,
                               N, a, ac, args, mtx);
      }
    } // BraceletUnlabeled_in
  } // namespace neck_unrestricted
} // namespace combinat

# endif
