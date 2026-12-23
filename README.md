# tiny-llm.cpp

Transformer in c++

## Development

Build and test with CMake:

```powershell
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

-- [] Current feature: dot product