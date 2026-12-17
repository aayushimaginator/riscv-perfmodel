# Project: C++ trace-driven branch predictor and cache model, validated against own RV32I core

## Goal
Read retired-instruction traces from the Python ISS of github.com/aayushimaginator/RISCV. Model branch predictors and caches in C++. Predict CPI of the 4-stage RTL core and compare with RTL simulation CPI on the same programs. Target use: AMD hardware internship, performance verification angle (interview first week of Jan 2027).

## Owner context
- Aayush Singh, NIT Goa, EEE 3rd year. Linux (Kubuntu), zsh, free and open-source tools only.
- Existing core: 4-stage IF|EX|MEM|WB RV32I, 75 MHz on Urbana (XC7S50), CPI about 1.08 on microbenchmarks, 200/200 random programs match the Python ISS, riscv-tests rv32ui 40/40 in simulation.
- Board is not available until the next semester starts. This project is simulation and trace only. No hardware claims.
- C++ skill level: beginner. C is coursework only. Keep C++ to the C-like subset plus std::vector, std::string, structs.

## Rules for any assistant working here
1. Honesty first. Never write a number into README or resume text that was not measured and committed under results/. If a result is missing, write TODO.
2. State AI assistance in the README, as in the RISCV repo.
3. Code style: compact, fundamentals only (variables, loops, if/else, structs, vectors), no inline comments, no templates, no classes beyond plain structs unless asked.
4. Shell commands: zsh-safe, no unmatched globs, no inline # comments. Filter long output with grep or tail.
5. One milestone at a time. Finish, run the test, show the output, stop and ask before the next.
6. Every model gets a unit test with a hand-computed expected value before it is used on real traces. Checkers need checking too.
7. Report limits: single-issue in-order core model, no OS, no speculation beyond the predictor, ISS traces have no timing.
8. Resume and docs: plain, facts only.

## Trace format (text, one line per retired instruction)
pc,insn,kind,taken,target,addr
- pc, insn, target, addr: lowercase hex, no 0x prefix, 8 digits
- kind: A alu, B cond branch, J jal or jalr, L load, S store
- taken: 1 or 0 for B, 1 for J, else 0
- target: next pc if taken, else 00000000
- addr: effective address for L and S, else 00000000
tools/trace_adapt.py converts the ISS output to this format. Writing it needs the ISS trace layout from the RISCV repo (open item).

## Model parameters (config file, fill from RTL, do not guess)
- branch resolve stage and mispredict penalty in cycles (read from RTL: flush depth in the EX stage)
- load-use stall cycles (RTL forwarding and stall logic)
- cache: size, ways, line bytes, miss penalty
- CPI = 1 + mispredict_penalty*mispredicts/insns + loaduse_stalls/insns + miss_penalty*misses/insns

## Milestones
M0 skeleton: build, read a trace, print counts per kind. Test on traces/sample.csv
M1 static predictors: always-not-taken, always-taken, BTFN (backward taken, forward not taken). Unit test
M2 dynamic predictors: 1-bit table, 2-bit counters table, gshare. Sweep table size
M3 cache: direct-mapped, then N-way LRU, loads and stores. Sweep size and ways
M4 CPI model with parameters read from RTL. Compare with RTL simulation CPI on 10+ programs. Report error per program
M5 plots (Python matplotlib) and README with measured numbers only
M6 optional: BTB, return stack, or a 2-level cache

## Definition of done
Predicted CPI vs RTL CPI table committed in results/, mean absolute error stated, limits listed, README states AI assistance.
