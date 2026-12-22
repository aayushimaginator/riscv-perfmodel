#!/bin/sh
R=${1:?usage: tools/make_traces.sh riscv_repo_dir}
CROSS=${CROSS:-riscv64-unknown-elf-}
d=build/rand
mkdir -p $d
rm -f $d/all.csv
seed=1
while [ $seed -le 20 ]; do
  python3 $R/tools/gen_random_prog.py $seed > $d/p.S || exit 1
  ${CROSS}gcc -march=rv32i -mabi=ilp32 -nostdlib -nostartfiles -T $R/firmware/link.ld $d/p.S -o $d/p.elf || exit 1
  ${CROSS}objcopy -O binary $d/p.elf $d/p.bin || exit 1
  python3 $R/firmware/makehex.py $d/p.bin $d/p.hex || exit 1
  python3 $R/tools/rv32i_iss.py $d/p.hex $d/iss.dump 2000000 $d/iss.trace $d/iss.addr > $d/iss.log || exit 1
  python3 tools/trace_adapt.py $d/iss.trace $d/iss.addr $d/seed$seed.csv > /dev/null || exit 1
  cat $d/seed$seed.csv >> $d/all.csv
  seed=$((seed + 1))
done
./perfmodel $d/all.csv
