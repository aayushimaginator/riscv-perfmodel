# perfmodel

Trace-driven branch predictor, data cache and cycle model in C++ for an RV32I 4-stage core (github.com/aayushimaginator/RISCV). Simulation only.

## Cycle model

cycles = instructions + taken branches and jumps + load-use stalls

| Workload | RTL cycles | Model cycles |
|---|---|---|
| CoreMark timed section (747072 instructions, CPI 1.2295) | 918529 | 918529 |

On 20 random programs, RTL minus model is 6 cycles (pipeline fill and drain), or 5 when the program ends in a jump.

## Branch predictors

CoreMark, whole program, 209277 branches. These predictors are modelled only and are not in the RTL.

| Predictor | Mispredict rate |
|---|---|
| Always not taken | 61.96% |
| Always taken | 38.04% |
| Backward taken, forward not taken | 24.82% |
| 1-bit, 1024 entries | 28.24% |
| 2-bit, 1024 entries | 22.49% |
| gshare, 1024 entries | 22.49% |

![Predictors](results/predictors.png)

## Data cache

CoreMark, 73881 accesses, LRU, 16-byte lines. The RTL has no cache, so these results are not validated against hardware.

![Cache](results/cache.png)

## Limits

- Single-issue in-order core with single-cycle memory.
- Traces come from an instruction set simulator.
- CoreMark is run for 1 iteration, so it is not a CoreMark score.

## Run

Needs g++, Python 3, matplotlib, Icarus Verilog and riscv64-unknown-elf-gcc.

    make test
    tools/validate.sh <path to RISCV repo>
    python3 tools/plot.py

The CoreMark steps also need the CoreMark trace built in the RISCV repo.

## AI assistance

Code, scripts and debugging in this repo were done with help from Claude.
