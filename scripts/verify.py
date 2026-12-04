import hashlib, sys
header = bytearray.fromhex(sys.argv[1]) if len(sys.argv)>1 else bytearray(80)
assert len(header)==80
nonce=int(sys.argv[2]) if len(sys.argv)>2 else 0
header[76:80]=nonce.to_bytes(4,'little')
print(hashlib.sha256(hashlib.sha256(header).digest()).digest()[::-1].hex())
