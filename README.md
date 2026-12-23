# tiny-llm.cpp

A CPU-first transformer inference engine built incrementally in C++17.

## Development

Build and test with CMake:

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

-- [] Current feature: dot product