"""
verify.py

Verifies firmware signature
"""

from cryptography.hazmat.primitives.asymmetric import ec
from cryptography.hazmat.primitives.asymmetric.utils import encode_dss_signature
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives import serialization

APP_BIN = r"C:\Bootloader\App1\Debug\App1.bin"

PUBLIC_KEY = r"C:\STM32_prog\Secure_APP\pythonTools\public.pem"

SIG_FILE = r"C:\STM32_prog\Secure_APP\pythonTools/firmware.sig"

# Read firmware
with open(APP_BIN, "rb") as f:
    firmware = f.read()

# Read public key
with open(PUBLIC_KEY, "rb") as f:
    public_key = serialization.load_pem_public_key(f.read())

# Read raw signature
with open(SIG_FILE, "rb") as f:
    raw_sig = f.read()

if len(raw_sig) != 64:
    raise ValueError("Invalid raw signature length")

r = int.from_bytes(raw_sig[:32], "big")
s = int.from_bytes(raw_sig[32:], "big")

# Convert raw signature back to DER
der_sig = encode_dss_signature(r, s)

try:
    public_key.verify(
        der_sig,
        firmware,
        ec.ECDSA(hashes.SHA256())
    )

    print("\nSignature Verification : PASS")

except Exception as e:

    print("\nSignature Verification : FAIL")
    print(e)