# Bitcoin header
The serialized header is 80 bytes: version (4), previous block hash (32), Merkle root (32), timestamp (4), nBits (4), nonce (4). Nonce is little-endian. The displayed hash reverses the raw SHA-256d digest. This demo checks leading zero bits rather than decoding nBits into a full target. No transactions, pool protocol or rewards are implemented.
