"""
sign.py

Reads app.bin
Signs it using ECDSA P-256
Produces

1. firmware.sha256
2. firmware.sig (64-byte raw signature)

"""

import hashlib

from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives.asymmetric.utils import decode_dss_signature
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives import serialization

# -------------------------------------------------
# File names
# -------------------------------------------------

# APP_BIN = "C:\Bootloader\App1\Debug\App1.bin"
APP_BIN = "C:\Bootloader\App2\Debug\App2.bin"

PRIVATE_KEY = "C:\STM32_prog\Secure_APP\pythonTools\private.pem"

SHA_FILE = "C:\STM32_prog\Secure_APP\pythonTools/firmware.sha256"

SIG_FILE = "C:\STM32_prog\Secure_APP\pythonTools/firmware.sig"

# -------------------------------------------------
# Read firmware
# -------------------------------------------------

with open(APP_BIN, "rb") as f:
    firmware = f.read()

print("Firmware Size :", len(firmware), "Bytes")

# -------------------------------------------------
# Calculate SHA256
# -------------------------------------------------

sha = hashlib.sha256(firmware).digest()

print("SHA256 :")

print(sha.hex())

with open(SHA_FILE, "wb") as f:
    f.write(sha)

# -------------------------------------------------
# Load Private Key
# -------------------------------------------------

with open(PRIVATE_KEY, "rb") as f:

    private_key = serialization.load_pem_private_key(

        f.read(),

        password=None

    )

# -------------------------------------------------
# Sign
# -------------------------------------------------

signature_der = private_key.sign(

    firmware,

    ec.ECDSA(hashes.SHA256())

)

# -------------------------------------------------
# Convert DER -> r,s
# -------------------------------------------------

r, s = decode_dss_signature(signature_der)

r_bytes = r.to_bytes(32, "big")

s_bytes = s.to_bytes(32, "big")

signature_raw = r_bytes + s_bytes

print("Signature Length :", len(signature_raw))

with open(SIG_FILE, "wb") as f:

    f.write(signature_raw)

print(SIG_FILE)

print("Signature Saved")