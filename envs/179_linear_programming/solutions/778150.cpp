// Begin templates/numerical/simplex.hpp
#ifndef SIMPLEX
#define SIMPLEX

// Begin ../common_header.hpp
#ifndef COMMON_HEADER
#define COMMON_HEADER

// C headers
#include <cassert>
#include <climits>
#include <cmath>
#include <cstdlib>
#include <cstring>

// Core utilities
#include <iostream>
#include <iomanip>
#include <utility>
#include <compare>
#include <type_traits>
#include <concepts>
#include <functional>
#include <tuple>
#include <bitset>
#include <numeric>
#include <limits>
#include <algorithm>
#include <ranges>
#include <random>
#include <chrono>

// Containers
#include <array>
#include <vector>
#include <deque>
#include <list>
#include <stack>
#include <queue>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>

// Non-standard extensions
#include <ext/pb_ds/assoc_container.hpp>

#define fast_io std::ios::sync_with_stdio(false), std::cin.tie(nullptr)
#define hash_table __gnu_pbds::gp_hash_table
#define rand rng

std::mt19937_64 rng(std::chrono::steady_clock::now().time_since_epoch().count());

using sz_t = uint32_t;

#endif // COMMON_HEADER
// End ../common_header.hpp

// A linear programming solver using simplex tableau.
// The problem is in the form as min_x c^Tx s.t. Ax <= b, x >= 0.
// A in R^{m x n}, b in R^m, c in R^n are all 0-indexed.
// Complexity: O(m * n * #pivots).
template <typename T>
class SimplexLPSolver {
    int m, n;                         // Number of constraints and variables.
    std::vector<std::vector<T>> tab;  // Compressed tableau (transposed): (A^T, c; b^T, 0).
    std::vector<int> B, N;            // Basic and nonbasic variables.
    T eps;                            // Precision.
public:
    enum class Status { Infeasible = -1, Bounded = 0, Unbounded = 1 } status;
    int neg_count, iter_count;
private:
    int sgn(T v) const { return v > eps ? 1 : (v < -eps ? -1 : 0); }
    // Gain from moving along an edge. (steepest edge rule)
    // Used to choose the entering variable.
    // Column Y is used as the reduced costs. 
    T gain(int i, int y) const {
        if (sgn(tab[i][y]) != -1) return T(0);
        T ssq(0);
        for (int j = 0; j != m; ++j) {
            ssq += tab[i][j] * tab[i][j];
        }
        return tab[i][y] * tab[i][y] / ssq;
    }
    // Leaving rule. (effectively no rule implemented)
    bool leaving_first(int y1, int y2) const {
        return B[y1] < B[y2];
    }
    // Pivot on (N[x], B[y]).
    void pivot(int x, int y, bool neg = false) {
        std::swap(N[x], B[y]);        
        T v = T(-1) / tab[x][y];
        for (int j = 0; j <= m + 1; ++j) {
            tab[x][j] = j == y ? -v : v * tab[x][j];
        }
        for (int i = 0; i <= n; ++i) {
            if (i == x) continue;
            v = tab[i][y];
            tab[i][y] = T(0);
            for (int j = 0; j <= m + 1; ++j) {
                tab[i][j] += v * tab[x][j];
            }
        }
        if (neg) tab[x][m + 1] += T(1);
    }
    // First phase: find an initial BFS.
    // Return false if no feasible solution.
    bool initialize() {
        while (neg_count) {
            int x = -1;
            T max_gain(0);
            for (int i = 0; i < n; ++i) {
                auto tmp = gain(i, m + 1);
                if (tmp > max_gain) {
                    max_gain = tmp;
                    x = i;
                }
            }
            if (x == -1) return false;
            int y = -1;
            auto sy = -1;
            for (int j = 0; j < m; ++j) {
                auto sj = sgn(tab[x][j]);
                if (sj == (B[j] < 0 ? -1 : 1)) {
                    if (y == -1) {
                        y = j;
                        sy = sj;
                        continue;
                    }
                    auto s = sj * sy * sgn(tab[n][j] * tab[x][y] - tab[n][y] * tab[x][j]);
                    if (!s) s = leaving_first(j, y) ? -1 : 1;
                    if (s == -1) {
                        y = j;
                        sy = sj;
                    }
                }
            }
            if (B[y] < 0) {
                --neg_count;
                B[y] = ~B[y];
                pivot(x, y, true);
            } else {
                pivot(x, y);
            }            
        }
        return true;
    }
    // Second phase: find an optimal BFS.
    // Return false if the problem is unbounded.
    bool simplex() {
        while (true) {
            int x = -1;
            T max_gain(0);
            for (int i = 0; i < n; ++i) {
                auto tmp = gain(i, m);
                if (tmp > max_gain) {
                    max_gain = tmp;
                    x = i;
                }
            }
            if (x == -1) break;
            int y = -1;
            for (int j = 0; j < m; ++j) {
                if (sgn(tab[x][j]) != 1) continue;
                if (y == -1) {
                    y = j;
                } else {
                    auto s = sgn(tab[n][j] * tab[x][y] - tab[n][y] * tab[x][j]);
                    if (!s) s = leaving_first(j, y) ? -1 : 1;
                    if (s == -1) y = j;
                }
            }
            if (y == -1) return false;
            pivot(x, y);
        }
        return true;
    }
public:
    SimplexLPSolver(
        const std::vector<std::vector<T>>& A, 
        const std::vector<T>& b, const std::vector<T>& c, T eps
    ) : m(b.size()), n(c.size()), tab(1 + n, std::vector<T>(2 + m)), B(m), N(n), eps(eps), neg_count(0) {
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                tab[i][j] = A[j][i];
            }
            tab[i][m] = c[i];
        }
        std::copy(b.begin(), b.end(), tab[n].begin());
        std::iota(N.begin(), N.end(), 0);
        std::iota(B.begin(), B.end(), n);  
        for (int j = 0; j < m; ++j) {
            if (sgn(tab[n][j]) == -1) {
                for (int i = 0; i <= n; ++i) {
                    tab[i][m + 1] += tab[i][j];
                }
                B[j] = ~B[j];
                ++neg_count;
            }
        }      
    }
    void solve() { status = initialize() ? (simplex() ? Status::Bounded : Status::Unbounded) : Status::Infeasible; }
    Status get_status() const { return status; }
    T optimum_value() const { return -tab[n][m]; }
    std::vector<T> solution() const {
        std::vector<T> x(n);
        for (int j = 0; j < m; ++j) {
            if (B[j] < n) x[B[j]] = tab[n][j];
        }
        return x;
    }
};

#endif // SIMPLEX
// End templates/numerical/simplex.hpp
// Begin templates/arithmetic/big_float.hpp
#ifndef BIG_FLOAT
#define BIG_FLOAT

// Begin ../common_header.hpp
// End ../common_header.hpp



constexpr int32_t pow10(uint32_t n) {
    return n ? pow10(n - 1U) * 10 : 1;
}

template <sz_t M, uint32_t L = 4U>
requires (M > 0) && (L >= 1U) && (L <= 8U)
class BigFloat {
public:
    using digit_t = int32_t;
    using exponent_t = int32_t;
    using working_digit_t = int64_t;
    static constexpr digit_t B = pow10(L);
    enum Sign { Positive = 1, Negative = -1, NaN = 0, PosInf = 2, NegInf = -2 };
private:
    std::array<digit_t, M> num;
    exponent_t exp;
    Sign sgn;
private:
    // Helper function to construct special floating numbers.
    constexpr void set_special(Sign special_sign) noexcept {
        std::ranges::fill(num, static_cast<digit_t>(0));
        exp = 0;
        sgn = special_sign;
    }
    // Helper function to check the rounding status.
    template <std::random_access_iterator Iter>
    static constexpr std::strong_ordering check_rounding(Iter b, Iter e) noexcept {
        if (b >= e || *b < (B >> 1)) return std::strong_ordering::less;
        if (*b > (B >> 1)) return std::strong_ordering::greater;
        while (++b != e) if (*b) return std::strong_ordering::greater;
        return std::strong_ordering::equal;
    }
    // Helper function for rounding rule. (round-to-nearest, ties to even)
    // Use std::partial_ordering argument to accept results of floating-point comparison.
    static constexpr bool needs_rounding(std::partial_ordering round, digit_t last_digit) noexcept {
        return round > 0 || (round == 0 && (last_digit & 1));
    }
    // Helper function to round up.
    template <std::random_access_iterator Iter>
    constexpr digit_t round_up(Iter b, Iter e) noexcept {
        working_digit_t carry{1};
        while (e-- != b) {
            carry += *e;
            *e = static_cast<digit_t>(carry >= B ? carry - B : carry);
            carry = static_cast<working_digit_t>(carry >= B ? 1 : 0);
        }
        return static_cast<digit_t>(carry);
    }
    // Helper function to remove leading zeros and tailing digits.
    template <std::random_access_iterator Iter>
    constexpr void normalize(Iter b, Iter e) noexcept {
        digit_t carry{0};
        for (; b != e && !(*b); ++b, --exp);
        if (b + M < e) {
            auto round = check_rounding(b + M, e);
            if (needs_rounding(round, b[M - 1])) {
                carry = round_up(b, b + M);
            }
            if (carry) {
                ++exp;
                num[0] = carry;
                std::copy(b, b + M - 1, num.begin() + 1);
            } else {
                std::copy(b, b + M, num.begin());
            }
        } else {
            std::copy(b, e, num.begin());
            std::fill(num.begin() + static_cast<int>(e - b), num.end(), digit_t{0});
        }
    }
    // Helper function for addition. (assume that x >= y >= 0)
    constexpr void add(const std::array<digit_t, M>& x, const std::array<digit_t, M>& y, sz_t d) noexcept {
        if (d > M || !y[0]) return (void)(num = x);
        std::vector<digit_t> digits(M + d + 1);
        for (sz_t i = 0; i != M; ++i) digits[1 + i] += x[i];
        for (sz_t i = 0; i != M; ++i) digits[d + 1 + i] += y[i];
        digit_t carry{0};
        for (sz_t i = M + d; ~i; --i) {
            carry += digits[i];
            digits[i] = carry >= B ? carry - B : carry;
            carry = static_cast<working_digit_t>(carry >= B ? 1 : 0);
        }
        ++exp;
        normalize(digits.begin(), digits.end());
    }
    // Helper function for subtraction. (assume that x >= y >= 0)
    constexpr void subtract(const std::array<digit_t, M>& x, const std::array<digit_t, M>& y, sz_t d) noexcept {
        if (d > M || !y[0]) return (void)(num = x);
        std::vector<digit_t> digits(M + d + 1);
        for (sz_t i = 0; i != M; ++i) digits[1 + i] += x[i];
        for (sz_t i = 0; i != M; ++i) digits[d + 1 + i] -= y[i];
        digit_t borrow{0};
        for (sz_t i = M + d; ~i; --i) {
            borrow += digits[i];
            digits[i] = borrow < 0 ? borrow + B : borrow;
            borrow = static_cast<working_digit_t>(borrow < 0 ? -1 : 0);
        }
        ++exp;
        normalize(digits.begin(), digits.end());
    }
    // Helper function for multiplication. (assume that x, y > 0)
    constexpr void multiply(const std::array<digit_t, M>& x, const std::array<digit_t, M>& y) noexcept {
        std::vector<working_digit_t> digits(M << 1);
        for (sz_t i = 0; i != M; ++i) {
            for (sz_t j = 0; j != M; ++j) {
                digits[1 + i + j] += static_cast<working_digit_t>(x[i]) * static_cast<working_digit_t>(y[j]);
            }
        }
        working_digit_t carry{0};
        for (sz_t i = (M << 1) - 1; ~i; --i) {
            carry += digits[i];
            digits[i] = carry % B;
            carry /= B;
        }
        ++exp;
        normalize(digits.begin(), digits.end());
    }
    // Helper function for division. (assume that x, y > 0)
    constexpr void divide(const std::array<digit_t, M>& x, const std::array<digit_t, M>& y) noexcept {
        std::vector<working_digit_t> divided(M << 1), digits(1 + M);
        std::copy(x.begin(), x.end(), divided.begin());
        long double y_head[3] = { 0.0l, 0.0l, 1.0l };
        for (sz_t i = 0; i != M && i != 3; ++i) {
            y_head[i] += y[i];
        }
        long double y_inv = 1 / (y_head[0] + (y_head[1] + y_head[2] / B) / B);
        for (sz_t i = 0; i != M; i += !divided[i]) {
            working_digit_t x_approx = divided[i] * B + divided[i + 1];
            working_digit_t q = std::max(divided[i], static_cast<working_digit_t>(y_inv * x_approx));
            working_digit_t borrow{0};
            for (sz_t j = M - 1; ~j; --j) {
                borrow += divided[i + j + 1] - q * y[j];
                divided[i + j + 1] = ((borrow % B) + B) % B;
                borrow = (borrow - divided[i + j + 1]) / B;
            }
            divided[i] += borrow;
            digits[i + 1] += q;
        }
        while (std::lexicographical_compare_three_way(divided.begin() + M, divided.end(), y.begin(), y.end()) >= 0) {
            working_digit_t borrow{0};
            for (sz_t i = M - 1; ~i; --i) {
                borrow += divided[i + M] - y[i];
                divided[i + M] = borrow < 0 ? borrow + B : borrow;
                borrow = static_cast<working_digit_t>(borrow < 0 ? -1 : 0);
            }
            ++digits.back();
        }
        working_digit_t carry{0};
        for (sz_t i = M - 1; ~i; --i) {
            carry += divided[i + M] << 1;
            divided[i + M] = carry >= B ? carry - B : carry;
            carry = static_cast<working_digit_t>(carry >= B ? 1 : 0);
        }
        auto round = divided[M - 1] ? std::strong_ordering::greater : std::lexicographical_compare_three_way(divided.begin() + M, divided.end(), y.begin(), y.end());
        carry = static_cast<working_digit_t>(needs_rounding(round, digits.back()) ? 1 : 0);
        for (sz_t i = M; ~i; --i) {
            carry += digits[i];
            digits[i] = carry % B;
            carry /= B;
        }
        normalize(digits.begin(), digits.end());
    }
    // Helper function for absolution value comparison. (Guaranteed no NaN or Inf.)
    static constexpr std::strong_ordering cmp_abs(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        if (lhs.is_zero()) return rhs.is_zero() ? std::strong_ordering::equal : std::strong_ordering::less;
        if (rhs.is_zero()) return std::strong_ordering::greater;
        return std::pair{ lhs.exp, lhs.num } <=> std::pair{ rhs.exp, rhs.num };
    }
public:
    // Default constructor.
    constexpr BigFloat() : num{}, exp(0), sgn(Sign::Positive) {}
    // Special values.
    static constexpr BigFloat nan() noexcept {
        BigFloat res;
        res.set_special(Sign::NaN);
        return res;
    }
    static constexpr BigFloat inf() noexcept {
        BigFloat res;
        res.set_special(Sign::PosInf);
        return res;
    }
    // Implicit type conversion.
    template <std::integral T>
    constexpr BigFloat(T v, exponent_t e = 0) : num{}, exp(e), sgn(v < 0 ? Sign::Negative : Sign::Positive) {
        std::vector<digit_t> digits;
        for (; v; v /= B) digits.emplace_back(std::abs(v % B));
        exp += static_cast<exponent_t>(digits.size());
        normalize(digits.rbegin(), digits.rend());
    }
    template <std::floating_point T>
    BigFloat(T v, exponent_t e = 0) : num{}, exp(e), sgn(std::signbit(v) ? Sign::Negative : Sign::Positive) {
        if (std::isnan(v)) {
            set_special(Sign::NaN);
        } else if (std::isinf(v)) {
            set_special(sgn == Sign::Negative ? Sign::NegInf : Sign::PosInf);
        } else if (v == T{0}) {
            set_special(sgn);
        } else {
            v = std::abs(v);
            exponent_t exponent = static_cast<int32_t>(std::ceil(std::log10(v) / L));
            T mantissa = v / std::pow(10, exponent);
            for (; mantissa >= T{1.0}; mantissa /= B, ++exponent);
            for (; mantissa < T{1.0} / B; mantissa *= B, --exponent);
            exp += exponent;
            sz_t max_precision = (std::numeric_limits<T>::digits10 - 1) / L + 1;
            max_precision = std::min(M, max_precision);
            for (sz_t i = 0; i < max_precision; ++i) {
                mantissa *= B;
                num[i] = static_cast<digit_t>(std::floor(mantissa));
                mantissa -= num[i];
            }
            digit_t carry{0};
            auto round = mantissa <=> T(0.5);
            if (needs_rounding(round, num.back())) {
                carry = round_up(num.begin(), num.begin() + max_precision);
                if (carry) {
                    std::copy_backward(num.begin(), num.end() - 1, num.end());
                    num[0] = carry;
                }
            }            
        }
    }
    template <std::floating_point T>
    constexpr operator T() const noexcept {
        if (is_nan()) return T{NAN};
        if (is_pos_inf()) return T{INFINITY};
        if (is_neg_inf()) return -T{INFINITY};
        T res{};
        for (auto x : std::views::reverse(num)) {
            res = (res + x) / B;
        }
        res *= pow(T{B}, exp);
        return sgn == Sign::Negative ? -res : res;
    }
    // Check if a special value.
    constexpr bool is_nan() const noexcept { return sgn == Sign::NaN; }
    constexpr bool is_pos_inf() const noexcept { return sgn == Sign::PosInf; }
    constexpr bool is_neg_inf() const noexcept { return sgn == Sign::NegInf; }
    constexpr bool is_inf() const noexcept { return is_pos_inf() || is_neg_inf(); }
    constexpr bool is_zero() const noexcept { return !is_nan() && !is_inf() && !num[0]; }
    // Comparison operators.
    friend constexpr std::partial_ordering operator<=>(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        if (lhs.is_nan() || rhs.is_nan()) return std::partial_ordering::unordered;
        if (lhs.is_zero() && rhs.is_zero()) return std::partial_ordering::equivalent;
        if (lhs.sgn != rhs.sgn) return lhs.sgn <=> rhs.sgn;
        if (lhs.is_inf()) return std::partial_ordering::equivalent;
        return (lhs.sgn > 0) ? cmp_abs(lhs, rhs) <=> 0 : 0 <=> cmp_abs(lhs, rhs);
    }
    friend constexpr bool operator==(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        if (lhs.is_nan() || rhs.is_nan()) return false;
        if (lhs.is_zero() && rhs.is_zero()) return true;
        if (lhs.sgn != rhs.sgn) return false;
        if (lhs.is_inf()) return true;
        return cmp_abs(lhs, rhs) == 0;
    }
    // Arithmetic operators.
    friend constexpr BigFloat operator+(const BigFloat& x) noexcept { return x; }
    friend constexpr BigFloat operator-(const BigFloat& x) noexcept {
        BigFloat res = x;
        res.sgn = (BigFloat::Sign)(-res.sgn);
        return res;
    }
    friend constexpr BigFloat abs(const BigFloat& x) noexcept {
        return x.sgn >= 0 ? x : -x;
    }
    friend constexpr BigFloat operator+(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        BigFloat res;
        if (lhs.is_nan() || rhs.is_nan() || (lhs.is_inf() && rhs.is_inf() && lhs.sgn != rhs.sgn)) {
            res.set_special(BigFloat::Sign::NaN);
        } else if (lhs.is_inf() || rhs.is_inf()) {
            res.set_special(lhs.sgn);
        } else if (lhs.sgn == rhs.sgn) {
            res.sgn = lhs.sgn;
            if (BigFloat::cmp_abs(lhs, rhs) >= 0) {
                res.add(lhs.num, rhs.num, lhs.exp - rhs.exp);
                res.exp += lhs.exp;
            } else {
                res.add(rhs.num, lhs.num, rhs.exp - lhs.exp);
                res.exp += rhs.exp;
            }
        } else {
            auto cmp = BigFloat::cmp_abs(lhs, rhs);
            if (cmp == 0) {
                return BigFloat();
            } else if (cmp > 0) {
                res.subtract(lhs.num, rhs.num, lhs.exp - rhs.exp);
                if (res.num[0]) {
                    res.sgn = lhs.sgn;
                    res.exp += lhs.exp;
                } else {
                    res.set_special(lhs.sgn);
                }
            } else {
                res.subtract(rhs.num, lhs.num, rhs.exp - lhs.exp);
                if (res.num[0]) {
                    res.sgn = rhs.sgn;
                    res.exp += rhs.exp;
                } else {
                    res.set_special(rhs.sgn);
                }
            }
        }
        return res;
    }
    friend constexpr BigFloat operator-(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        return lhs + (-rhs);
    }
    friend constexpr BigFloat operator*(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        BigFloat res;
        bool neg = (static_cast<int>(lhs.sgn) >= 0) != (static_cast<int>(rhs.sgn) >= 0);
        if (lhs.is_nan() || rhs.is_nan() || (lhs.is_zero() && rhs.is_inf()) || (lhs.is_inf() && rhs.is_zero())) {
            res.set_special(BigFloat::Sign::NaN);
        } else if (lhs.is_inf() || rhs.is_inf()) {
            res.set_special(neg ? BigFloat::Sign::NegInf : BigFloat::Sign::PosInf);
        } else if (lhs.is_zero() || rhs.is_zero()) {
            res.set_special(neg ? BigFloat::Sign::Negative : BigFloat::Sign::Positive);
        } else {
            res.sgn = neg ? BigFloat::Sign::Negative : BigFloat::Sign::Positive;
            res.exp = lhs.exp + rhs.exp - 1;
            res.multiply(lhs.num, rhs.num);
        }
        return res;
    }
    friend constexpr BigFloat operator/(const BigFloat& lhs, const BigFloat& rhs) noexcept {
        BigFloat res;
        bool neg = (static_cast<int>(lhs.sgn) >= 0) != (static_cast<int>(rhs.sgn) >= 0);
        if (lhs.is_nan() || rhs.is_nan() || (lhs.is_inf() && rhs.is_inf()) || (lhs.is_zero() && rhs.is_zero())) {
            res.set_special(BigFloat::Sign::NaN);
        } else if (lhs.is_inf() || rhs.is_zero()) {
            res.set_special(neg ? BigFloat::Sign::NegInf : BigFloat::Sign::PosInf);
        } else if (lhs.is_zero() || rhs.is_inf()) {
            res.set_special(neg ? BigFloat::Sign::Negative : BigFloat::Sign::Positive);
        } else {
            res.sgn = neg ? BigFloat::Sign::Negative : BigFloat::Sign::Positive;
            res.exp = lhs.exp - rhs.exp + 1;
            res.divide(lhs.num, rhs.num);
        }
        return res;
    }
    BigFloat& operator+=(const BigFloat& rhs) noexcept {
        return *this = *this + rhs;
    }
    BigFloat& operator-=(const BigFloat& rhs) noexcept {
        return *this = *this - rhs;
    }
    BigFloat& operator*=(const BigFloat& rhs) noexcept {
        return *this = *this * rhs;
    }
    BigFloat& operator/=(const BigFloat& rhs) noexcept {
        return *this = *this / rhs;
    }
    // I/O.
    friend std::ostream& operator<<(std::ostream& os, const BigFloat& x) {
        switch (x.sgn) {
            case BigFloat::Sign::NaN: os << "NaN"; break;
            case BigFloat::Sign::PosInf: os << "+Inf"; break;
            case BigFloat::Sign::NegInf: os << "-Inf"; break;
            case BigFloat::Sign::Negative: os << '-'; [[fallthrough]];
            case BigFloat::Sign::Positive:
                os << "0.";
                for (auto digit : x.num) {
                    os << std::setw(L) << std::setfill('0') << digit;
                }
                os << "e" << (x.exp * L);
        }
        return os;
    }
};

#endif // BIG_FLOAT
// End templates/arithmetic/big_float.hpp

int main() {
#ifndef ONLINE_JUDGE
    freopen("G:\\codes\\data.in", "r", stdin);
    freopen("G:\\codes\\data.out", "w", stdout);
#endif
    fast_io;
    using T = BigFloat<15>;
    std::cout << std::fixed << std::setprecision(15);
    int n, m, t;
    std::cin >> n >> m >> t;
    std::vector A(m, std::vector(n, T()));
    std::vector b(m, T()), c(n, T());
    int _x;
    for (auto& x : c) {
        std::cin >> _x;
        x = T(-_x);
    }
    for (int i = 0; i < m; ++i) {
        for (auto& x : A[i]) {
            std::cin >> _x;
            x = T(_x);
        }
        std::cin >> _x;
        b[i] = T(_x);
    }
    SimplexLPSolver solver(A, b, c, T(1, -10));
    solver.solve();
    switch (solver.get_status()) {
    case SimplexLPSolver<T>::Status::Infeasible: 
        std::cout << "Infeasible" << std::endl; break;
    case SimplexLPSolver<T>::Status::Unbounded: 
        std::cout << "Unbounded" << std::endl; break;
    case SimplexLPSolver<T>::Status::Bounded: 
        std::cout << -static_cast<long double>(solver.optimum_value()) << std::endl;
        if (t) {
            for (auto x : solver.solution()) {
                std::cout << static_cast<long double>(x) << ' ';
            }
            std::cout << std::endl;
        }
    }
    return 0;
}

