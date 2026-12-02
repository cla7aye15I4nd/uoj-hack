// UOJ #127 — 【NOI2015】程序自动分析 — Emulated UOJ testlib validator
#include "testlib.h"

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int t = inf.readInt(1, 10, "t");
    inf.readEoln();

    for (int tc = 0; tc < t; tc++) {
        int n = inf.readInt(1, 100000, "n");
        inf.readEoln();
        for (int k = 0; k < n; k++) {
            inf.readInt(1, 1000000000, "i");
            inf.readSpace();
            inf.readInt(1, 1000000000, "j");
            inf.readSpace();
            inf.readInt(0, 1, "e");
            inf.readEoln();
        }
    }
    inf.readEof();
    return 0;
}
