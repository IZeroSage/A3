# A3. HyperMegaLogLogLog Pro Max++

## Build (CMake)
```bash
mkdir -p build
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Run experiments
```bash
./build/a3_hll --streams 30 --n 200000 --step 0.05 --b 12 --pnew 0.55 --seed 42 --out results.csv
```

## Plot graphs
```bash
python3 scripts/plot_results.py results.csv --outdir plots
```

Results:
- `plots/graph1_stream0.png`
- `plots/graph2_mean_std.png`
