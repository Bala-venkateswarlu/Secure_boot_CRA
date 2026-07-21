# POLY = 0x04C11DB7

# def stm32_crc(data):
#     crc = 0xFFFFFFFF

#     # pad to 32-bit words
#     while len(data) % 4:
#         data += b'\xFF'

#     for i in range(0, len(data), 4):
#         word = int.from_bytes(data[i:i+4], "little")
#         crc ^= word

#         for _ in range(32):
#             if crc & 0x80000000:
#                 crc = ((crc << 1) ^ POLY) & 0xFFFFFFFF
#             else:
#                 crc = (crc << 1) & 0xFFFFFFFF

#     return crc

# with open(r"C:\Bootloader\App1\Debug\App1.bin", "rb") as f:
#     data = f.read()

# crc = stm32_crc(data)

# print(f"CRC = 0x{crc:08X}")




# POLY = 0x04C11DB7

# def stm32_crc_words(words):
#     crc = 0xFFFFFFFF

#     for word in words:
#         crc ^= word

#         for _ in range(32):
#             if crc & 0x80000000:
#                 crc = ((crc << 1) ^ POLY) & 0xFFFFFFFF
#             else:
#                 crc = (crc << 1) & 0xFFFFFFFF

#     return crc

# # words = [
# #     0x12345678,
# #     0x9ABCDEF0
# # ]

# with open(r"C:\Bootloader\App1\Debug\App1.bin", "rb") as f:
#     data = f.read()
#     firmware_size = len(data)

# print(firmware_size)
# print("Size =", len(data))
# print("Words =", len(data)//4)
# # print(data.hex(" "))
# print(hex(stm32_crc_words(data)))







POLY = 0x04C11DB7

def stm32_crc(data):

    crc = 0xFFFFFFFF

    # Pad to 32-bit boundary
    while len(data) % 4:
        data += b'\xFF'

    for i in range(0, len(data), 4):

        word = int.from_bytes(data[i:i+4], "little")

        crc ^= word

        for _ in range(32):

            if crc & 0x80000000:
                crc = ((crc << 1) ^ POLY) & 0xFFFFFFFF
            else:
                crc = (crc << 1) & 0xFFFFFFFF

    return crc


with open(r"C:\Bootloader\App1\Debug\App1.bin", "rb") as f:
    data = f.read()
    firmware_size = len(data)
crc = stm32_crc(data)

print(hex(crc))