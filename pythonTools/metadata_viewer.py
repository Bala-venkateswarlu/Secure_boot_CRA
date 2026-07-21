import struct

with open("C:\STM32_prog\Secure_APP\pythonTools/bin/metadata.bin", "rb") as f:
    data = f.read()

magic, version, size, crc = struct.unpack("<IIII", data[:16])

sha = data[16:48]
signature = data[48:112]

print(f"Magic          : 0x{magic:08X}")
print(f"Version        : {version}")
print(f"Firmware Size  : {size}")
print(f"CRC32          : 0x{crc:08X}")
print(f"SHA256         : {sha.hex()}")
print(f"Signature Size : {len(signature)}")
print(f"Signature      : {signature.hex()}")