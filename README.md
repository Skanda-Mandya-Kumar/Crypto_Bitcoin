# Crypto_Bitcoin
CUDA SHA-256d proof-of-work laboratory for GPU architecture and performance engineering.

## Motivation

I wanted to try a GPU workload very different from AI matrix multiplication: millions of independent integer-heavy computations.

## Problem Statement

SHA-256d has parallel nonce searches but sequential compression rounds within each hash.

## Project Objectives

Explore CUDA thread mapping, midstate reuse and CPU verification.

## Build
```sh
git clone https://github.com/Skanda-Mandya-Kumar/Crypto_Bitcoin.git
cd Crypto_Bitcoin
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/cuda_miner 20 16777216
./build/cpu_miner 20 16777216
```
For CPU-only builds add -DENABLE_CUDA=OFF. CUDA requires NVIDIA hardware and toolkit.

## Architecture
```mermaid
flowchart LR
 CPU[CPU midstate] --> GPU[CUDA grid]
 GPU --> SHA[SHA-256d per nonce]
 SHA --> T[Target check]
 T --> R[Atomic result and CPU verification]
```
The optional third argument is an 80-byte header encoded as 160 hex characters. Default header is synthetic. The first argument is leading-zero difficulty; the second bounds the search from nonce zero. Midstate reuse reduces compression rounds from 192 to 128 per nonce.

## Benchmark
```sh
python3 scripts/benchmark.py ./build/cpu_miner ./build/cuda_miner
bash scripts/profile.sh
```
See [architecture](docs/architecture.md), [Bitcoin](docs/bitcoin.md), [SHA-256](docs/sha256.md), [optimization](docs/optimization.md), [validation](docs/validation.md), [benchmarking](docs/benchmarking.md), and [limitations](docs/limitations.md).

This educational miner does not connect to the Bitcoin network or earn Bitcoin. Hardware performance is not yet measured.
