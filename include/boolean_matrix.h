# ifndef BOOLEAN_MATRIX_H_INCLUDED
# define BOOLEAN_MATRIX_H_INCLUDED

# include <iostream>
# include <vector>
# include <algorithm>
# include <cstddef>
# include <iterator>
# include <cassert>

namespace combinat
{
  class boolean_matrix
  {
    ////////////////////////////////////////////////////////////////////////////
    // friends
    ////////////////////////////////////////////////////////////////////////////

    // typedefs ----------------------------------------------------------------
    typedef typename std::vector<std::uint32_t> container;
    typedef typename container::iterator iterator;
    typedef typename container::const_iterator const_iterator;

    // reading/writing ---------------------------------------------------------
    friend std::ostream& operator<<(std::ostream& os,
                                    boolean_matrix const& A) {
      std::copy(A.cbegin(),A.cend(),
                std::ostream_iterator<std::uint32_t>(os," "));
      os << '\n';
      return os;
    }

    friend std::istream& operator>>(std::istream& is, boolean_matrix& A) {
      std::for_each(A.begin(),A.end(),[&](auto &x){is >> x;});
      return is;
    }

    // arithmetic operators ----------------------------------------------------
    friend boolean_matrix operator*(boolean_matrix const&, boolean_matrix const&);
    friend std::uint32_t operator*(boolean_matrix const&, std::uint32_t);
    friend boolean_matrix operator+(boolean_matrix const&, boolean_matrix const&);

    ////////////////////////////////////////////////////////////////////////////
    // public interface
    ////////////////////////////////////////////////////////////////////////////

  public:
    // hashing -----------------------------------------------------------------
    struct hash_func
    {
      std::size_t operator()(boolean_matrix const& A) const {
        std::size_t seed{A.dim()};
        for (auto x : A.data()) {
          x = ((x >> 16) ^ x) * 0x45d9f3b;
          x = ((x >> 16) ^ x) * 0x45d9f3b;
          x = (x >> 16) ^ x;
          seed ^= x + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
      }
    };

    // member comparison operators ---------------------------------------------
    bool operator==(boolean_matrix const&) const = default;
    auto operator<=>(boolean_matrix const&) const = default;

    // member arithmetic operators ---------------------------------------------
    boolean_matrix& operator+=(boolean_matrix const& A) {
      assert(dim() == A.dim());
      std::transform(begin(), end(), A.cbegin(), begin(), [&](auto x, auto y){
        return x ^ y;
      });
      return *this;
    }

    boolean_matrix& operator*=(boolean_matrix const& A) {
      assert(dim() == A.dim());
      *this = *this * A;
      return *this;
    }

    boolean_matrix transpose() const;

    // data getters/mutators ---------------------------------------------------
    void print() const;
    boolean_matrix inverse() const;
    bool invertible() const;
    std::size_t dim() const {return M.size();}

    std::uint32_t& operator[](std::size_t i) & {return M[i];}
    std::uint32_t operator[](std::size_t i) && {return M[i];}
    std::uint32_t const& operator[](std::size_t i) const& {return M[i];}

    container& data() & {return M;}
    container data() && {return std::move(M);}
    container const& data() const& {return M;}

    std::uint32_t at(std::size_t i, std::size_t j) const
    {return (M[i] & (1U << (dim() - j - 1))) ? 1 : 0;}

    void resize(std::size_t n) {M.resize(n);}

    // iterators ---------------------------------------------------------------
    iterator begin() & {return M.begin();}
    iterator begin() && {return M.begin();}
    iterator end() & {return M.end();}
    iterator end() && {return M.end();}
    const_iterator cbegin() && {return M.cbegin();}
    const_iterator cbegin() const& {return M.cbegin();}
    const_iterator cend() && {return M.cend();}
    const_iterator cend() const& {return M.cend();}

    // assignment --------------------------------------------------------------
    boolean_matrix& operator=(boolean_matrix && A) & noexcept = default;
    boolean_matrix& operator=(boolean_matrix const& A) & = default;

    // constructors/destructors ------------------------------------------------
    boolean_matrix() = default;
    boolean_matrix(boolean_matrix const&) = default;
    boolean_matrix(boolean_matrix &&) noexcept = default;
    explicit boolean_matrix(container const& v)
      : M{v} {}
    explicit boolean_matrix(container && v)
      : M{std::move(v)} {}
    explicit boolean_matrix(std::size_t n)
      : M(n,0) {}
    ~boolean_matrix() = default;

    ////////////////////////////////////////////////////////////////////////////
    // private interface
    ////////////////////////////////////////////////////////////////////////////

  private:
    container M;
  };

  // standard matrices ---------------------------------------------------------
  inline
  boolean_matrix identity_matrix32(std::size_t n)
  {
    boolean_matrix I{n};
    for ( std::size_t i{0}; i < n; i++ )
      I[i] |= (1U << (n - i -1));
    return I;
  }

  inline
  boolean_matrix zeros_matrix32(std::size_t n)
  {
    return boolean_matrix{n};
  }

  inline
  boolean_matrix ones_matrix32(std::size_t n)
  {
    boolean_matrix J{n};
    std::size_t i,j;
    for ( i = 0; i < n; i++ )
      for ( j = 0; j < n; j++ )
        J[i] |= (1U << (n - j - 1));
    return J;
  }
}

# endif
