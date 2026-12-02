// =============================================================================
//  一般图最大匹配：带花树（Edmonds Blossom Algorithm）—— 初学者版
//  题目对应 UOJ #79（n <= 500，m <= n(n-1)/2 = 124750）
//
//  本文件是 UOJ 提交 195445 的可读性重写版：算法、运行结果与原版完全一致，
//  只是把宏定义、异或交换、指针队列、32MB 手写读入换成了初学者友好的写法。
//
//  一句话原理：
//    不断从"未匹配点"出发做交替 BFS 找增广路；一旦两条交替路撞在一起
//    （出现奇环，也就是"花"），就用 lca 找到花托、用并查集把整朵花缩成
//    一个点，然后继续 BFS；碰到未匹配点就沿 parent 回溯翻转，匹配数 +1。
//
//  交替 BFS 中每个点只有三种状态（color 数组）：
//    -1 未访问  |  0 偶点（外点，到根的距离为偶数，在队列里）  |  1 奇点（内点）
//
//  三个核心函数：
//    findBlossom(x)       并查集：x 当前属于哪朵花（代表元 = 花托）
//    lca(x, y)            两条交替路第一次相遇的那个偶点，就是花托
//    contract(x, y, base) 把 x 到 base 这一圈缩到 base 上（开花的实际动作）
// =============================================================================

#include <cstdio>
#include <algorithm>
using namespace std;

const int MAXN = 505;      // 点数上限（本题 n <= 500，多开几位防越界）
const int MAXE = 250005;   // 边数组大小：无向边要存两条，2 * 124750 = 249500

int n, m;

// -----------------------------------------------------------------------------
//  链式前向星存图（无向图，每条边正反各存一次）
// -----------------------------------------------------------------------------
int head[MAXN], nxtEdge[MAXE], to[MAXE], edgeCnt = 0;

void addEdge(int u, int v) {
    to[++edgeCnt] = v;
    nxtEdge[edgeCnt] = head[u];
    head[u] = edgeCnt;
}

// -----------------------------------------------------------------------------
//  匹配状态
// -----------------------------------------------------------------------------
int matchTo[MAXN];  // matchTo[u]：u 的匹配点；0 表示 u 还未匹配

int parent[MAXN];   // parent[u]：交替树上 u 的"父亲"，沿非匹配边方向
                    //   奇点 u：parent[u] 是"用哪条非匹配边把 u 拉进树"的那个偶点
                    //   偶点 u：平时不记录；缩花时会被改写成指向花托方向，
                    //           这样整朵花内部就形成一条通向花托的链

int blossom[MAXN];  // 并查集：blossom[u] 指向 u 所属那朵花的代表元（花托）

int color[MAXN];    // -1 未访问，0 偶点（外点），1 奇点（内点）

int que[MAXN], qHead, qTail;  // 手写 BFS 队列（begin 队头，end 队尾，左闭右开）

int seenAt[MAXN], timer;      // lca 专用时间戳：seenAt[x] == timer 表示本轮踩过 x
                              // 用时间戳代替每次 memset，省 O(n) 清空

// -----------------------------------------------------------------------------
//  并查集：查询 x 所在花的代表元（路径压缩）
// -----------------------------------------------------------------------------
int findBlossom(int x) {
    if (blossom[x] == x) return x;
    return blossom[x] = findBlossom(blossom[x]);
}

// -----------------------------------------------------------------------------
//  lca：求两个偶点 x、y 在交替树上的最近公共祖先（就是花托）
//
//  做法：让两条链轮流往上跳，每次跳两格（偶点 -> 匹配边 -> 非匹配边 -> 上一个偶点），
//        第一个被踩到两次的偶点就是花托。轮流走是为了照顾两条链深度不同的情况。
// -----------------------------------------------------------------------------
int lca(int x, int y) {
    ++timer;
    x = findBlossom(x);
    y = findBlossom(y);
    while (true) {
        if (x) {                                  // x == 0 说明这条链已越过根，先换另一条
            if (seenAt[x] == timer) return x;     // 第二次踩到 -> 分叉点
            seenAt[x] = timer;
            // 偶点 x -> 匹配边 -> matchTo[x]（奇点）-> 非匹配边 -> parent[...]（偶点）
            x = findBlossom(parent[matchTo[x]]);
        }
        swap(x, y);
    }
}

// -----------------------------------------------------------------------------
//  contract：把 x 到花托 base 的这一段缩到 base 上
//
//  缩花带来两个必然的变化（这也是很多人看不懂的地方）：
//    1. 环上的偶点 x 缩点后仍是偶点（color 不变），但父亲要改指向 y（朝花托方向），
//       这样整朵花内部就形成一条通往花托的链；以后再缩花、或回溯增广路时才走得通；
//    2. 环上的奇点 matchTo[x] 缩点后能"绕到"了，升级为偶点，入队继续扩展。
//  最后用并查集把这两个点都挂到花托 base 上，整朵花对外就等于一个点。
// -----------------------------------------------------------------------------
void contract(int x, int y, int base) {
    while (findBlossom(x) != base) {              // 一直缩到花托为止
        parent[x] = y;                            // 1. 父亲改指向 y（朝花托方向）
        if (color[matchTo[x]] == 1) {             // 2. 奇点变偶点，入队
            color[matchTo[x]] = 0;
            que[qTail++] = matchTo[x];
        }
        // 3. 并查集合并：只在"它是自己所在花的代表元"时才直接连到花托，
        //    否则说明它已经在别的花里，不能破坏那朵花的结构。
        if (blossom[x] == x) blossom[x] = base;
        if (blossom[matchTo[x]] == matchTo[x]) blossom[matchTo[x]] = base;
        // 4. 沿"匹配边 -> 非匹配边"往上跳两格，处理下一对
        y = matchTo[x];
        x = parent[y];
    }
}

// -----------------------------------------------------------------------------
//  augment：从 root 出发找一条增广路，找到就翻转，返回 true
//
//  root 必须是一个"未匹配点"。返回 true 表示匹配数成功 +1。
// -----------------------------------------------------------------------------
bool augment(int root) {
    // 每一轮 BFS 都是独立的：重建并查集、重置染色
    for (int i = 1; i <= n; ++i) blossom[i] = i;
    for (int i = 1; i <= n; ++i) color[i] = -1;

    qHead = qTail = 0;
    que[qTail++] = root;      // 根是未匹配点，标成偶点入队
    color[root] = 0;

    while (qHead < qTail) {
        int u = que[qHead++];                 // 取出一个偶点

        for (int e = head[u]; e; e = nxtEdge[e]) {
            int v = to[e];

            if (color[v] == -1) {
                // 情况 1：v 没访问过 -> 用非匹配边 (u,v) 把 v 挂到树上，v 是奇点
                parent[v] = u;
                color[v] = 1;

                if (matchTo[v] == 0) {
                    // v 还没匹配 -> 找到增广路（两端 root 和 v 都未匹配）
                    // 沿 parent 回溯，把整条路"翻转"：非匹配边变匹配边，匹配边解除
                    //   a 是奇点（本轮要新配上的点），b 是它的偶点父亲
                    for (int a = v, b = u, tmp; b; a = tmp, b = parent[a]) {
                        tmp = matchTo[b];     // b 原来的匹配点，下一轮要接着处理
                        matchTo[b] = a;
                        matchTo[a] = b;
                    }
                    return true;
                }

                // v 已匹配 -> 沿匹配边走到 matchTo[v]，它是偶点，入队继续扩展
                color[matchTo[v]] = 0;
                que[qTail++] = matchTo[v];
            } else if (color[v] == 0 && findBlossom(v) != findBlossom(u)) {
                // 情况 2：v 也是偶点 -> 两个偶点撞在一起，出现奇环（花）！
                //   findBlossom(v) != findBlossom(u) 是为了防止同一朵花里重复开花
                int base = lca(v, u);
                contract(v, u, base);   // 缩 u 这一侧
                contract(u, v, base);   // 缩 v 那一侧（花有两条"腿"）
            }
            // 情况 3：color[v] == 1（v 是奇点），走了也没用，直接跳过
        }
    }

    return false;   // 队列空了还没找到增广路 -> root 出发无法增广
}

// -----------------------------------------------------------------------------
//  主程序
// -----------------------------------------------------------------------------
int main() {
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        addEdge(x, y);
        addEdge(y, x);
    }

    int answer = 0;
    // 对每个未匹配点尝试增广一次。顺序不影响答案，这里从大到小（与原版一致）。
    // 已经匹配的点跳过；一旦某点增广失败，以后也不会成功（见题解里的证明）。
    for (int i = n; i >= 1; --i)
        if (matchTo[i] == 0 && augment(i)) ++answer;

    printf("%d\n", answer);
    for (int i = 1; i <= n; ++i) printf("%d ", matchTo[i]);
    printf("\n");
    return 0;
}
