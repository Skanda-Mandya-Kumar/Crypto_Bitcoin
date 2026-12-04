# Architecture
```mermaid
flowchart TD
 A[CPU: header and SHA-256 midstate] --> B[CUDA constant memory]
 B --> C[Grid of nonce candidates]
 C --> D[Two SHA-256 compression blocks per thread]
 D --> E[Leading-zero target check]
 E --> F[Atomic minimum valid nonce]
 F --> G[Host reference verification]
```
Each batch uses 256 threads per block. A 32-thread warp executes independent candidates; SM scheduling and register pressure determine achieved occupancy. The CPU computes the invariant first compression block once.
