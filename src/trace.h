#pragma once
#include <cstdio>
#include <cstdint>
#include <string>
#include <vector>
struct Rec {
    uint32_t pc;
    uint32_t insn;
    char kind;
    int taken;
    uint32_t target;
    uint32_t addr;
};
inline bool load_trace(const std::string &path, std::vector<Rec> &out) {
    FILE *f = fopen(path.c_str(), "r");
    if (!f) return false;
    char line[256];
    while (fgets(line, sizeof line, f)) {
        Rec r;
        unsigned pc, insn, target, addr;
        char kind;
        int taken;
        if (sscanf(line, "%x,%x,%c,%d,%x,%x", &pc, &insn, &kind, &taken, &target, &addr) != 6) continue;
        r.pc = pc; r.insn = insn; r.kind = kind; r.taken = taken; r.target = target; r.addr = addr;
        out.push_back(r);
    }
    fclose(f);
    return true;
}
