# # it contaion bot metadata.bin and app.bin

# """
# Package firmware

# app.bin
# +
# metadata.bin

# ↓

# app_signed.bin
# """

# # APP = r"C:\Bootloader\App1\Debug\App1.bin"

# # META = "C:\STM32_prog\Secure_APP\pythonTools/bin/metadata.bin"

# # OUTPUT = "C:\STM32_prog\Secure_APP\pythonTools/bin/app_signed.bin"

# # with open(APP, "rb") as f:

# #     firmware = f.read()

# # with open(META, "rb") as f:

# #     metadata = f.read()

# # with open(OUTPUT, "wb") as f:

# #     f.write(firmware)

# #     f.write(metadata)

# # print("Firmware Size :", len(firmware))

# # print("Metadata Size :", len(metadata))

# # print("Total Image :", len(firmware)+len(metadata))




# import os

# APP = r"C:\Bootloader\App1\Debug\App1.bin"

# META = r"C:\STM32_prog\Secure_APP\pythonTools\bin\metadata.bin"

# OUTPUT = r"C:\STM32_prog\Secure_APP\pythonTools\bin\app_signed.bin"

# # --------------------------------------------

# APP_SLOT_SIZE = 384 * 1024          # 393216 Bytes

# TRAILER_SIZE = 512                  # Last 512 Bytes

# METADATA_SIZE = os.path.getsize(META)

# # --------------------------------------------

# with open(APP, "rb") as f:
#     firmware = f.read()

# with open(META, "rb") as f:
#     metadata = f.read()

# firmware_size = len(firmware)

# print("Firmware Size :", firmware_size)
# print("Metadata Size :", METADATA_SIZE)

# # --------------------------------------------
# # Check firmware fits in slot
# # --------------------------------------------

# usable_size = APP_SLOT_SIZE - TRAILER_SIZE

# if firmware_size > usable_size:
#     raise Exception("Firmware too large!")

# # --------------------------------------------
# # Build Application Slot
# # --------------------------------------------

# image = bytearray()

# # Firmware
# image.extend(firmware)

# # Fill remaining firmware area with 0xFF
# padding = usable_size - firmware_size

# image.extend(b'\xFF' * padding)

# # Metadata
# image.extend(metadata)

# # Fill remaining trailer with 0xFF
# remaining = TRAILER_SIZE - METADATA_SIZE

# image.extend(b'\xFF' * remaining)

# # --------------------------------------------

# with open(OUTPUT, "wb") as f:
#     f.write(image)

# print()

# print("Application Slot Size :", len(image))

# print("Metadata Offset :",
#       hex(usable_size))

# print("Done")











# it contaion bot metadata.bin and app.bin

"""
Package firmware

app.bin
+
metadata.bin

↓

app_signed.bin
"""

# APP = r"C:\Bootloader\App1\Debug\App1.bin"

# META = "C:\STM32_prog\Secure_APP\pythonTools/bin/metadata.bin"

# OUTPUT = "C:\STM32_prog\Secure_APP\pythonTools/bin/app_signed.bin"

# with open(APP, "rb") as f:

#     firmware = f.read()

# with open(META, "rb") as f:

#     metadata = f.read()

# with open(OUTPUT, "wb") as f:

#     f.write(firmware)

#     f.write(metadata)

# print("Firmware Size :", len(firmware))

# print("Metadata Size :", len(metadata))

# print("Total Image :", len(firmware)+len(metadata))




import os

# IMPORTANT: this must be the AES-ENCRYPTED output of aes.py (aec_app.bin),
# not the plaintext App1.bin. Flashing plaintext here defeats AES entirely -
# the bootloader would "decrypt" already-plaintext bytes into garbage.
APP = r"C:\STM32_prog\Secure_APP\pythonTools\bin\aec_app.bin"

META = r"C:\STM32_prog\Secure_APP\pythonTools\bin\metadata.bin"

OUTPUT = r"C:\STM32_prog\Secure_APP\pythonTools\bin\app_signed.bin"

# --------------------------------------------

APP_SLOT_SIZE = 384 * 1024          # 393216 Bytes

TRAILER_SIZE = 512                  # Last 512 Bytes

METADATA_SIZE = os.path.getsize(META)

# --------------------------------------------

with open(APP, "rb") as f:
    firmware = f.read()

with open(META, "rb") as f:
    metadata = f.read()

firmware_size = len(firmware)

print("Firmware Size :", firmware_size)
print("Metadata Size :", METADATA_SIZE)

# --------------------------------------------
# Check firmware fits in slot
# --------------------------------------------

usable_size = APP_SLOT_SIZE - TRAILER_SIZE

if firmware_size > usable_size:
    raise Exception("Firmware too large!")

# --------------------------------------------
# Build Application Slot
# --------------------------------------------

image = bytearray()

# Firmware
image.extend(firmware)

# Fill remaining firmware area with 0xFF
padding = usable_size - firmware_size

image.extend(b'\xFF' * padding)

# Metadata
image.extend(metadata)

# Fill remaining trailer with 0xFF
remaining = TRAILER_SIZE - METADATA_SIZE

image.extend(b'\xFF' * remaining)

# --------------------------------------------

with open(OUTPUT, "wb") as f:
    f.write(image)

print()

print("Application Slot Size :", len(image))

print("Metadata Offset :",
      hex(usable_size))

print("Done")