#include "trace.h"
int main(int argc, char **argv) {
    if (argc < 2) { printf("usage: perfmodel trace.csv\n"); return 1; }
    std::vector<Rec> t;
    if (!load_trace(argv[1], t)) { printf("cannot open %s\n", argv[1]); return 1; }
    long n = t.size(), a = 0, b = 0, j = 0, l = 0, s = 0, bt = 0;
    long mnt = 0, mt = 0, mb = 0;
    for (size_t i = 0; i < t.size(); i++) {
        char k = t[i].kind;
        if (k == 'A') a++;
        else if (k == 'B') {
            b++;
            int taken = t[i].taken;
            int back = (t[i].insn >> 31) & 1;
            if (taken) { bt++; mnt++; }
            else mt++;
            if (back != taken) mb++;
        }
        else if (k == 'J') j++;
        else if (k == 'L') l++;
        else if (k == 'S') s++;
    }
    printf("insns=%ld alu=%ld branches=%ld taken=%ld jumps=%ld loads=%ld stores=%ld\n", n, a, b, bt, j, l, s);
    printf("mispredicts: nt=%ld t=%ld btfn=%ld\n", mnt, mt, mb);
    for (int size = 16; size <= 1024; size *= 4) {
        std::vector<int> table(size, 0);
        long miss = 0;
        for (size_t i = 0; i < t.size(); i++) {
            if (t[i].kind != 'B') continue;
            int idx = (t[i].pc >> 2) % size;
            if (table[idx] != t[i].taken) miss++;
            table[idx] = t[i].taken;
        }
        printf("1bit: entries=%d miss=%ld\n", size, miss);
    }
    for (int size = 16; size <= 1024; size *= 4) {
        std::vector<int> two(size, 1), gsh(size, 1);
        long miss2 = 0, missg = 0;
        int hist = 0;
        for (size_t i = 0; i < t.size(); i++) {
            if (t[i].kind != 'B') continue;
            int taken = t[i].taken;
            int idx = (t[i].pc >> 2) % size;
            int g = ((t[i].pc >> 2) ^ hist) % size;
            if ((two[idx] >= 2) != taken) miss2++;
            if ((gsh[g] >= 2) != taken) missg++;
            if (taken && two[idx] < 3) two[idx]++;
            if (!taken && two[idx] > 0) two[idx]--;
            if (taken && gsh[g] < 3) gsh[g]++;
            if (!taken && gsh[g] > 0) gsh[g]--;
            hist = (hist * 2 + taken) % size;
        }
        printf("2bit: entries=%d miss=%ld\n", size, miss2);
        printf("gshare: entries=%d miss=%ld\n", size, missg);
    }
    for (int size = 256; size <= 4096; size *= 4) {
        for (int ways = 1; ways <= 4; ways *= 2) {
            int sets = size / (16 * ways);
            std::vector<long> tag(sets * ways, -1), used(sets * ways, 0);
            long acc = 0, miss = 0;
            for (size_t i = 0; i < t.size(); i++) {
                if (t[i].kind != 'L' && t[i].kind != 'S') continue;
                if (t[i].addr >= 0x10000000) continue;
                long line = t[i].addr / 16;
                int base = (line % sets) * ways;
                int hit = -1, old = base;
                for (int w = base; w < base + ways; w++) {
                    if (tag[w] == line) hit = w;
                    if (used[w] < used[old]) old = w;
                }
                acc++;
                if (hit < 0) { miss++; hit = old; tag[hit] = line; }
                used[hit] = acc;
            }
            printf("cache: size=%d ways=%d accesses=%ld miss=%ld\n", size, ways, acc, miss);
        }
    }
    long redirects = 0, stalls = 0;
    for (size_t i = 0; i < t.size(); i++) {
        if (t[i].taken || (t[i].insn & 0x707f) == 0x100f) redirects++;
        if (i == 0 || t[i - 1].kind != 'L') continue;
        int rd = (t[i - 1].insn >> 7) & 31;
        int op = t[i].insn & 127;
        int rs1 = (t[i].insn >> 15) & 31;
        int rs2 = (t[i].insn >> 20) & 31;
        int uses1 = op != 0x37 && op != 0x17 && op != 0x6f;
        int uses2 = op == 0x33 || op == 0x23 || op == 0x63;
        if (rd != 0 && ((uses1 && rs1 == rd) || (uses2 && rs2 == rd))) stalls++;
    }
    printf("model: insns=%ld redirects=%ld stalls=%ld cycles=%ld\n", n, redirects, stalls, n + redirects + stalls);
    return 0;
}
