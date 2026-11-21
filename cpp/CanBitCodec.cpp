#include "./CanBitCodec.h"

static uint64_t bytesToUint64(const std::array<uint8_t, 8>& data){
    uint64_t result = 0;

    for(auto it = data.begin(); it != data.end(); it++){
        result += *it;
    }
}

static std::array<uint8_t, 8> uint64ToBytes(const uint64_t val){
    std::array<uint8_t, 8> result{};
    uint64_t mask = 0xFF;
    uint8_t offset = 8; //for shifting 8 bit

    for(uint8_t i = 0; i < 8; i++){
        result[i] = static_cast<uint8_t>(val >> (i * offset)) & mask;   
    }

    return result;
}

//input: raw_data with the specified start bit and length and store the value
// onto frame
static void packSignal(CanFrame& frame, uint8_t start_bit, uint8_t length, uint64_t raw_value){

}

//return value in the CAnFrame from the start bit
static uint64_t unpackSignal(const CanFrame& frame, uint8_t start_bit, uint8_t length){

}

// Physical <-> Raw scaling helpers (DBC formula: physical = raw * factor + offset)
static uint64_t physicalToRaw(double physical_value, double factor, double offset){

}
static double rawToPhysical(uint64_t raw_value, double factor, double offset){

}

