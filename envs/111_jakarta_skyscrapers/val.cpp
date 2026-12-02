// UOJ #111 — 【APIO2015】Jakarta Skyscrapers — Emulated UOJ testlib validator
#include "testlib.h"

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 30000, "N");
    inf.readSpace();
    int m = inf.readInt(2, 30000, "M");
    inf.readEoln();

    for (int i = 0; i < m; i++) {
        inf.readInt(0, n - 1, "B_i");
        inf.readSpace();
        inf.readInt(1, 30000, "P_i");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
