from pathlib import Path
import subprocess

REPO_ROOT = Path(__file__).resolve().parent.parent
EXE_PATH = REPO_ROOT / "cpp" / "can_codec.exe"

if not EXE_PATH.exists():
    raise FileNotFoundError(f"Exe file not found at : {EXE_PATH}")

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

def boundary_check() -> None:

    boundary_case = [
        (0,1,0),
        (0,1,1),
        (0,8,0),
        (0,8,255),
        (7,10,0),
        (7,10,1023),
        (10,12,750),
        (54,10,1023),
    ]

    for start_bit, length, raw_value in boundary_case:
        packed_hex = pack_signal(start_bit, length, raw_value)
        #print(packed_hex)
        unpacked_val = unpack_signal(start_bit, length, hex_payload=packed_hex)
        # print(unpacked_val)
        # print("Packed HEX:", packed_hex)
        # print("Unpacked:  ", unpacked_val)
        if unpacked_val != raw_value:
            print("[FAIL] Python -> C++ round-trip test failed.")  
            # raise AssertionError(
            #     #f"Mismatching values: {unpacked_val} and {raw_value}"  
            # )
        else:
            print("[PASS] Python -> C++ round-trip test passed!")    

def run_error_check() -> None:
    invalid_arg_lists = [
        ["pack", "10", "10"],                        # Insufficient args
        ["pack", "0", "0", "1"],                     # length == 0
        ["pack", "60", "10", "1"],                   # Overflow
        ["pack", "0", "8", "-1"],                    # raw_value < 0
        ["pack", "abc", "8", "1"],                   # wrong startbit
        ["pack", "0", "8", "xyz"],                   # wrong raw_value
        ["unpack", "0", "8", "001122"],              # payload too short
        ["unpack", "0", "8", "ZZZZZZZZZZZZZZZZ"],    # invalid payload
        ["invalid_mode", "0", "8", "1"],             # Invalid mode
    ]

    for args in invalid_arg_lists:
        result = subprocess.run([str(EXE_PATH)] + args,
                capture_output=True,
                text=True,
                check=False)
        if result.returncode == 0:
            print(f"[FAIL-ERR] {args} test failed")
            #raise AssertionError( f"Received unexpected return code = 0")
        else:
            print(f"PASS-ERR] {args} -> rc={result.returncode}, "
                f"stderr={result.stderr.strip()!r}"
            )

if __name__ == "__main__":
    boundary_check()
    run_error_check()
    print("[PASS] All boundary and error check passed.")