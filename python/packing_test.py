from pathlib import Path
import subprocess
import pytest

REPO_ROOT = Path(__file__).resolve().parent.parent
EXE_PATH = REPO_ROOT / "cpp" / "can_codec.exe"

if not EXE_PATH.exists():
    raise FileNotFoundError(f"Exe file not found at : {EXE_PATH}")

def run_codec(args: list[str], check_arg: bool):
    
    return subprocess.run([str(EXE_PATH)] + args,
        capture_output=True,
        text=True,
        check=check_arg)

def pack_signal(start_bit: int, length: int, raw_value: int, payload: str) -> str:
    result = run_codec(["pack", str(start_bit), str(length), str(raw_value), payload], True)
    return result.stdout.strip()

def unpack_signal(start_bit: int, length: int, hex_payload: str) -> int:
    result = run_codec(["unpack", str(start_bit), str(length), hex_payload, ""], True)
    return int(result.stdout.strip())

@pytest.mark.parametrize(
    "start_bit,length,raw_value",
    [
        (0, 1, 0),
        (0, 1, 1),
        (0, 8, 255),
        (7, 10, 0),
        (7, 10, 1023),
        (12, 10, 750),
        (54, 10, 1023),
        (0, 64, (1 << 64) - 1),
    ],
)

def test_boundary_check(start_bit: int, length: int, raw_value: int):
    payload = "0000000000000000"
    str_hex = pack_signal(start_bit, length, raw_value, payload)
    unpacked_value = unpack_signal(start_bit, length, str_hex)
    print("str hex: " + str_hex)
    print("unpacked value: " + str(unpacked_value))
    assert unpacked_value == raw_value

@pytest.mark.parametrize(
    "invalid_args",
    [
        ["pack", "10", "10"],
        ["pack", "0", "0", "1"],
        ["pack", "60", "10", "1"],
        ["pack", "0", "8", "-1"],
        ["pack", "0", "8", "10abc"],
        ["unpack", "0", "8", "001122"],
        ["unpack", "0", "8", "ZZZZZZZZZZZZZZZZ"],
        ["invalid_mode", "0", "8", "1"],
    ],
) 

def test_error_check(invalid_args: list[str]) -> None:
    result = run_codec(invalid_args, False)
    print(result.stdout)
    print(result.stderr)
    assert result.returncode != 0, (
        f"Expected non-zero exit code for {invalid_args}, "
        f"got {result.returncode}. stderr={result.stderr!r}"
    )

# @pytest.mark.parametrize(
#     "can_signal_data",
#     [
#         (0, 8, 1),
#         (7, 10, 1),
#         (17, 7, 1),
#         (54, 10, 1)
#     ]
# )

def test_multiple_signals_packing_check() -> None:
    '''TODO: pack signals and maintain the can message data.
        unpack signals and validate () how to handle hexval??

    '''
    #pack multiple signals
    can_signals = [
        (0, 8, 2),
        (8, 10, 1),
        (18, 6, 1),
        (54, 10, 1)
    ]
    #unpack multiple signals then validate the unpacked one is same as the packed one.
    result = "0000000000000000"
    for c in can_signals:
        # print("packing param: ", c[0], c[1], c[2], result)
        result = pack_signal(c[0], c[1], c[2], result) #return val is in hex
        # print("returned result: ", result)

    for c in can_signals:
        print("Unpacking param: start", c[0], "len", c[1], "expected", c[2], result)
        unpacked_val = unpack_signal(c[0], c[1], result)
        print(unpacked_val)
        assert unpacked_val == c[2]

# if __name__ == "__main__":
#     boundary_check()
#     run_error_check()
#     print("[PASS] All boundary and error check passed.")