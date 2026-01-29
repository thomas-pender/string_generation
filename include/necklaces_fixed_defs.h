# ifndef NECKLACES_DEFS_H_INCLUDED
# define NECKLACES_DEFS_H_INCLUDED

# include <vector>
# include <utility>
# include <mutex>
# include <type_traits>
# include <iterator>

# include <cstdlib>

# include <necklaces_aux_defs.h>

namespace combinat
{
  namespace neck_fixed
  {
    // substructures -----------------------------------------------------------

    class cells_t
    {
      using cell_t = std::pair<int, int>;

    public:
      void remove(int i, int &head)
      {
        int p, n;
        if ( i == head ) head = cells[i].second;
        p = cells[i].first;
        n = cells[i].second;
        cells[p].second = n;
        cells[n].first = p;
      }

      void add(unsigned k, int i, int &head)
      {
        int p, n;
        p = cells[i].first;
        n = cells[i].second;
        cells[n].first = i;
        cells[p].second = i;
        if ( cells[i].first == (int)k + 1 ) head = i;
      }

      cell_t& operator[](std::size_t i) & { return cells[i]; }
      cell_t operator[](std::size_t i) && { return std::move(cells[i]); }
      cell_t const& operator[](std::size_t i) const& { return cells[i]; }

      cells_t& operator=(cells_t &&) & noexcept = default;
      cells_t& operator=(cells_t const&) & = default;

      cells_t() = default;
      cells_t(cells_t const&) = default;
      cells_t(cells_t &&) noexcept = default;
      explicit cells_t(unsigned k)
        : cells(k + 2)
      {
        for ( int j{k + 1}; j >= 0; j-- ) {
          cells[j].second = j - 1;
          cells[j].first = j + 1;
        }
      }
      ~cells_t() = default;

    private:
      std::vector<cell_t> cells;
    }; // class cells_t

    class blocks_t
    {
      using elem_t = std::pair<int, int>;

      friend std::ostream& operator<<(std::ostream& os, blocks_t const& B)
      {
        for ( std::size_t i{1}; i <= B.num(); i++ )
          os << '(' << B[i].first << ',' << B[i].second << ')';
        return os;
      }

    public:
      unsigned num() const { return nb; }

      void update(unsigned v)
      {
        if ( elems[nb].first == v ) elems[nb].second++;
        else {
          nb++;
          elems[nb].second = 1;
          elems[nb].first = v;
        }
      }

      void restore()
      {
        if ( elems[nb].second == 1 ) nb--;
        else elems[nb].second--;
      }

      int checkrev() const
      {
        unsigned j{1};
        while ( elems[j].second == elems[nb - j + 1].second &&
                elems[j].first == elems[nb - j + 1].first &&
                j <= nb / 2 ) j++;
        if ( j > nb / 2 ) return 0;
        if ( elems[j].first < elems[nb - j + 1].first ) return 1;
        if ( elems[j].first > elems[nb - j + 1].first ) return -1;
        if ( elems[j].second < elems[nb - j + 1].second &&
             elems[j + 1].first < elems[nb - j + 1].first ) return 1;
        if ( elems[j].second > elems[nb - j + 1].second &&
             elems[j].first < elems[nb - j].first ) return 1;
        return -1;
      }

      int checkrevc(blocks_t const& BC) const
      {
        unsigned j{1};
        while ( elems[j].second == BC.elems[nb - j + 1].second &&
                elems[j].first == BC.elems[nb - j + 1].first &&
                j <= nb / 2) j++;
        if ( j > nb / 2 ) {
          if ( j == 1 ) return (elems[j].first == 1 ? 1 : -1);
          else return 0;
        }
        if ( elems[j].first < BC.elems[nb - j + 1].first ) return 1;
        if ( elems[j].first > BC.elems[nb - j + 1].first ) return -1;
        if ( elems[j].second < BC.elems[nb - j + 1].second &&
             elems[j + 1].first < BC.elems[nb - j + 1].first ) return 1;
        if ( elems[j].second > BC.elems[nb - j + 1].second &&
             elems[j].first < BC.elems[nb - j].first ) return 1;
        return -1;
      }

      elem_t& operator[](std::size_t i) & { return elems[i]; }
      elem_t operator[](std::size_t i) && { return std::move(elems[i]); }
      elem_t const& operator[](std::size_t i) const& { return elems[i]; }

      blocks_t& operator=(blocks_t &&) & noexcept = default;
      blocks_t& operator=(blocks_t const&) & = default;

      blocks_t() = default;
      blocks_t(blocks_t const&) = default;
      blocks_t(blocks_t &&) noexcept = default;
      explicit blocks_t(unsigned n) : nb{0}, elems(n + 1) {}
      ~blocks_t() = default;

    private:
      unsigned nb;
      std::vector<elem_t> elems;
    }; // class blocks_t

    // subroutines ---------------------------------------------------------------

    template <typename T>
    void FCNecklace_in(unsigned t, unsigned p, unsigned s,
                       neck_t<T> &N,
                       std::vector<unsigned> &a,
                       std::vector<unsigned> &run,
                       cells_t &avail, int &head, T &args,
                       std::mutex *mtx)
    {
      int j{};
      unsigned s2{};

      if ( N.num[N.k] == N.n - t + 1 ) {
        if ( (N.num[N.k] == run[t - p]) && (N.n % p == 0) )
          neck_aux::strprint<T>(a, N, args, mtx);
        else if ( N.num[N.k] > run[t - p] )
          neck_aux::strprint<T>(a, N, args, mtx);
      }
      else if ( N.num[1] != N.n - t + 1 ) {
        j = head;
        s2 = s;
        while( j >= (int)a[t - p] ) {
          run[s] = t - s;
          a[t] = (unsigned)j;

          N.num[j]--;
          if ( N.num[j] == 0 ) avail.remove(j, head);

          if ( j != (int)(N.k) )  s2 = t + 1;
          if ( j == (int)a[t - p] )
            FCNecklace_in(t + 1, p, s2, N, a, run, avail, head, args, mtx);
          else
            FCNecklace_in(t + 1, t, s2, N, a, run, avail, head, args, mtx);

          if ( N.num[j] == 0 ) avail.add(N.k, j, head);
          N.num[j]++;

          j = avail[j].second;
        }
        a[t] = N.k;
      }
    } // FCNecklace_in

    template <typename T>
    void FCNecklaceUnlabeled_in(unsigned t, unsigned p, unsigned c,
                                unsigned s, unsigned z, neck_t<T> &N,
                                std::vector<unsigned> &a,
                                std::vector<unsigned> &ones,
                                std::vector<unsigned> &zeros,
                                T &args, std::mutex *mtx)
    {
      unsigned s2{}, z2{};

      if ( N.num[2] == N.n - t + 1 ) {
        if ( (N.num[2] == ones[t - p] && N.n % p == 0) || N.num[2] > ones[t - p] )
          if ( a[t - c] != 2 && zeros[t - c] >= N.num[2] )
            neck_aux::strprint<T>(a, N, args, mtx);
      }
      else if ( N.num[1] != N.n - t + 1 ) {
        s2 = s;
        z2 = z;

        if ( N.num[2] > 0 ) {
          ones[s] = t - s + 1;
          zeros[z] = t - z;
          a[t] = 2;
          N.num[2]--;
          z2 = t + 1;

          if ( a[t - c] == 1 ) {
            if ( a[t - p] == 2 )
              FCNecklaceUnlabeled_in(t + 1, p, c, s2, z2, N, a,
                                      ones, zeros, args, mtx);
            else
              FCNecklaceUnlabeled_in(t + 1, t, c, s2, z2, N, a,
                                      ones, zeros, args, mtx);
          }

          N.num[2]++;
        }

        z2 = z;
        zeros[z] = t - z + 1;
        ones[s] = t - s;
        a[t] = 1;
        N.num[1]--;

        s2 = t + 1;

        if ( a[t - p] == 1 ) {
          if ( a[t - c] == 1 )
            FCNecklaceUnlabeled_in(t + 1, p, t, s2, z2, N, a,
                                    ones, zeros, args, mtx);
          else
            FCNecklaceUnlabeled_in(t + 1, p, c, s2, z2, N, a,
                                    ones, zeros, args, mtx);
        }

        N.num[1]++;
        a[t] = 2;
      }
    } // FCNecklaceUnlabelled_in

    template <typename T>
    void FCBracelet_in(unsigned t, unsigned p, unsigned r,
                       unsigned z, unsigned b, bool RS,
                       neck_t<T> &N, T &args,
                       std::vector<unsigned> a,
                       std::vector<unsigned> run,
                       cells_t &avail, int &head, blocks_t &B,
                       std::mutex *mtx)
    {
      int j{}, c{};
      unsigned z2{}, p2{};

      if ( t - 1 > (N.n - r) / 2 + r ) {
        if ( a[t - 1] > a[N.n - t + 2 + r] ) RS = false;
        else if ( a[t - 1] < a[N.n - t + 2 + r] ) RS = true;
      }

      if ( N.num[N.k] == N.n - t + 1 ) {
        if ( N.num[N.k] > run[t - p]) p = N.n;
        if ( (N.num[N.k] > 0) && (t != r + 1) &&
            (B[b + 1].first == N.k) && (B[b + 1].second > N.num[N.k]) )
          RS = true;
        if ( (N.num[N.k] > 0) && (t != r + 1) &&
            ((B[b+1].first != N.k) || (B[b+1].second < N.num[N.k])) )
          RS = false;
        if ( (RS == false) && (N.n % p == 0) )
          neck_aux::strprint<T>(a,N,args, mtx);
      }
      else if ( N.num[1] != N.n - t + 1 ) {
        j = head;
        while( j >= (int)a[t - p] ) {
          run[z] = t - z;
          B.update((unsigned)j);
          N.num[j]--;
          if ( N.num[j] == 0 ) avail.remove(j, head);
          a[t] = (unsigned)j;
          z2 = z;
          if ( j != (int)N.k ) z2 = t + 1;
          p2 = p;
          if ( j != (int)a[t - p]) p2 = t;
          c = B.checkrev();
          if ( c == 0 ) FCBracelet_in(t+1,p2,t,z2,B.num(),false,
                                      N,args,a,run,avail,head,B,mtx);
          if ( c == 1 ) FCBracelet_in(t+1,p2,r,z2,b,RS,
                                      N,args,a,run,avail,head,B, mtx);
          if ( N.num[j] == 0 ) avail.add(N.k, j, head);
          N.num[j]++;
          B.restore();
          j = avail[j].second;
        }
        a[t] = N.k;
      }
    } // FCBracelet_in

    template <typename T>
    void FCBraceletUnlabelled_in(unsigned t, unsigned p, unsigned c,
                                 unsigned r, unsigned rc,
                                 unsigned s, unsigned z,
                                 unsigned b, unsigned bc,
                                 bool RS, bool RLc,
                                 neck_t<T> &N, T &args,
                                 std::vector<unsigned> a,
                                 std::vector<unsigned> ac,
                                 std::vector<unsigned> ones,
                                 std::vector<unsigned> zeros,
                                 blocks_t &B, blocks_t &BC,
                                 std::mutex *mtx)
    {
      int rev{}, revc{};
      unsigned s2{}, z2{}, p2{}, c2{}, b2{}, bc2{}, r2{}, rc2{};
      bool RS2{}, RLc2{};

      if ( t - 1 > ((N.n + r + 1) >> 1U) ) {
        if ( a[t - 1] > a[N.n - t + 2 + r] ) RS = false;
        else if ( a[t - 1] < a[N.n - t + 2 + r] ) RS = true;
      }

      if ( t - 1 > ((N.n + rc + 1) >> 1U) ) {
        if ( a[t - 1] < ac[N.n - t + 2 + rc] ) RLc = false;
        else if ( a[t - 1] > ac[N.n - t + 2 + rc] ) RLc = true;
      }

      if ( N.num[N.k] == N.n - t + 1 ) {
        if ( N.num[N.k] > ones[t - p]) p = N.n;
        if ( (N.num[N.k] > 0) && (t != r + 1) &&
            (B[b + 1].first == N.k) && (B[b + 1].second > N.num[N.k]) )
          RS = true;
        if ( (N.num[N.k] > 0) && (t != r + 1) &&
            ((B[b+1].first != N.k) || (B[b+1].second < N.num[N.k])) )
          RS = false;

        unsigned ind{(rc == 0 ? 1 : bc+1)};
        if ( (N.num[N.k] > 0) && (t == rc + 1) ) RLc = true;
        if ( (N.num[N.k] > 0) && (t != rc + 1) && (N.num[N.k] > BC[ind].second) )
          RLc = true;
        if ( (N.num[N.k] > 0) && (t != rc + 1) && (N.num[N.k] < BC[ind].second) )
          RLc = false;

        if ( (RLc == false) && (RS == false) && (N.n % p == 0) )
          if ( a[t - c] != 2 && zeros[t - c] >= N.num[2] )
            neck_aux::strprint<T>(a,N,args, mtx);
      }
      else if ( N.num[1] != N.n - t + 1 ) {
        s2 = s;
        z2 = z;

        if ( N.num[2] > 0 ) {
          ones[s] = t - s + 1;
          zeros[z] = t - z;
          a[t] = 2;
          ac[t] = 1;
          B.update(2U);
          BC.update(1U);
          N.num[2]--;
          z2 = t + 1;

          if ( a[t - c] == 1 ) {
            rev = B.checkrev();
            RS2 = (rev == 0 ? false : RS);
            r2 = (rev == 0 ? t : r);
            b2 = (rev == 0 ? B.num() : b);

            revc = B.checkrevc(BC);
            RLc2 = (revc == 0 ? false : RLc);
            rc2 = (revc == 0 ? t : rc);
            bc2 = (revc == 0 ? BC.num() : bc);

            if ( rev != -1 && revc != -1 ) {
              if ( a[t - p] == 2 )
                FCBraceletUnlabelled_in(t + 1, p, c, r2, rc2, s2, z2, b2, bc2, RS2,
                                        RLc2, N, args, a, ac, ones, zeros,
                                        B, BC, mtx);
              else
                FCBraceletUnlabelled_in(t + 1, t, c, r2, rc2, s2, z2, b2, bc2, RS2,
                                        RLc2, N, args, a, ac, ones, zeros,
                                        B, BC, mtx);
            }
          }

          N.num[2]++;
          B.restore();
          BC.restore();
        }

        z2 = z;
        zeros[z] = t - z + 1;
        ones[s] = t - s;
        a[t] = 1;
        ac[t] = 2;
        B.update(1U);
        BC.update(2U);
        N.num[1]--;

        s2 = t + 1;

        if ( a[t - p] == 1 ) {
          rev = B.checkrev();
          RS2 = (rev == 0 ? false : RS);
          r2 = (rev == 0 ? t : r);
          b2 = (rev == 0 ? B.num() : b);

          revc = B.checkrevc(BC);
          RLc2 = (revc == 0 ? false : RLc);
          rc2 = (revc == 0 ? t : rc);
          bc2 = (revc == 0 ? BC.num() : bc);

          if ( rev != -1 && revc != -1 ) {
            if ( a[t - c] == 1 )
              FCBraceletUnlabelled_in(t + 1, p, t, r2, rc2, s2, z2, b2, bc2, RS2,
                                      RLc2, N, args, a, ac, ones, zeros,
                                      B, BC, mtx);
            else
              FCBraceletUnlabelled_in(t + 1, p, c, r2, rc2, s2, z2, b2, bc2, RS2,
                                      RLc2, N, args, a, ac, ones, zeros,
                                      B, BC, mtx);
          }
        }

        N.num[1]++;
        B.restore();
        BC.restore();

        a[t] = 2;
      }
    } // FCBraceletUnlabelled_in
  } // namespace neck_fixed
} // namespace combinat

# endif
