## Overview:
C++ and Python codes to demonstrate
1) Packing/Unpacking data to/from CAN messages
2) Automated CLI validation using pytest

## Note:
CAN message is in Intel format (Little endian)

## Project structure:

- **`cpp/`**: C++17 source files, build config, and CLI executable.
  - `CanBitCodec.h` / `CanBitCodec.cpp`: Little-endian bit packing and unpacking logic.
  - `main.cpp`: CLI argument parsing, `std::from_chars` validation, and `stdout` / `stderr` / exit-code handling.
  - `build.ninja`: Ninja build configuration.
  - `can_codec.exe`: Compiled CLI binary (used by the Python test runner).
- **`python/`**: Automated test harness.
  - `packing_test.py`: Runs normal, boundary, and error test cases against `can_codec.exe` via `subprocess` and prints each test result.

### cpp:
    run a test case to pack/unpack data to/from a CAN message

    Inputs from python:
    - (packing) Raw data that will be stored to a CAN message with start bit and length
    - (unpacking) Hex data as string to be stored in the CAN message with start bit and length.

    Outputs to python:
    - (packing) Hex data as string that is stored in a CAN message
    - (unpacking) integer value that is taken from the CAN message

### python:
    Initiate test cases with raw data for packing or Hex string for unpacking with start bit and length that are tossed to cpp executable (can_codec.exe)
    Receive test results from cpp exe and show each test result

## Build procedure on your local system
### 1. Build C++ binary with Ninja
ninja -C cpp

Note: C++17 compatible compiler & ninja build system

### 2. Run pytest suite
python -m pytest -v --tb=short

Note: Install pytest before running the py code
python -m pip install pytest