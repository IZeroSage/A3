import argparse
import csv
import os
from collections import defaultdict
import math

import matplotlib.pyplot as plt

def read_rows(path):
    rows = []
    with open(path, "r", newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append({
                "stream_id": int(r["stream_id"]),
                "t_frac": float(r["t_frac"]),
                "prefix_len": int(r["prefix_len"]),
                "true_f0": float(r["true_f0"]),
                "hll_est": float(r["hll_est"]),
                "hllpp_est": float(r["hllpp_est"]),
            })
    return rows

def mean(xs):
    return sum(xs)/len(xs) if xs else float("nan")

def std(xs):
    if len(xs) <= 1:
        return 0.0
    m = mean(xs)
    return math.sqrt(sum((x-m)*(x-m) for x in xs)/(len(xs)-1))

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("csv_path")
    ap.add_argument("--outdir", default="plots")
    ap.add_argument("--sample_stream", type=int, default=0)
    args = ap.parse_args()

    os.makedirs(args.outdir, exist_ok=True)
    rows = read_rows(args.csv_path)

    by_stream = defaultdict(list)
    by_t = defaultdict(list)

    for r in rows:
        by_stream[r["stream_id"]].append(r)
        by_t[r["t_frac"]].append(r)

    srows = sorted(by_stream[args.sample_stream], key=lambda x: x["t_frac"])
    x = [r["t_frac"] for r in srows]
    y_true = [r["true_f0"] for r in srows]
    y_est = [r["hll_est"] for r in srows]
    y_estpp = [r["hllpp_est"] for r in srows]

    plt.figure()
    plt.plot(x, y_true, label=r"True $F_0^t$")
    plt.plot(x, y_est, label=r"HLL $N_t$")
    plt.plot(x, y_estpp, label=r"HLL++-lite $N_t$")
    plt.xlabel("t (fraction of stream processed)")
    plt.ylabel("distinct count")
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(args.outdir, f"graph1_stream{args.sample_stream}.png"), dpi=160)
    plt.close()

    t_vals = sorted(by_t.keys())
    true_mean = []
    est_mean = []
    est_std = []

    for t in t_vals:
        rs = by_t[t]
        true_mean.append(mean([r["true_f0"] for r in rs]))
        est_mean.append(mean([r["hll_est"] for r in rs]))
        est_std.append(std([r["hll_est"] for r in rs]))

    plt.figure()
    plt.plot(t_vals, true_mean, label=r"Mean True $F_0^t$")
    plt.plot(t_vals, est_mean, label=r"$\mathbb{E}[N_t]$ (HLL)")
    upper = [m+s for m,s in zip(est_mean, est_std)]
    lower = [m-s for m,s in zip(est_mean, est_std)]
    plt.fill_between(t_vals, lower, upper, alpha=0.2, label=r"$\pm\sigma$")
    plt.xlabel("t (fraction of stream processed)")
    plt.ylabel("distinct count")
    plt.legend()
    plt.tight_layout()
    plt.savefig(os.path.join(args.outdir, "graph2_mean_std.png"), dpi=160)
    plt.close()

if __name__ == "__main__":
    main()
