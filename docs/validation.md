# Validation
Run CTest for the Bitcoin genesis block known-answer vector and target boundaries. Compare returned nonces against scripts/verify.py using the same header. Compare CPU and GPU results with identical candidate counts and difficulty; both choose the smallest successful nonce. CUDA execution requires a compatible GPU.
