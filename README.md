# mpmc-bounded-queue

Small educational C++ project implementing a bounded MPMC (multiple producers / multiple consumers) queue.

## Features
- Bounded queue with `mutex` + `condition_variable` (`not_empty` / `not_full`)
- `push` / `pull` support timeout (`wait_for`) and return `false` on timeout
- Unit tests (GoogleTest)

## Build & Run

### Configure / Build
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j
```

### Run demo
```bash
./build/pc_demo
```

### Run tests
```bash
ctest --test-dir build --output-on-failure
```
