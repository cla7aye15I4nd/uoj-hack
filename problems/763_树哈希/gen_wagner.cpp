// gen_wagner.cpp — hack generator for UOJ 763 (树哈希).
//
// Targets the (very common) deterministic tree-hash scheme
//
//     h[leaf] = C,   h[u] = C + sum over children of F(h[v])   (mod 2^64)
//
// where F is a bijective xorshift mixer. Such a hash is a *sum* of a fixed
// function of each child hash, so two parents whose child-hash multisets
// have equal ΣF collide. The attack:
//
//   1. Build a huge pool of *achievable* subtree hashes:
//        star(k)   = C + k·F(C)                      (a node with k leaves)
//        T(K)      = C + Σ F(star(k)) for multiset K  (a node with stars)
//   2. Wagner 8-tree search for 8 pool values v1..v4, w1..w4 with
//        F(v1)+F(v2)+F(v3)+F(v4) ≡ F(w1)+F(w2)+F(w3)+F(w4)  (mod 2^64).
//   3. Emit: root R with children P1{v1..v4} and P2{w1..w4}.
//      Then h(P1) = h(P2) exactly, but P1 ≇ P2 (all 8 subtrees pairwise
//      non-isomorphic), so the weak solution undercounts by ≥ 1.
//
// Usage:
//   g++ -O2 -o gen gen_wagner.cpp
//   ./gen <C> <step...> <out.in> <seed>
//     <step>   signed ints, applied left-to-right: >0 → x^=x<<s, <0 → x^=x>>|s|;
//              +N → x += N (constant add inside the mixer);
//              ~N → arithmetic right shift x ^= (i64)x>>N (for signed mixers)
//   e.g. (submission #895872):  ./gen 114514 13 -7 17 hack.in 1
//        (submission #895907):  ./gen 114514 11 -4 5 -14 hack_895907.in 2
//        (submission #872670):  ./gen 1 11 -4 5 -13 hack_872670.in 3
//        (submission #872074):  ./gen 1 +10961145 13 ~7 17 hack_872074.in 4
//
// The generator *verifies* its own output: it re-simulates the target hash on
// the emitted tree, asserts h(P1) == h(P2), and asserts the weak answer is
// strictly less than the exact (canonical-form) answer.

#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;

static u64 C;
static vector<pair<char,int>> steps;  // ('a',k) → x+=k; ('l',k) → x^=x<<k;
                                        // ('r',k) → logical x^=x>>k;
                                        // ('A',k) → arithmetic x^=(i64)x>>k (signed >>)
static u64 F(u64 x) {
    for (auto [op, s] : steps) {
        if (op == 'a')      x += (u64)s;
        else if (op == 'l') x ^= x << s;
        else if (op == 'A') x ^= (u64)((long long)x >> s);
        else                x ^= x >> s;
    }
    return x;
}

// ---------- RNG ----------
static mt19937_64 rng64;

static u64 rnd64() { return rng64(); }

// ---------- pool of achievable hashes ----------
// K multiset: m ∈ [1..4] stars, star sizes k ∈ [1..KMAX], sorted.
static const int KMAX = 500;
static const int MAXM = 4;

static u64 packK(const vector<int>& k) {  // k sorted, size 1..4, values 1..KMAX
    u64 key = (u64)k.size();
    int off = 3;
    for (int x : k) { key |= (u64)x << off; off += 10; }
    return key;
}
static vector<int> unpackK(u64 key) {
    int m = key & 7;
    vector<int> k;
    for (int i = 0; i < m; i++) k.push_back((key >> (3 + 10 * i)) & 1023);
    return k;
}

static u64 starHash(int k) { return C + (u64)k * F(C); }

static u64 THash(const vector<int>& K) {  // hash of node whose children are stars K
    u64 h = C;
    for (int k : K) h += F(starHash(k));
    return h;
}

// ---------- tree builder ----------
struct Builder {
    vector<pair<int,int>> edges;
    int n = 0;
    int newNode() { return ++n; }
    // emits a subtree T(K): node with children star(k1..km); returns its id
    int emitT(const vector<int>& K) {
        int c = newNode();
        for (int k : K) {
            int s = newNode();          // star center
            edges.push_back({c, s});
            for (int i = 0; i < k; i++) {
                int leaf = newNode();
                edges.push_back({s, leaf});
            }
        }
        return c;
    }
};

// simulate the target hash on the built tree (independent check)
static vector<u64> simWeak(const Builder& b) {
    int n = b.n;
    vector<vector<int>> g(n + 1);
    for (auto [u, v] : b.edges) { g[u].push_back(v); g[v].push_back(u); }
    vector<int> par(n + 1, 0), order;
    vector<int> st = {1}; par[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : g[u]) if (v != par[u]) { par[v] = u; st.push_back(v); }
    }
    vector<u64> h(n + 1);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        u64 acc = C;
        for (int v : g[u]) if (v != par[u]) acc += F(h[v]);
        h[u] = acc;
    }
    return h;
}

// exact isomorphism-class count (canonical forms)
static long long trueAnswer(const Builder& b) {
    int n = b.n;
    vector<vector<int>> g(n + 1);
    for (auto [u, v] : b.edges) { g[u].push_back(v); g[v].push_back(u); }
    vector<int> par(n + 1, 0), order;
    vector<int> st = {1}; par[1] = -1;
    while (!st.empty()) {
        int u = st.back(); st.pop_back();
        order.push_back(u);
        for (int v : g[u]) if (v != par[u]) { par[v] = u; st.push_back(v); }
    }
    map<vector<int>, int> canon;
    vector<int> cid(n + 1);
    for (int i = (int)order.size() - 1; i >= 0; i--) {
        int u = order[i];
        vector<int> ch;
        for (int v : g[u]) if (v != par[u]) ch.push_back(cid[v]);
        sort(ch.begin(), ch.end());
        auto it = canon.find(ch);
        if (it == canon.end()) { int id = (int)canon.size() + 1; canon.emplace(ch, id); cid[u] = id; }
        else cid[u] = it->second;
    }
    return (long long)canon.size();
}

// ---------- Wagner 8-tree ----------
static const int LOGB = 21;              // level-1/2 match bits
static const u64 M21 = (1ULL << LOGB) - 1;
static const u64 M22v = (1ULL << 22) - 1;

struct Elem { u64 val; u64 key; };        // val = F(T(K)), key = packed K

struct Pair1 { u64 sum; int ia, ib; };    // level-1 pair (lists 2i, 2i+1), sum ≡ 0 mod 2^21
struct Quad  { u64 sum; int idx[4]; };    // level-2 quad, sum ≡ 0 mod 2^42

// match: find pairs (x from A, y from B) with (x.val + y.val) ≡ 0 mod 2^LOGB
static vector<Pair1> matchLevel1(const vector<Elem>& A, const vector<Elem>& B, int ai, int bi) {
    vector<int> ord(B.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return (B[x].val & M21) < (B[y].val & M21); });
    vector<Pair1> out;
    for (int ia = 0; ia < (int)A.size(); ia++) {
        u64 need = (M21 + 1 - (A[ia].val & M21)) & M21;   // (-a) mod 2^21
        // binary search bucket [need, need] in sorted ord
        int lo = 0, hi = (int)ord.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if ((B[ord[mid]].val & M21) < need) lo = mid + 1; else hi = mid;
        }
        for (int p = lo; p < (int)ord.size() && (B[ord[p]].val & M21) == need; p++) {
            int ib = ord[p];
            out.push_back({A[ia].val + B[ib].val, ia, ib});
            if (out.size() > 4000000u) break;  // safety cap
        }
    }
    (void)ai; (void)bi;
    return out;
}

// match: quads (p from P, q from Q) with (p.sum + q.sum) ≡ 0 mod 2^42
static vector<Quad> matchLevel2(const vector<Pair1>& P, const vector<Pair1>& Q) {
    vector<int> ord(Q.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) { return ((Q[x].sum >> LOGB) & M21) < ((Q[y].sum >> LOGB) & M21); });
    vector<Quad> out;
    for (int i = 0; i < (int)P.size(); i++) {
        u64 t1 = (P[i].sum >> LOGB) & M21;
        u64 need = (M21 + 1 - t1) & M21;
        int lo = 0, hi = (int)ord.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (((Q[ord[mid]].sum >> LOGB) & M21) < need) lo = mid + 1; else hi = mid;
        }
        for (int p = lo; p < (int)ord.size() && ((Q[ord[p]].sum >> LOGB) & M21) == need; p++) {
            int j = ord[p];
            Quad q{P[i].sum + Q[j].sum, {P[i].ia, P[i].ib, Q[j].ia, Q[j].ib}};
            out.push_back(q);
            if (out.size() > 4000000u) break;
        }
    }
    return out;
}

int main(int argc, char** argv) {
    if (argc < 5) {
        fprintf(stderr, "usage: %s <C> <shift...> <out.in> <seed>\n", argv[0]);
        return 2;
    }
    C = strtoull(argv[1], nullptr, 10);
    for (int i = 2; i < argc - 2; i++) {
        string s = argv[i];
        if (s[0] == '+') steps.push_back({'a', atoi(s.c_str() + 1)});
        else if (s[0] == '~') steps.push_back({'A', atoi(s.c_str() + 1)});
        else if (atoi(s.c_str()) > 0) steps.push_back({'l', atoi(s.c_str())});
        else steps.push_back({'r', -atoi(s.c_str())});
    }
    const char* outPath = argv[argc - 2];
    rng64.seed(strtoull(argv[argc - 1], nullptr, 10) ^ 0x9e3779b97f4a7c15ULL);

    // sanity: star hashes distinct for k = 0..KMAX
    {
        u64 d = F(C);
        int s = 0;
        while (d && (d & 1) == 0) { s++; d >>= 1; }
        if (64 - s <= 10) {
            fprintf(stderr, "v2(F(C)) = %d too large: stars collide\n", s);
            return 1;
        }
    }

    const int N = 1 << 20;   // per-list size
    static vector<Elem> L[8];
    {
        vector<u64> keys;
        keys.reserve((size_t)8 * N + 100000);
        unordered_set<u64> seen;
        seen.reserve((size_t)16 * N);
        while ((int)keys.size() < 8 * N) {
            int m = 1 + (int)(rnd64() % MAXM);
            vector<int> k(m);
            for (auto& x : k) x = 1 + (int)(rnd64() % KMAX);
            sort(k.begin(), k.end());
            u64 key = packK(k);
            if (seen.insert(key).second) keys.push_back(key);
        }
        // deterministic-ish split into 8 lists.
        // Lists 0..3 hold F(T(K)); lists 4..7 hold **negated** F(T(K)), so the
        // Wagner zero-sum  F(v1)+..+F(v4) + (−F(w1))+..+(−F(w4)) ≡ 0  encodes
        // the *equality*  ΣF(v) = ΣF(w)  that makes the two parents collide.
        for (int i = 0; i < 8; i++) {
            L[i].reserve(N);
            for (int j = 0; j < N; j++) {
                u64 key = keys[(size_t)i * N + j];
                auto K = unpackK(key);
                u64 v = F(THash(K));
                if (i >= 4) v = (u64)0 - v;
                L[i].push_back({v, key});
            }
        }
    }
    fprintf(stderr, "lists built (8 x %d)\n", N);

    // level 1
    static vector<Pair1> P[4];
    for (int i = 0; i < 4; i++) {
        P[i] = matchLevel1(L[2 * i], L[2 * i + 1], 2 * i, 2 * i + 1);
        fprintf(stderr, "P[%d] = %zu\n", i, P[i].size());
        if (P[i].empty()) { fprintf(stderr, "level-1 empty, increase N\n"); return 1; }
    }

    // level 2
    vector<Quad> Q1 = matchLevel2(P[0], P[1]);
    vector<Quad> Q2 = matchLevel2(P[2], P[3]);
    fprintf(stderr, "Q1 = %zu, Q2 = %zu\n", Q1.size(), Q2.size());
    if (Q1.empty() || Q2.empty()) { fprintf(stderr, "level-2 empty, increase N\n"); return 1; }

    // level 3: match Q1 + Q2 ≡ 0 mod 2^64
    vector<int> ord(Q2.size());
    iota(ord.begin(), ord.end(), 0);
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        return ((Q2[x].sum >> 42) & M22v) < ((Q2[y].sum >> 42) & M22v);
    });
    long long tried = 0, found = 0;
    for (const auto& q1 : Q1) {
        u64 u1 = (q1.sum >> 42) & M22v;
        u64 need = (M22v + 1 - u1) & M22v;
        int lo = 0, hi = (int)ord.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (((Q2[ord[mid]].sum >> 42) & M22v) < need) lo = mid + 1; else hi = mid;
        }
        for (int p = lo; p < (int)ord.size() && ((Q2[ord[p]].sum >> 42) & M22v) == need; p++) {
            const Quad& q2 = Q2[ord[p]];
            tried++;
            if (q1.sum + q2.sum != 0) continue;   // must be exactly 0 mod 2^64
            // gather the 8 K keys
            u64 keys[8] = {
                L[0][q1.idx[0]].key, L[1][q1.idx[1]].key, L[2][q1.idx[2]].key, L[3][q1.idx[3]].key,
                L[4][q2.idx[0]].key, L[5][q2.idx[1]].key, L[6][q2.idx[2]].key, L[7][q2.idx[3]].key,
            };
            bool dup = false;
            for (int a = 0; a < 8 && !dup; a++)
                for (int b = a + 1; b < 8; b++)
                    if (keys[a] == keys[b]) { dup = true; break; }
            if (dup) continue;
            // hashes must also be pairwise distinct (safety)
            u64 hs[8];
            for (int a = 0; a < 8; a++) hs[a] = THash(unpackK(keys[a]));
            bool hdup = false;
            for (int a = 0; a < 8 && !hdup; a++)
                for (int b = a + 1; b < 8; b++)
                    if (hs[a] == hs[b]) { hdup = true; break; }
            if (hdup) continue;

            // build the tree: root R { P1{T0..T3}, P2{T4..T7} }
            Builder b;
            int R = b.newNode();
            int P1 = b.newNode(); b.edges.push_back({R, P1});
            int P2 = b.newNode(); b.edges.push_back({R, P2});
            for (int a = 0; a < 4; a++) {
                int t = b.emitT(unpackK(keys[a]));
                b.edges.push_back({P1, t});
            }
            for (int a = 4; a < 8; a++) {
                int t = b.emitT(unpackK(keys[a]));
                b.edges.push_back({P2, t});
            }

            // self-verification
            auto h = simWeak(b);
            assert(h[P1] == h[P2]);
            u64 sumL = 0, sumR = 0;
            for (int a = 0; a < 4; a++) sumL += F(hs[a]);
            for (int a = 4; a < 8; a++) sumR += F(hs[a]);
            assert(sumL == sumR);
            set<u64> wh(h.begin() + 1, h.end());
            long long weak = (long long)wh.size();
            long long tru = trueAnswer(b);
            assert(weak < tru);
            assert((int)b.edges.size() == b.n - 1);

            FILE* f = fopen(outPath, "w");
            fprintf(f, "%d\n", b.n);
            for (auto [u, v] : b.edges) fprintf(f, "%d %d\n", u, v);
            fclose(f);

            found++;
            fprintf(stderr, "SOLUTION: n=%d  h(P1)=h(P2)=%llu  weak=%lld true=%lld (diff %lld)\n",
                    b.n, (unsigned long long)h[P1], weak, tru, tru - weak);
            printf("wrote %s: n=%d nodes, weak=%lld, true=%lld\n", outPath, b.n, weak, tru);
            return 0;
        }
        if (found) break;
    }
    fprintf(stderr, "no solution among %lld candidates — rerun with another seed / larger N\n", tried);
    return 1;
}
