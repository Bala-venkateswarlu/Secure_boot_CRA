    # # this script will give the metadata.bin

# """
# Create firmware metadata
# """



# # this script will give the metadata.bin

# """
# Create firmware metadata

# Layout must match Core/Inc/metadata.h FirmwareMetadata exactly:
#   magic(4) + version(4) + firmwareSize(4) + crc32(4)
#   + sha256(32) + signature(64) + aes_iv(16)   = 128 bytes total
# """

# import hashlib
# import struct
# import zlib

# FW_MAGIC = 0x5AA55AA5
# FW_VERSION = 1

# APP =  r"C:\Bootloader\App1\Debug\App1.bin"

# SHA = r"C:\STM32_prog\Secure_APP\pythonTools\firmware.sha256"

# SIG = r"C:\STM32_prog\Secure_APP\pythonTools\firmware.sig"

# IV_FILE = r"C:\STM32_prog\Secure_APP\pythonTools\iv.bin"

# OUTPUT = r"C:\STM32_prog\Secure_APP\pythonTools\bin\metadata.bin"

# # ---------------------------------------
# # Read firmware (plaintext - CRC/SHA/signature are computed over the
# # plaintext so the bootloader can verify AFTER decrypting)
# # ---------------------------------------

# with open(APP, "rb") as f:
#     firmware = f.read()

# firmware_size = len(firmware)

# # ---------------------------------------
# # CRC32
# # ---------------------------------------

# crc = zlib.crc32(firmware) & 0xFFFFFFFF

# # ---------------------------------------
# # SHA256
# # ---------------------------------------

# with open(SHA, "rb") as f:
#     sha = f.read()

# # ---------------------------------------
# # Signature
# # ---------------------------------------

# with open(SIG, "rb") as f:
#     signature = f.read()

# if len(signature) != 64:
#     raise Exception("Signature should be 64 bytes")

# # ---------------------------------------
# # AES IV (must be the SAME IV aes.py used to encrypt THIS build)
# # ---------------------------------------

# with open(IV_FILE, "rb") as f:
#     iv = f.read()

# if len(iv) != 16:
#     raise Exception("IV should be 16 bytes - re-run aes.py first")

# # ---------------------------------------
# # Pack metadata
# # ---------------------------------------

# metadata = struct.pack(
#     "<IIII",
#     FW_MAGIC,
#     FW_VERSION,
#     firmware_size,
#     crc
# )

# metadata += sha

# metadata += signature

# metadata += iv

# print("Metadata Size :", len(metadata))

# with open(OUTPUT, "wb") as f:
#     f.write(metadata)

# print("metadata.bin created")









# # this script will give the metadata.bin

# """
# Create firmware metadata
# """

# import hashlib
# import struct
# import zlib

# FW_MAGIC = 0x5AA55AA5
# FW_VERSION = 1

# APP =  r"C:\Bootloader\App1\Debug\App1.bin"

# SHA = "C:\STM32_prog\Secure_APP\pythonTools/firmware.sha256"

# SIG = "C:\STM32_prog\Secure_APP\pythonTools/firmware.sig"

# OUTPUT = "C:\STM32_prog\Secure_APP\pythonTools/bin/metadata.bin"

# # ---------------------------------------
# # Read firmware
# # ---------------------------------------

# with open(APP, "rb") as f:
#     firmware = f.read()

# firmware_size = len(firmware)

# # ---------------------------------------
# # CRC32
# # ---------------------------------------

# crc = zlib.crc32(firmware) & 0xFFFFFFFF

# # ---------------------------------------
# # SHA256
# # ---------------------------------------

# with open(SHA, "rb") as f:
#     sha = f.read()

# # ---------------------------------------
# # Signature
# # ---------------------------------------

# with open(SIG, "rb") as f:
#     signature = f.read()

# if len(signature) != 64:
#     raise Exception("Signature should be 64 bytes")

# # ---------------------------------------
# # Pack metadata
# # ---------------------------------------

# metadata = struct.pack(
#     "<IIII",
#     FW_MAGIC,
#     FW_VERSION,
#     firmware_size,
#     crc
# )

# metadata += sha

# metadata += signature

# print("Metadata Size :", len(metadata))

# with open(OUTPUT, "wb") as f:
#     f.write(metadata)

# print("metadata.bin created")




# this script will give the metadata.bin

"""
Create firmware metadata

Layout must match Core/Inc/metadata.h FirmwareMetadata exactly:
  magic(4) + version(4) + firmwareSize(4) + crc32(4)
  + sha256(32) + signature(64) + aes_iv(16)   = 128 bytes total
"""

import hashlib
import struct
import zlib

FW_MAGIC = 0x5AA55AA5

VERSION_FILE = r"C:\STM32_prog\Secure_APP\pythonTools\version.txt"

# ---------------------------------------
# Firmware version - MUST increase for anti-rollback to mean anything.
# Reads the last-used version from version.txt and increments it, so
# every build you package gets a strictly higher version than the one
# before it. Delete version.txt (or edit it) to deliberately set a
# starting point.
# ---------------------------------------

try:
    with open(VERSION_FILE, "r") as f:
        FW_VERSION = int(f.read().strip()) + 1
except (FileNotFoundError, ValueError):
    FW_VERSION = 1

with open(VERSION_FILE, "w") as f:
    f.write(str(FW_VERSION))

print("Firmware version :", FW_VERSION)

# APP =  r"C:\Bootloader\App1\Debug\App1.bin"
APP =  r"C:\Bootloader\App2\Debug\App2.bin"

SHA = r"C:\STM32_prog\Secure_APP\pythonTools\firmware.sha256"

SIG = r"C:\STM32_prog\Secure_APP\pythonTools\firmware.sig"

IV_FILE = r"C:\STM32_prog\Secure_APP\pythonTools\iv.bin"

OUTPUT = r"C:\STM32_prog\Secure_APP\pythonTools\bin\metadata.bin"

# ---------------------------------------
# Read firmware (plaintext - CRC/SHA/signature are computed over the
# plaintext so the bootloader can verify AFTER decrypting)
# ---------------------------------------

with open(APP, "rb") as f:
    firmware = f.read()

firmware_size = len(firmware)

# ---------------------------------------
# CRC32
# ---------------------------------------

crc = zlib.crc32(firmware) & 0xFFFFFFFF

# ---------------------------------------
# SHA256
# ---------------------------------------

with open(SHA, "rb") as f:
    sha = f.read()

# ---------------------------------------
# Signature
# ---------------------------------------

with open(SIG, "rb") as f:
    signature = f.read()

if len(signature) != 64:
    raise Exception("Signature should be 64 bytes")

# ---------------------------------------
# AES IV (must be the SAME IV aes.py used to encrypt THIS build)
# ---------------------------------------

with open(IV_FILE, "rb") as f:
    iv = f.read()

if len(iv) != 16:
    raise Exception("IV should be 16 bytes - re-run aes.py first")

# ---------------------------------------
# Pack metadata
# ---------------------------------------

metadata = struct.pack(
    "<IIII",
    FW_MAGIC,
    FW_VERSION,
    firmware_size,
    crc
)

metadata += sha

metadata += signature

metadata += iv

print("Metadata Size :", len(metadata))

with open(OUTPUT, "wb") as f:
    f.write(metadata)

print("metadata.bin created")


