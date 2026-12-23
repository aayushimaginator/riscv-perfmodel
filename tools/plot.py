import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

sizes = [16, 64, 256, 1024]
lines = open("results/m2_dynamic.txt").read().split("cm.csv")[1].split("\n")
total = 0
for l in lines:
    if l.startswith("insns="):
        total = int(l.split("branches=")[1].split()[0])
for name in ["1bit", "2bit", "gshare"]:
    y = []
    for l in lines:
        if l.startswith(name + ":"):
            y.append(100 * int(l.split("miss=")[1]) / total)
    plt.plot(sizes, y, marker="o", label=name)
plt.xscale("log", base=2)
plt.xlabel("table entries")
plt.ylabel("mispredict rate (%)")
plt.title("CoreMark branch predictors")
plt.legend()
plt.savefig("results/predictors.png", dpi=150)
plt.close()

data = {}
for l in open("results/m3_cache.txt"):
    v = {}
    for part in l.split()[1:]:
        k, n = part.split("=")
        v[k] = int(n)
    if v["ways"] not in data:
        data[v["ways"]] = [[], []]
    data[v["ways"]][0].append(v["size"])
    data[v["ways"]][1].append(100 * v["miss"] / v["accesses"])
for ways in data:
    plt.plot(data[ways][0], data[ways][1], marker="o", label=str(ways) + "-way")
plt.xscale("log", base=2)
plt.xlabel("cache size (bytes)")
plt.ylabel("miss rate (%)")
plt.title("CoreMark data cache, 16-byte lines")
plt.legend()
plt.savefig("results/cache.png", dpi=150)
