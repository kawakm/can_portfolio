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

def pack_signal(start_bit: int, length: int, raw_value: int) -> str:
    result = run_codec(["pack", str(start_bit), str(length), str(raw_value)], True)
    return result.stdout.strip()

def unpack_signal(start_bit: int, length: int, hex_payload: str) -> int:
    result = result = run_codec(["unpack", str(start_bit), str(length), hex_payload], True)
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
    str_hex = pack_signal(start_bit, length, raw_value)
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

# if __name__ == "__main__":
#     boundary_check()
#     run_error_check()
#     print("[PASS] All boundary and error check passed.")