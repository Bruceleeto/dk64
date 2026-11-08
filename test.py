with open("/home/tballaam/Documents/ROMs/dk64_us.bin", "rb") as fh:
    fh.seek(0x75EB80)
    for x in range(113):
        print(
            "{ " +
            hex(int.from_bytes(fh.read(2), "big")) + ", " + # 00
            hex(int.from_bytes(fh.read(2), "big")) + ", " + # 02
            hex(int.from_bytes(fh.read(2), "big")) + ", " + # 04
            hex(int.from_bytes(fh.read(2), "big")) + ", " + # 06
            hex(int.from_bytes(fh.read(4), "big")) + ", " + # 08
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 0C
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 0D
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 0E
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 0F
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 10
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 11
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 12
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 13
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 14
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 15
            hex(int.from_bytes(fh.read(1), "big")) + ", " + # 16
            hex(int.from_bytes(fh.read(1), "big")) + # 17
            " },"
        )