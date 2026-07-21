import hashlib

# with open(r"C:\Bootloader\App1\Debug\App1.bin", "rb") as f:
with open(r"C:\Bootloader\App2\Debug\App2.bin", "rb") as f:
    data=f.read()

sha=hashlib.sha256(data).digest()

print(sha.hex())