# tiny-llm.cpp

A transformer inference engine , exploring transformer internals, numerical operations, and inference optimization.

## Goal

Load pretrained Llama-compatible model weights and generate text on a CPU. 

This implementation focuses on the Llama 2 architecture.

## Development

Build and test using CMake:

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Progress

- [x] Dot product
- [x] Matrix-vector multiplication
- [x] Matrix-matrix multiplication
- [ ] Softmax
- [ ] RMSNorm
- [ ] SiLU
- [ ] Rotary positional embeddings (RoPE)
- [ ] Causal multi-head attention
- [ ] KV cache
- [ ] Tokenizer
- [ ] Model weight loader
- [ ] Transformer forward pass
- [ ] Token generation and sampling
- [ ] Multithreading and performance profiling
- [ ] Quantized inference

## Benchmarks

See the [matrix multiplication experiments](benchmarks/README.md) for baseline measurements and performance comparisons.

