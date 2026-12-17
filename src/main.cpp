#include "trace.h"
int main(int argc, char **argv) {
    if (argc < 2) { printf("usage: perfmodel trace.csv\n"); return 1; }
    std::vector<Rec> t;
    if (!load_trace(argv[1], t)) { printf("cannot open %s\n", argv[1]); return 1; }
    long n = t.size(), a = 0, b = 0, j = 0, l = 0, s = 0, bt = 0;
    for (size_t i = 0; i < t.size(); i++) {
        char k = t[i].kind;
        if (k == 'A') a++;
        else if (k == 'B') { b++; if (t[i].taken) bt++; }
        else if (k == 'J') j++;
        else if (k == 'L') l++;
        else if (k == 'S') s++;
    }
    printf("insns=%ld alu=%ld branches=%ld taken=%ld jumps=%ld loads=%ld stores=%ld\n", n, a, b, bt, j, l, s);
    return 0;
}
