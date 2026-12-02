#include <bits/stdc++.h>

typedef unsigned long long ull;
typedef long double Lf;
typedef __float128 llf;

namespace BigFloat {
using std::cin;
using std::cout;
using std::endl;
using std::istream;
using std::ostream;

const int MAXS = 64;

struct integer {
    mutable unsigned a[MAXS];

    integer(int i = 0) : a() { a[0] = i; }

    unsigned &operator[](int i) const { return a[i]; }
};

const unsigned mask = (1u << 31) - 1;

bool operator<(const integer &a, const integer &b) {
    for (int i = MAXS - 1; i >= 0; --i) {
        if (a[i] != b[i]) {
            return a[i] < b[i];
        }
    }
    return false;
}

integer operator<<(const integer &a, int b) {
    integer r;
    int quo = b / 31, rem = b % 31;
    r[quo] = ((a[0] << rem) & mask);
    for (int i = quo + 1; i < MAXS; ++i) {
        r[i] = (((a[i - quo] << rem) | (a[i - quo - 1] >> (31 - rem))) & mask);
    }
    return r;
}

void operator+=(integer &a, const integer &b) {
    unsigned s = 0;
    for (int i = 0; i < MAXS; ++i) {
        s += a[i] + b[i];
        a[i] = (s & mask);
        s >>= 31;
    }
}

integer operator+(integer a, const integer &b) {
    a += b;
    return a;
}

void operator-=(integer &a, const integer &b) {
    int s = 0;
    for (int i = 0; i < MAXS; ++i) {
        s += a[i] - b[i];
        a[i] = (s & mask);
        s >>= 31;
    }
}

integer operator-(integer a, const integer &b) {
    a -= b;
    return a;
}

integer operator*(const integer &a, const integer &b) {
    integer r;
    for (int i = 0; i < MAXS; ++i) {
        if (a[i] == 0) {
            continue;
        }
        ull s = 0;
        for (int j = i; j < MAXS; ++j) {
            s += (ull)a[i] * b[j - i] + r[j];
            r[j] = (s & mask);
            s >>= 31;
        }
    }
    return r;
}

integer operator/(integer a, const integer &b) {
    integer r;
    int high;
    for (high = MAXS * 31 - 1; high >= 0; --high) {
        if ((b[high / 31] >> (high % 31)) & 1) {
            break;
        }
    }
    assert(high >= 0);
    bool any = false;
    for (int cur = MAXS * 31 - 1 - high; cur >= 0; --cur) {
        if (!any && ((a[(cur + high) / 31] >> ((cur + high) % 31)) & 1) == 0) {
            continue;
        }
        any = true;
        integer s = (b << cur);
        if (!(a < s)) {
            a -= s;
            r[cur / 31] |= (1u << (cur % 31));
        }
    }
    return r;
}

struct fixed_point {
    bool sign;
    integer i;

    fixed_point(int i = 0) : fixed_point(i < 0, integer(abs(i)) << (MAXS / 4 * 31)) {}

    fixed_point(bool sign, integer i) : sign(sign), i(i) {}
};

fixed_point operator+(const fixed_point &a, const fixed_point &b) {
    if (a.sign != b.sign) {
        if (a.i < b.i) {
            return fixed_point(b.sign, b.i - a.i);
        } else {
            return fixed_point(a.sign, a.i - b.i);
        }
    }
    return fixed_point(a.sign, a.i + b.i);
}

void operator+=(fixed_point &a, const fixed_point &b) { a = a + b; }

fixed_point operator-(const fixed_point &a, const fixed_point &b) { return a + fixed_point(!b.sign, b.i); }

void operator-=(fixed_point &a, const fixed_point &b) { a = a - b; }

fixed_point operator-(const fixed_point &a) { return fixed_point(!a.sign, a.i); }

void operator/=(fixed_point &a, const fixed_point &b) {
    a.sign ^= b.sign;
    a.i = (a.i << (MAXS / 4 * 31)) / b.i;
}

fixed_point operator*(const fixed_point &a, const fixed_point &b) {
    fixed_point r;
    r.sign = (a.sign ^ b.sign);
    memcpy(r.i.a, (a.i * b.i).a + MAXS / 4, sizeof(unsigned) * (MAXS / 2));
    return r;
}

fixed_point operator/(fixed_point a, const fixed_point &b) {
    a /= b;
    return a;
}

bool operator<(const fixed_point &a, const fixed_point &b) {
    if (a.sign != b.sign) {
        return a.sign;
    }
    if (a.sign) {
        return b.i < a.i;
    } else {
        return a.i < b.i;
    }
}

bool operator>(const fixed_point &a, const fixed_point &b) { return b < a; }

istream &operator>>(istream &in, fixed_point &val) {
    int i;
    in >> i;
    val.sign = (i < 0);
    val.i = (integer(abs(i)) << (MAXS / 4 * 31));
    return in;
}

ostream &operator<<(ostream &out, const fixed_point &val) {
    long double r = 0;
    for (int i = MAXS - 1; i >= 0; --i) {
        r = r * (1u << 31) + val.i[i];
    }
    for (int i = 0; i < MAXS / 4; ++i) {
        r /= (1u << 31);
    }
    return out << ((val.sign ? -1 : 1) * r);
}
}  // namespace BigFloat
using BigFloat::fixed_point;
using BigFloat::integer;
#include <bits/stdc++.h>

using std::cin;
using std::cout;
using std::endl;

const int MAXN = 205;

const fixed_point eps = fixed_point(false, integer(1) << (4 * 31));

// p、q 数组分别存储了非基变量与基变量的下表，矩阵 a 存储了单纯性表
int n, m, type, p[MAXN], q[MAXN];
fixed_point a[MAXN][MAXN];

// 浮点数的符号函数，有 eps 误差接受范围
int Sgn(fixed_point x) { return x > -eps && x < eps ? 0 : (x < 0 ? -1 : 1); }

// 转轴操作，q[x]、p[y] 分别为出入基变量的编号
void Pivot(int x, int y) {
    std::swap(q[x], p[y]);
    fixed_point t = a[x][y];
    for (int j = 0; j <= n; j++) {
        a[x][j] /= t;
    }
    a[x][y] = 1 / t;
    for (int i = 0; i <= m; i++) {
        t = a[i][y];
        if (i != x && Sgn(t)) {
            a[i][y] = 0;
            for (int j = 0; j <= n; j++) {
                a[i][j] -= t * a[x][j];
            }
        }
    }
}

// 单纯形算法主体，用两阶段法求解
void Simplex() {
    // 初始时 x_{1~n} 为非基变量，而添加的松弛变量 x_{n+1~n+m} 为基变量
    std::iota(p + 1, p + n + 1, 1);
    p[0] = 1e9;
    std::iota(q + 1, q + m + 1, n + 1);
    q[0] = 1e9;

    // 第一阶段：找到一组可行基解
    while (1) {
        int s = 0;
        for (int i = 1; i <= m; i++) {
            if (Sgn(a[i][0]) < 0 && q[i] < q[s]) {
                s = i;
            }
        }
        if (!s) {
            break;
        }
        int t = 0;
        for (int i = 1; i <= n; i++) {
            if (Sgn(a[s][i]) < 0 && p[i] < p[t]) {
                t = i;
            }
        }
        if (!t) {
            cout << "Infeasible\n";
            exit(0);
        }
        Pivot(s, t);
    }

    // 第二阶段：单纯形法迭代主体
    while (1) {
        int t = 0;
        for (int i = 1; i <= n; i++) {
            if (Sgn(a[0][i]) > 0 && p[i] < p[t]) {
                t = i;
            }
        }
        if (!t) {
            return;
        }
        int s = 0;
        for (int i = 1; i <= m; i++) {
            if (Sgn(a[i][t]) > 0) {
                if (!s) {
                    s = i;
                } else {
                    int o = Sgn(a[i][0] * a[s][t] - a[s][0] * a[i][t]);
                    if (o < 0 || !o && q[i] < q[s]) {
                        s = i;
                    }
                }
            }
        }
        if (!s) {
            cout << "Unbounded\n";
            exit(0);
        }
        Pivot(s, t);
    }
}

int main() {
    // input
    cin >> n >> m >> type;
    for (int j = 1; j <= n; j++) {
        cin >> a[0][j];
    }
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            cin >> a[i][j];
        }
        cin >> a[i][0];
    }

    Simplex();

    // output
    cout.precision(10);
    cout << -a[0][0] << endl;
    if (type) {
        for (int i = 1; i <= n; i++) {
            int k = 0;
            for (int j = 1; j <= m; j++) {
                if (q[j] == i) {
                    k = j;
                }
            }
            cout << (k ? a[k][0] : 0) << " ";
        }
        cout << endl;
    }

    return 0;
}
