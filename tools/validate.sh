#!/bin/sh
R=${1:?usage: tools/validate.sh riscv_repo_dir}
d=build/rand
[ -f $d/seed20.csv ] || tools/make_traces.sh $R > /dev/null || exit 1
iverilog -g2001 -o $d/core.vvp $R/tb/rv32i_core_tb.v $R/rtl/rv32i_core.v $R/rtl/rv32i_decoder.v $R/rtl/rv32i_immgen.v $R/rtl/rv32i_regfile.v $R/rtl/rv32i_alu.v $R/rtl/rv32i_branch_cmp.v $R/rtl/rv32i_lsu.v || exit 1
CROSS=${CROSS:-riscv64-unknown-elf-}
echo "seed rtl model diff"
seed=1
while [ $seed -le 20 ]; do
  python3 $R/tools/gen_random_prog.py $seed > $d/p.S || exit 1
  ${CROSS}gcc -march=rv32i -mabi=ilp32 -nostdlib -nostartfiles -T $R/firmware/link.ld $d/p.S -o $d/p.elf || exit 1
  ${CROSS}objcopy -O binary $d/p.elf $d/p.bin || exit 1
  python3 $R/firmware/makehex.py $d/p.bin $d/p.hex || exit 1
  vvp $d/core.vvp +HEX=$d/p.hex +DUMP=$d/core.dump > $d/vvp.log 2>&1
  grep -q HALTED $d/vvp.log || exit 1
  rtl=$(awk '$1=="cycles"{print $2}' $d/core.dump)
  model=$(./perfmodel $d/seed$seed.csv | awk -F'cycles=' '/^model:/{print $2}')
  echo "$seed $rtl $model $((rtl - model))"
  seed=$((seed + 1))
done
cm=$R/build/coremark
if [ -f $cm/cm.csv ]; then
  awk -F, '$3=="L" && $6=="10000014"{k++; if (k==1) {on=1; next}} on{print} k==2{exit}' $cm/cm.csv > $d/timed.csv
  echo "coremark timed section: rtl $(awk '/^Total ticks/{print $NF}' $cm/sim.log)"
  ./perfmodel $d/timed.csv | grep ^model
fi
