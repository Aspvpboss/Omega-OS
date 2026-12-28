import struct, sys, os

# use case: python bin_file one.elf two.elf three.elf

BASE = 0x10020000
elves = sys.argv[2:]
header_size = 8 + len(elves) * 24  # magic + count + entries

offset = header_size
entries = b""
payload = b""

for path in elves:
    data = open(path, "rb").read()
    data += b"\x00" * (-len(data) % 4)  # 4-byte align
    name = os.path.splitext(os.path.basename(path))[0].encode()[:15]

    entries += struct.pack("<16sII", name, BASE + offset, len(data))
    payload += data
    offset += len(data)

header = struct.pack("<II", 0x47454D4F, len(elves))  # "OMEG", count
open(sys.argv[1], "wb").write(header + entries + payload)
