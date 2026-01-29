# ifndef NECKLACES_H_INCLUDED
# define NECKLACES_H_INCLUDED

# include <stdexcept>
# include <cstddef>
# include <vector>
# include <mutex>
# include <algorithm>

# include <necklaces_unrestricted.h>
# include <necklaces_fixed_defs.h>

namespace combinat
{
  //////////////////////////////////////////////////////////////////////////////
  // unrestricted procedures
  //////////////////////////////////////////////////////////////////////////////

  // unrestricted necklaces ----------------------------------------------------

  template <typename T>
  void Necklace(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    std::vector<unsigned> a(N.n + 1);
    for ( auto &x : a ) x = 1;
    neck_unrestricted::Necklace_in(1, 1, N, args, a, mtx);
  }

  // unlabeled necklaces -------------------------------------------------------

  template <typename T>
  void NecklaceUnlabeled(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    std::vector<unsigned> a{neck_aux::strinit(N)}; a[0] = 1;
    neck_unrestricted::NecklaceUnlabeled_in(2, 1, 1, N, args, a, mtx);
  }

  // unrestricted bracelets ----------------------------------------------------

  template <typename T>
  void Bracelet(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    std::vector<unsigned> a{neck_aux::strinit(N)}; a[0] = 1;
    neck_unrestricted::Bracelet_in(1, 1, 0, 0, 0, false, N, a, args, mtx);
  }

  // unlabeled bracelets -------------------------------------------------------

  template <typename T>
  void BraceletUnlabeled(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    std::vector<unsigned> a{neck_aux::strinit(N)}; //a[0] = 1;
    std::vector<unsigned> ac{neck_aux::strinit(N)}; //ac[0] = 1;
    ac[1] = 2;
    neck_unrestricted::BraceletUnlabeled_in(2, 1, 1, 1, 1, 1, false, 0, 0, false,
                                             N, a, ac, args, mtx);
  }

  //////////////////////////////////////////////////////////////////////////////
  // fixed content procedures
  //////////////////////////////////////////////////////////////////////////////

  // fixed content necklaces ---------------------------------------------------

  template <typename T>
  void FCNecklace(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    int head = (int)N.k;
    std::vector<unsigned> a = neck_aux::strinit(N);

    std::vector<unsigned> run(N.n + 1);
    for ( auto &x : run ) x = 0;

    neck_fixed::cells_t avail{N.k};

    N.num[1]--;
    if ( N.num[1] == 0 ) avail.remove(1, head);

    neck_fixed::FCNecklace_in<T>(2,1,2,N,a,run,avail,head,args, mtx);
  }

  // unlabelled fixed content necklaces ----------------------------------------

  template <typename T>
  void FCNecklaceUnlabeled(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    if ( N.n & 1U )
      throw std::invalid_argument("The function FCNecklaceUnlabelled requires the neck_t object parameter n to be even.");

    N.k = 2;
    N.num.clear();
    N.num.resize(3);
    N.num[0] = 0;
    N.num[1] = N.n >> 1U;
    N.num[2] = N.n >> 1U;

    std::vector<unsigned> a = neck_aux::strinit(N);

    std::vector<unsigned> ones(N.n + 1);
    std::fill(ones.begin(), ones.end(), 0);

    std::vector<unsigned> zeros(N.n + 1);
    std::fill(zeros.begin(), zeros.end(), 0);

    N.num[1]--;
    zeros[1] = 1;

    neck_fixed::FCNecklaceUnlabeled_in<T>(2,1,1,2,1,N,a,ones,zeros,args,mtx);
  }

  // fixed content bracelets ---------------------------------------------------

  template <typename T>
  void FCBracelet(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    int head = (int)N.k;
    std::vector<unsigned> a = neck_aux::strinit(N);

    std::vector<unsigned> run(N.n + 1);
    std::fill(run.begin(), run.end(), 0);

    neck_fixed::cells_t avail{N.k};

    neck_fixed::blocks_t B{N.n};
    B.update(1);

    N.num[1]--;
    if ( N.num[1] == 0 ) avail.remove(1, head);
    neck_fixed::FCBracelet_in<T>(2,1,1,2,1,false,N,args,a,run,avail,head,B, mtx);
  }

  // unlabelled fixed content bracelets ----------------------------------------

  template <typename T>
  void FCBraceletUnlabeled(neck_t<T> &N, T &args, std::mutex *mtx)
  {
    if ( N.n & 1U )
      throw std::invalid_argument("The function FCBraceletUnlabelled requires the neck_t object parameter n to be even.");

    N.k = 2;
    N.num.clear();
    N.num.resize(3);
    N.num[0] = 0;
    N.num[1] = N.n >> 1U;
    N.num[2] = N.n >> 1U;

    std::vector<unsigned> a = neck_aux::strinit(N);
    std::vector<unsigned> ac = neck_aux::strinit(N); ac[1] = 2;

    std::vector<unsigned> ones(N.n + 1);
    std::fill(ones.begin(), ones.end(), 0);

    std::vector<unsigned> zeros(N.n + 1);
    std::fill(zeros.begin(), zeros.end(), 0);

    neck_fixed::blocks_t B{N.n};
    B.update(1U);

    neck_fixed::blocks_t BC{N.n};
    BC.update(2U);

    N.num[1]--;
    zeros[1] = 1;

    neck_fixed::FCBraceletUnlabelled_in<T>(2, 1, 1, 1, 0, 2, 1, 1, 1,
                                           false, false, N, args, a, ac, ones,
                                           zeros, B, BC, mtx);
  }
} // namespace combinat

# endif
