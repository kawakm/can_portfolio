#pragma once

#include <cstdint>
#include <array>

struct CanFrame{
    uint32_t id{0};
    std::array<uint8_t, 8> data{};
};

class CanBitCodec{
    //Conversion uint8_t array (8 elem) <=> uint64_t
    public:
    static uint64_t bytesToUint64(const std::array<uint8_t, 8>& data);
    static std::array<uint8_t, 8> uint64ToBytes(const uint64_t val);
    static uint64_t getMaskByLength(uint8_t len);
    
    //input: raw_data with the specified start bit and length and store the value
    // onto frame
    static void packSignal(CanFrame& frame, uint8_t start_bit, uint8_t length, uint64_t raw_value);

    //return value in the CAnFrame from the start bit
    static uint64_t unpackSignal(const CanFrame& frame, uint8_t start_bit, uint8_t length);

    // Physical <-> Raw scaling helpers (DBC formula: physical = raw * factor + offset)
    static uint64_t physicalToRaw(double physical_value, double factor, double offset);
    static double rawToPhysical(uint64_t raw_value, double factor, double offset);
};