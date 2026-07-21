from cryptography.hazmat.primitives import serialization

with open(r"C:\STM32_prog\Secure_APP\pythonTools\public.pem", "rb") as f:
    pub = serialization.load_pem_public_key(f.read())

numbers = pub.public_numbers()

x = numbers.x.to_bytes(32, "big")
y = numbers.y.to_bytes(32, "big")

print("Public Key X:")
print(x.hex())

print("Public Key Y:")
print(y.hex())