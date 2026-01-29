# ifndef NECKLACES_AUX_DEFS_H
# define NECKLACES_AUX_DEFS_H

# include <vector>
# include <mutex>

# include <cstddef>

namespace combinat
{
  namespace neck_aux
  {
    // function typedefs ---------------------------------------------------------

    template <typename T>
    using neck_check_t = bool (*)(std::vector<unsigned> const&, T&);

    template <typename T>
    using neck_encounter_t = void (*)(std::vector<unsigned> const&, T&);
  } // namespace neck_aux

    // necklace data -----------------------------------------------------------

    template <typename T>
    struct neck_t
    {
      neck_t& operator=(neck_t &&) & noexcept = default;
      neck_t& operator=(neck_t const&) & = default;

      neck_t() = default;
      neck_t(neck_t const&) = default;
      neck_t(neck_t &&) noexcept = default;
      neck_t(unsigned _n, unsigned _k)
        : n{_n}, k{_k}, num(_k+1, 0), checkfunc{NULL}, encounterfunc{NULL}
      {}

      template <typename U>
      requires std::is_convertible_v<U, std::vector<unsigned> >
      neck_t(unsigned _n, unsigned _k, U&& _num)
        : n{_n}, k{_k}, num{std::forward<U>(_num)}, checkfunc{NULL},
          encounterfunc{NULL}
      {}

      unsigned n;
      unsigned k;
      std::vector<unsigned> num;
      neck_aux::neck_check_t<T> checkfunc;
      neck_aux::neck_encounter_t<T> encounterfunc;
    }; // struct neck_t

  namespace neck_aux
  {
    // subroutines ---------------------------------------------------------------

    template <typename T>
    std::vector<unsigned> strinit(neck_t<T> const& N)
    {
      std::vector<unsigned> a(N.n + 1);
      a[0] = 0; a[1] = 1;
      for ( std::size_t i{2}; i <= N.n; i++ ) a[i] = N.k;
      return a;
    }

    template <typename T>
    void strprintstd(std::vector<unsigned> const& a, neck_t<T> const& N)
    {
      for ( std::size_t i{1}; i <= N.n; i++ ) std::cout << a[i];
      std::cout << '\n' << std::flush;
    }

    template <typename T>
    void strprint(std::vector<unsigned> const& a,
                  neck_t<T> const& N,
                  T &args,
                  std::mutex *mtx)
    {
      if ( N.checkfunc == nullptr || N.checkfunc(a, args) == true ) {
        if ( N.encounterfunc == nullptr ) {
          {
            if ( mtx != nullptr ) {
              std::lock_guard<std::mutex> lock(*mtx);
              strprintstd<T>(a, N);
            }
            else strprintstd<T>(a, N);
          }
        }
        else {
          {
            if ( mtx != nullptr ) {
              std::lock_guard<std::mutex> lock(*mtx);
              N.encounterfunc(a, args);
            }
            else N.encounterfunc(a, args);
          }
        }
      }
    }
  } // namespace neck_aux
} // namespace combinat

# endif
