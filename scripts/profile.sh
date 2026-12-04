#!/usr/bin/env bash
set -euo pipefail
ncu --set full "${1:-./build/cuda_miner}" 256 1048576
