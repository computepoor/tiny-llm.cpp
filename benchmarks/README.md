# Matrix multiplication benchmarks

## Experiment 01 - Reference matmul IKJ

### Environment and method

- CPU: AMD Ryzen 7 4800H
- Build: CMake Release, MSVC 19.29
- FP32 matrices generated from a fixed seed (42), values in [-1, 1]
- One warm-up and five timed repetitions per size; median elapsed time reported
- GFLOPS = 2N³ / (elapsed seconds × 10⁹) for square matrices

### Baseline results

| Matrix size | Median (ms) | GFLOPS |
| ---: | ---: | ---: |
| 64 | 0.215 | 2.434 |
| 128 | 1.552 | 2.702 |
| 256 | 12.482 | 2.688 |
| 512 | 99.511 | 2.698 |
| 1024 | 1177.303 | 1.824 |

The measured throughput stays close to 2.7 GFLOPS from size 128 through 512, then falls by about 32% at 1024. Subsequent experiments will compare alternative loop orders and memory layouts against this baseline.

### Reproduce

```powershell
cmake -S . -B build
cmake --build build --config Release --target benchmark_matmul
.\build\Release\benchmark_matmul.exe
```

```
I wonder if this is the best data access pattern ?
```

## Experiment 02 - Loop reordering (IKJ vs IJK)

The Input, Hardware, Release configuration, warm-up and five timed repetitions are the same as Experiment 01.

| Matrix size | IKJ median (ms) | IKJ GFLOPS | IJK median (ms) | IJK GFLOPS | Speedup (IKJ / IJK time) |
| ---: | ---: | ---: | ---: | ---: | ---: |
| 64 | 0.160 | 3.271 | 0.314 | 1.671 | 0.51x |
| 128 | 1.447 | 2.899 | 1.640 | 2.558 | 0.88x |
| 256 | 12.732 | 2.635 | 12.474 | 2.690 | 1.02x |
| 512 | 100.757 | 2.664 | 104.485 | 2.569 | 0.96x |
| 1024 | 1527.633 | 1.406 | 1008.360 | 2.130 | 1.51x |

The reordered implementation is approximately 1.51x faster at size 1024 & 0.5x slower at 64 

```
worth checking why 64 is slower & 1024 is faster for the 2 access patterns
```

## Experiment 03 - Cache hypothesis: matrix-size sweep

The Ryzen 7 4800H has 4 MiB of L2 cache and 8 MiB of L3 cache across the CPU package ([AMD specifications](https://www.amd.com/en/support/downloads/drivers.html/processors/ryzen/ryzen-4000-series/amd-ryzen-7-4800h.html)). The amount available to one thread depends on which core executes it and cache sharing.

| Size | B payload (MiB) | IKJ median (ms) | IJK median (ms) | IKJ GFLOPS | IJK GFLOPS | Speedup |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 64 | 0.016 | 0.145 | 0.193 | 3.613 | 2.717 | 0.75x |
| 128 | 0.063 | 1.417 | 1.654 | 2.959 | 2.536 | 0.86x |
| 256 | 0.250 | 11.911 | 13.250 | 2.817 | 2.532 | 0.90x |
| 512 | 1.000 | 106.790 | 103.998 | 2.514 | 2.581 | 1.03x |
| 640 | 1.563 | 218.474 | 211.938 | 2.400 | 2.474 | 1.03x |
| 768 | 2.250 | 522.182 | 364.610 | 1.735 | 2.485 | 1.43x |
| 896 | 3.063 | 1296.921 | 628.109 | 1.109 | 2.290 | 2.06x |
| 960 | 3.516 | 1974.557 | 837.254 | 0.896 | 2.113 | 2.36x |
| 1000 | 3.815 | 1822.996 | 924.895 | 1.097 | 2.162 | 1.97x |
| 1024 | 4.000 | 1599.569 | 1002.606 | 1.343 | 2.142 | 1.60x |
| 1056 | 4.254 | 1640.378 | 1166.075 | 1.436 | 2.020 | 1.41x |

```
The gap starts to open at 768 and peaks at 950 
```

### PMU stats

Lets check  `xperf -pmcsources` for `DcacheMisses`, `DcacheAccesses`, `TotalCycles`, & `InstructionRetired` 

```powershell
xperf -on proc_thread+loader+pmc_profile -pmcprofile DcacheMisses -f build/ikj-1024.etl
.\build\Release\benchmark_matmul.exe ikj 1024
xperf -stop
```

### Recorded PMU comparison at 1024

| Metric | IKJ | IJK |
| --- | ---: | ---: |
| Data-cache miss samples | 131,278 | 6,772 |
| Process lifetime (seconds) | 9.684 | 6.104 |
| Cache-miss sample reduction | baseline | 94.84% |

IJK generated ~20x lesser data-cache miss samples for the same workload. 

```
So loop reordering improves data-cache behavior at size 1024
```
```
But now i wonder why 64 was faster for ikj , even if data locality doesnt help , why is it hurting 64 ?
```
### Follow-up - Small matrices and instruction overhead

Run `benchmarks\profile_matmul.cmd` from an Administrator command prompt. It collects DcacheMisses, TotalCycles, and InstructionRetired for both implementations at sizes 64, 512, 768, and 1024

### Results - Cache misses, instructions, and cycles

| Size | iterations run | IKJ misses | IJK misses | IKJ instructions | IJK instructions | IKJ cycles | IJK cycles 
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 64 | 10001 | 3553 | 3347 | 321722 | 403198 | 126110 | 160038 |
| 512 | 16 | 47974 | 3283 | 260822 | 319441 | 145642 | 135635 |
| 768 | 11 | 113690 | 7777 | 612582 | 743917 | 504087 | 353730 |
| 1024 | 6 | 137506 | 10451 | 789850 | 963231 | 621879 | 468639 |



| Size | Cache misses (IJK / IKJ) | Instructions (IJK / IKJ) | Cycles (IJK / IKJ) | Profiled median time IKJ / IJK (ms) |
| ---: | ---: | ---: | ---: | ---: |
| 64 | 0.94x | 1.25x | 1.27x | 0.377 / 0.478 |
| 512 | 0.068x | 1.22x | 0.93x | 252.644 / 248.141 |
| 768 | 0.068x | 1.21x | 0.70x | 1212.679 / 926.776 |
| 1024 | 0.076x | 1.22x | 0.75x | 2688.471 / 2229.517 |

### At size 64 
* IJK retires approximately 25% more instruction samples
* while cache-miss reduction is by only 6%; 
* its cycle count increases by 27%

### At size 512
* IJK reduces cache-miss samples by 93% and begins to offset its instruction overhead. 

### At sizes 768 and 1024, 
* data cache miss starts favoring IJK: cycles fall by approximately 30% and 25%, respectively, despite the extra instructions. 

```
trade-off between instruction overhead and cache locality starts tilting at ~512 
```

