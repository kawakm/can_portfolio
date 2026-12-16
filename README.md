<<<<<<< HEAD
Mark

Overview:
=======
## Overview:
>>>>>>> e58dbedffd78119ab091e5d62730fb3b7d746fbe
C++ and Python codes to demonstrate
1) Packing data to a CAN message
2) Unpacking data from a CAN message

<<<<<<< HEAD
Note:
CAN message is in Intel format (Little endian)

Project structure:

.
├── cpp/
│   ├── CanBitCodec.h
│   ├── CanBitCodec.cpp
│   ├── main.cpp
│   ├── build.ninja
│   └── can_codec.exe
└── python/
    └── packing_test.py

cpp:
=======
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
>>>>>>> e58dbedffd78119ab091e5d62730fb3b7d746fbe
    run a test case to pack/unpack data to/from a CAN message

    Inputs from python:
    - (packing) Raw data that will be stored to a CAN message with start bit and length
    - (unpacking) Hex data as string to be stored in the CAN message with start bit and length.

<<<<<<< HEAD
    OUtputs to python:
    - (packing) Hex data as string that is stored in a CAN message
    - (unpacking) integer value that is taken from the CAN message

python:
    Initiate test cases with raw data for packing or Hex string for unpacking with start bit and length that are tossed to cpp executable (can_codec.exe)
    Receive test results from cpp exe and show each test result

Build procedure:
cpp:
    Run cpp/ninja
python:
    Run python/packing_test.py

Example Usages:

#[Packing] Stores 750 (raw data) in a CAN message from start_bit = 10 with length = 15
cpp/can_codec.exe pack 10 15 750

#[Unpacking] Retrieve data of 15 bit length from start bit = 10 from a CAN message that is represented as string of hex values "00000000002ee000"
cpp/can_codec.exe pack 10 15 00000000002ee000
=======
    Outputs to python:
    - (packing) Hex data as string that is stored in a CAN message
    - (unpacking) integer value that is taken from the CAN message

### python:
    Initiate test cases with raw data for packing or Hex string for unpacking with start bit and length that are tossed to cpp executable (can_codec.exe)
    Receive test results from cpp exe and show each test result

## Build procedure:
### cpp:
    Run cpp/ninja
### python:
    Run python -m pytest -v python/packing_test.py    

## Example Usages:

### Packing:
##### Stores 750 (raw data) in a CAN message from start_bit = 10 with length = 15
    cpp/can_codec.exe pack 10 15 750

### Unpacking:
##### Retrieve data of 15 bit length from start bit = 10 from a CAN message that is represented as string of hex values "00000000002ee000"
    cpp/can_codec.exe pack 10 15 00000000002ee000
>>>>>>> e58dbedffd78119ab091e5d62730fb3b7d746fbe
