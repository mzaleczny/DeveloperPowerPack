#pragma once
#include <limits>
#include <utility>
#include <thread>
#include <numeric>
#include <vector>
#include <ranges>

namespace Tilc
{

    /**
     * A few macros to use in template declarations in order to select
     * the correct function. These are annoying to read directly in the source code,
     * so I #define them here, and the source becomes more readable.
     * NOTE: if not keeping these macros on one line, use \ at end of line, and leave last line without "\"
     * or trouble will ensue.
     */
    #define IS_ITERATOR(X) typename std::enable_if<!std::is_same<typename std::iterator_traits<X>::value_type, void>::value>::type* =nullptr
    #define IS_CONVERTIBLE(FROM, TO) typename std::enable_if<std::is_convertible<FROM,TO>::value>::type* =nullptr

    /**
     * Utility function to work with numbers approximately equal to zero.
     * If eps == 0, does a "hard" comparison to 0.
     * Otherwise, uses a ball of radius eps around 0. If the scalar is inside
     * that ball, it is equivalent to 0.
     */
    template<typename T1, typename T2>
    inline bool IsScalarZero(T1 x, T2 eps = 0)
    {
        typedef typename std::common_type<T1, T2>::type T;
        T xx = static_cast<T>(x);
        T ee = static_cast<T>(eps);
        return std::abs(xx) <= ee;
    }

    /**
     * Compares 2 floating point numbers "relatively": if the numbers are
     * very large, differences are still "small" if they are "small"
     * relative to the magnitudes of the quantities.
     * _TODO_: need absolute difference comparison (not relative) too
     */
    template<typename T1, typename T2, typename T3>
    inline bool IsNearlyEqual(T1 x, T2 y, T3 eps = 0)
    {
        typedef typename std::common_type<T1, T2, T3>::type T;
        T xx = static_cast<T>(x);
        T yy = static_cast<T>(y);
        T ee = static_cast<T>(eps);
        if (xx == 0)
            return IsScalarZero(yy, ee);
        else if (yy == 0)
            return IsScalarZero(xx, ee);
        else
            return IsScalarZero((xx - yy) / min(xx, yy), ee);
    }

    constexpr const unsigned long long int UINT_LONGLONG_MAX = std::numeric_limits<unsigned long long int>::max();

    template <typename T> concept HasXOR = requires(T a, T b) { a ^ b; };
    template <typename T> concept Assignable = requires(T a, T b) { T(std::move(b)); b = std::move(a); };
    template <typename T> concept Comparable = requires(T a, T b) { a < b; };

    template <HasXOR T> void Swap(T& x, T& y)
    {
        x = x ^ y;
        y = x ^ y;
        x = x ^ y;
    }

    template <Assignable T> void Swap(T& x, T& y)
        requires (!HasXOR<T>)
    {
        T tmp(std::move(x));
        x = std::move(y);
        y = std::move(tmp);
    }

#ifndef __EMSCRIPTEN__
    // Parallel map. This function is much faster than parallel version of standard one from std library.
    template <typename Iter, typename F>
    void ParallelMap(Iter begin, Iter end, F&& f)
    {
        auto size = std::distance(begin, end);

        if (size <= 10000)
        {
            std::transform(begin, end, begin, std::forward<F>(f));
        }
        else
        {
            auto no_of_threads = std::thread::hardware_concurrency();
            auto part = size / no_of_threads;
            auto last = begin;

            std::vector<std::thread> threads;
            for (unsigned i = 0; i < no_of_threads; ++i)
            {
                if (i == no_of_threads - 1)
                {
                    last = end;
                }
                else
                {
                    std::advance(last, part);
                }

                threads.emplace_back([=, &f] {std::transform(begin, last, begin, std::forward<F>(f)); });

                begin = last;
            }

            for (auto & t : threads) t.join();
        }
    }

    // Parallel accumulate. This function is much faster than parallel version of standard one from std library.
    template <typename Iter, typename R, typename F>
    auto ParallelAccumulate(Iter begin, Iter end, R init, F&& op)
    {
        auto size = std::distance(begin, end);

        if (size <= 10000)
        {
            return std::accumulate(begin, end, init, std::forward<F>(op));
        }
        else
        {
            auto no_of_threads = std::thread::hardware_concurrency();
            auto part = size / no_of_threads;
            auto last = begin;

            std::vector<std::thread> threads;
            std::vector<R> values(no_of_threads);
            for (unsigned i = 0; i < no_of_threads; ++i)
            {
                if (i == no_of_threads - 1)
                {
                    last = end;
                }
                else
                {
                    std::advance(last, part);
                }

                threads.emplace_back([=, &op](R& result) {result = std::accumulate(begin, last, R{}, std::forward<F>(op)); },
                   std::ref(values[i]));

                begin = last;
            }

            for (auto & t : threads) t.join();

            return std::accumulate(std::begin(values), std::end(values), init, std::forward<F>(op));
        }
    }
#endif



    /* Usage of trim_view:
     * auto is_odd = [](int const n){return n%2 == 1;};
     * std::vector<int> n { 1,1,2,3,5,6,4,7,7,9 };
     * auto v = trim_view(n, is_odd);
     * rg::copy(v, std::ostream_iterator<int>(std::cout, " "));
     * prints 2 3 5 6 4
     * or
     * auto v = n | views::trim(is_odd);
     * rg::copy(v, std::ostream_iterator<int>(std::cout, " "));
    */
    template<std::ranges::input_range R, typename P> requires std::ranges::view<R>
    class trim_view : public std::ranges::view_interface<trim_view<R, P>>
    {
    private:
        R base_{};
        P pred_;
        mutable std::ranges::iterator_t<R> begin_{ std::begin(base_) };
        mutable std::ranges::iterator_t<R> end_{ std::end(base_) };
        mutable bool evaluated_ = false;

    private:
        void ensure_evaluated() const
        {
            if (!evaluated_)
            {
                while (begin_ != std::end(base_) && pred_(*begin_)) { begin_ = std::next(begin_); }
                while (end_ != begin_ && pred_(*std::prev(end_))) { end_ = std::prev(end_); }
                evaluated_ = true;
            }
        }

    public:
        trim_view() requires std::default_initializable<R> && std::default_initializable<P> = default;

        constexpr trim_view(R base, P pred)
           : base_(std::move(base))
           , pred_(std::move(pred))
           , begin_(std::begin(base_))
           , end_(std::end(base_))
        {}

        constexpr R base() const& { return base_; }
        constexpr R base()&& { return std::move(base_); }
        constexpr P const& pred() const { return pred_; }

        constexpr auto begin() const
        {
            ensure_evaluated(); return begin_;
        }
        constexpr auto end() const
        {
            ensure_evaluated(); return end_;
        }

        constexpr auto size() requires std::ranges::sized_range<R>
        {
            return std::distance(begin_, end_);
        }
        constexpr auto size() const requires std::ranges::sized_range<const R>
        {
            return std::distance(begin_, end_);
        }
    };

    template<class R, typename P>
    trim_view(R&& base, P pred)->trim_view<std::ranges::views::all_t<R>, P>;

    template<typename T>
    void QuickDelete(T& v, size_t idx)
    {
        if (idx < v.size())
        {
            v[idx] = std::move(v.back());
            v.pop_back();
        }
    }

    template<typename T>
    void QuickDelete(T& v, typename T::iterator it)
    {
        if (it < v.end())
        {
            *it = std::move(v.back());
            v.pop_back();
        }
    }

    // Swap map node values by key values
    template<typename M, typename K>
    bool MapNodeSwap(M& map, K key1, K key2)
    {
        auto node1{ map.extract(key1) };
        auto node2{ map.extract(key2) };
        if(node1.empty() || node2.empty())
        {
            return false;
        }
        swap(node1.key(), node2.key());
        map.insert(std::move(node1));
        map.insert(std::move(node2));
        return true;
    }
}
