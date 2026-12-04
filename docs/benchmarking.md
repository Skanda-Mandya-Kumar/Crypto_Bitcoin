# Benchmarking
Use difficulty 256 and equal candidate counts to avoid early termination bias. Repeat runs after warm-up and report median MH/s, GPU model, driver, CUDA version and clocks. Current timing includes synchronization and launch overhead but excludes initial allocation. For energy efficiency divide hashes per second by measured average watts. No hardware results are claimed.
