// UOJ #151 — 【NOIP2015】斗地主“加强”版 — Emulated UOJ testlib validator
#include "testlib.h"
#include <cstring>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int T = inf.readInt(1, 100, "T");
    inf.readSpace();
    int n = inf.readInt(2, 23, "n");
    inf.readEoln();

    // Per subtask table: testcases 13..20 (n in 16..23) have T <= 10
    if (n > 15) {
        ensuref(T <= 10, "When n > 15 (got n=%d), T must be <= 10 (got T=%d)", n, T);
    }

    bool used[14][5];
    for (int tc = 0; tc < T; tc++) {
        std::memset(used, 0, sizeof(used));
        for (int i = 0; i < n; i++) {
            int a = inf.readInt(0, 13, "a_i");
            inf.readSpace();
            int b;
            if (a == 0) {
                b = inf.readInt(1, 2, "joker_suit");
            } else {
                b = inf.readInt(1, 4, "card_suit");
            }
            inf.readEoln();
            ensuref(!used[a][b], "Duplicate card (%d, %d) in test case %d", a, b, tc + 1);
            used[a][b] = true;
        }
    }
    inf.readEof();
    return 0;
}
