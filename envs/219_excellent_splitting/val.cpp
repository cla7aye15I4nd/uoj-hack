// UOJ #219 — 【NOI2016】优秀的拆分 — Emulated UOJ testlib validator
#include "testlib.h"
#include <string>

int main(int argc, char **argv) {
    registerValidation(argc, argv);

    int T = inf.readInt(1, 10, "T");
    inf.readEoln();

    for (int tc = 1; tc <= T; ++tc) {
        std::string s = inf.readToken();
        ensuref(s.size() >= 1 && s.size() <= 30000,
                "Testcase %d: string length %zu out of range [1, 30000]", tc, s.size());
        for (size_t i = 0; i < s.size(); ++i) {
            ensuref(s[i] >= 'a' && s[i] <= 'z',
                    "Testcase %d: invalid character at pos %zu", tc, i + 1);
        }
        inf.readEoln();
    }

    inf.readEof();
    return 0;
}
