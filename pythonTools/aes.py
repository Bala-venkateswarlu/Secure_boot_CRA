# from Crypto.Cipher import AES
# import os

# KEY = bytes([
# 0x60,0x3D,0xEB,0x10,
# 0x15,0xCA,0x71,0xBE,
# 0x2B,0x73,0xAE,0xF0,
# 0x85,0x7D,0x77,0x81,
# 0x1F,0x35,0x2C,0x07,
# 0x3B,0x61,0x08,0xD7,
# 0x2D,0x98,0x10,0xA3,
# 0x09,0x14,0xDF,0xF4
# ])

# IV = bytes([
# 0x00,0x01,0x02,0x03,
# 0x04,0x05,0x06,0x07,
# 0x08,0x09,0x0A,0x0B,
# 0x0C,0x0D,0x0E,0x0F
# ])

# cipher = AES.new(KEY, AES.MODE_CTR,
#                  nonce=b'',
#                  initial_value=IV)

# with open(r"C:\Bootloader\App1\Debug\App1.bin","rb") as f:
#     data = f.read()

# enc = cipher.encrypt(data)

# with open(r"C:\STM32_prog\Secure_APP\pythonTools/bin/aec_app.bin","wb") as f:
#     f.write(enc)


# print("Firmware Size :", len(data), "Bytes")
# print("IV :", IV.hex())
# print("Encrypted firmware written to", OUTPUT)







"""
aes.py

Encrypts App1.bin with AES-256-CTR.

Generates a FRESH random IV every run and saves it to iv.bin so
metadata.py can embed the same IV into the firmware metadata trailer.
Reusing a fixed IV across builds (the old behavior) breaks CTR mode's
security guarantee: same key + same IV/counter on two different
firmware images leaks the XOR of the two plaintexts.
"""

import os
from Crypto.Cipher import AES

KEY = bytes([
0x60,0x3D,0xEB,0x10,
0x15,0xCA,0x71,0xBE,
0x2B,0x73,0xAE,0xF0,
0x85,0x7D,0x77,0x81,
0x1F,0x35,0x2C,0x07,
0x3B,0x61,0x08,0xD7,
0x2D,0x98,0x10,0xA3,
0x09,0x14,0xDF,0xF4
])

# APP = r"C:\Bootloader\App1\Debug\App1.bin"
APP = r"C:\Bootloader\App2\Debug\App2.bin"
OUTPUT = r"C:\STM32_prog\Secure_APP\pythonTools\bin\aec_app.bin"
IV_FILE = r"C:\STM32_prog\Secure_APP\pythonTools\iv.bin"

# Fresh random IV/initial counter value for THIS build only.
IV = os.urandom(16)

with open(IV_FILE, "wb") as f:
    f.write(IV)

cipher = AES.new(KEY, AES.MODE_CTR,
                 nonce=b'',
                 initial_value=IV)

with open(APP, "rb") as f:
    data = f.read()

enc = cipher.encrypt(data)

with open(OUTPUT, "wb") as f:
    f.write(enc)

print("Firmware Size :", len(data), "Bytes")
print("IV :", IV.hex())
print("Encrypted firmware written to", OUTPUT)