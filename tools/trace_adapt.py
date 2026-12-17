import sys

trace = [l.split() for l in open(sys.argv[1]) if l.strip()]
eas = [l.split()[0] for l in open(sys.argv[2]) if l.strip()]
if len(trace) != len(eas):
    sys.exit("length mismatch: %d trace lines, %d address lines" % (len(trace), len(eas)))

out = []
for i in range(len(trace)):
    pc = int(trace[i][0], 16)
    ins = int(trace[i][1], 16)
    op = ins & 0x7F
    if i + 1 < len(trace):
        nxt = int(trace[i + 1][0], 16)
    else:
        nxt = (pc + 4) & 0xFFFFFFFF
    kind = "A"
    taken = 0
    target = 0
    addr = 0
    if op == 0x63:
        kind = "B"
        if nxt != (pc + 4) & 0xFFFFFFFF:
            taken = 1
            target = nxt
    elif op == 0x6F or op == 0x67:
        kind = "J"
        taken = 1
        target = nxt
    elif op == 0x03:
        kind = "L"
        addr = int(eas[i], 16)
    elif op == 0x23:
        kind = "S"
        addr = int(eas[i], 16)
    out.append("%08x,%08x,%s,%d,%08x,%08x" % (pc, ins, kind, taken, target, addr))

open(sys.argv[3], "w").write("\n".join(out) + "\n")
print("wrote %d records to %s" % (len(out), sys.argv[3]))
