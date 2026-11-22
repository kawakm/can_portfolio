#include "./CanBitCodec.h"
#include <iostream>
using namespace std;

uint64_t CanBitCodec::bytesToUint64(const std::array<uint8_t, 8>& data){
    
    uint64_t result = 0;

    for(auto it = data.begin(); it != data.end(); it++){
        result += *it;
    }

    return result;
}

std::array<uint8_t, 8> CanBitCodec::uint64ToBytes(const uint64_t val){
    
    std::array<uint8_t, 8> result{};
    uint8_t mask = 0xFF;
    uint8_t offset = 8; //for shifting 8 bit

    int j = 7;
    for(int i = 0; i < 8; i++){
        result[i] = static_cast<uint8_t>(val >> (j * offset)) & mask;  
        j--;
    }

    return result;
}

//input: raw_data with the specified start bit and length and store the value onto frame's data
void CanBitCodec::packSignal(CanFrame& frame, uint8_t start_bit, uint8_t length, uint64_t raw_value){
    uint64_t mask = (1ULL << length)-1;
    //cout << "mask: " << static_cast<long long int>(mask) << endl;
    raw_value = (raw_value & mask) << start_bit;
    //cout << "raw_value: " << static_cast<long long int>(raw_value) << endl;
    uint64_t frameData = bytesToUint64(frame.data);
    frameData &= ~(mask << start_bit);
    frame.data = uint64ToBytes(frameData | raw_value);
}

//return value in the CAnFrame from the start bit
uint64_t CanBitCodec::unpackSignal(const CanFrame& frame, uint8_t start_bit, uint8_t length){
    uint64_t frameData = bytesToUint64(frame.data);
    uint64_t mask = (1ULL << length) - 1;
    return (frameData >> start_bit) & mask;
}

// Physical <-> Raw scaling helpers (DBC formula: physical = raw * factor + offset)
uint64_t CanBitCodec::physicalToRaw(double physical_value, double factor, double offset){
    return 0;
}
double CanBitCodec::rawToPhysical(uint64_t raw_value, double factor, double offset){
    return 0.0;
}

