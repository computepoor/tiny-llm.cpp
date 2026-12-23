# Matrix multiplication benchmarks

## Experiment 01 - Reference matmul

The baseline uses the three-loop matrix multiplication implementation with nested vectors and accesses the columns of the right-hand matrix in the innermost loop.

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