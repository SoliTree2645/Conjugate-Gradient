# Conjugate Gradient

A from scratch implementation of the Conjugate Gradient method for solving symmetric positive-definite linear systems.

# How to run
In Linux, run the following commands. 
```bash
mkdir build
cd build
```

If debug, run
```bash
cmake -DCMAKE_BUILD_TYPE=Debug ..
```

If benchmark, run
```bash
cmake -DCMAKE_BUILD_TYPE=Release ..
```
Then:
```bash
cmake --build .
./cg
```
