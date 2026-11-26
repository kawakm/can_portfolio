from pathlib import Path
import subprocess

EXE_PATH = Path("./cpp/can_codec.exe")

def pack_signal(start_bit: int, length: int, raw_value: int) -> str:
    result = subprocess.run([str(EXE_PATH), "pack", str(start_bit), str(length), str(raw_value)],
        capture_output=True,
        text=True,
        check=True)
    return result.stdout.strip()

def unpack_signal(start_bit: int, length: int, hex_payload: str) -> int:
    result = subprocess.run([str(EXE_PATH), "unpack", str(start_bit), str(length), hex_payload],
        capture_output=True,
        text=True,
        check=True)
    return int(result.stdout.strip())

# check packing and unpacking of data (start_bit=12, length=10, raw=750)
packed_hex = pack_signal(start_bit=12, length=10, raw_value=750)
print(packed_hex)
#exit()
unpacked_val = unpack_signal(start_bit=12, length=10, hex_payload=packed_hex)
print(unpacked_val)

print("Packed HEX:", packed_hex)
print("Unpacked:  ", unpacked_val)
assert unpacked_val == 745
print("[PASS] Python -> C++ round-trip test passed!")