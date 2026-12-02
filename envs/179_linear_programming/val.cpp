// UOJ #179 — 线性规划 — Emulated UOJ testlib validator
#include "testlib.h"

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int n = inf.readInt(1, 20, "n");
    inf.readSpace();
    int m = inf.readInt(1, 20, "m");
    inf.readSpace();
    inf.readInt(0, 1, "t");
    inf.readEoln();

    for (int j = 0; j < n; j++) {
        if (j > 0) inf.readSpace();
        inf.readInt(-100, 100, "c_j");
    }
    inf.readEoln();

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (j > 0) inf.readSpace();
            inf.readInt(-100, 100, "a_ij");
        }
        inf.readSpace();
        inf.readInt(-100, 100, "b_i");
        inf.readEoln();
    }
    inf.readEof();
    return 0;
}
