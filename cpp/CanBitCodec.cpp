#include "./CanBitCodec.h"
#include <iostream>
using namespace std;

uint64_t CanBitCodec::bytesToUint64(const std::array<uint8_t, 8>& data){
    
    uint64_t result = 0;

    int j = 7;
    for(size_t i = 0; i < data.size(); i++){
        result |= ((static_cast<uint64_t>(data[i]) << (j * 8)));
        j--;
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

uint64_t CanBitCodec::getMaskByLength(uint8_t len){
    uint64_t mask{0};
    if(len == 64){
        mask = ~0ULL;
    }
    else{
        mask = (1ULL << len) - 1;
    }
    return mask;
}

//input: raw_data with the specified start bit and length and store the value onto frame's data
void CanBitCodec::packSignal(CanFrame& frame, uint8_t start_bit, uint8_t length, uint64_t raw_value){
    
    uint64_t mask = getMaskByLength(length);
    uint64_t frameData = bytesToUint64(frame.data);

    //move raw value to the location that is supposed to be stored on 64bit data.
    raw_value = (raw_value & mask) << start_bit;
    //fll 0s to only the data of the specified length (masked data)
    frameData &= ~(mask << start_bit);
    //OR op to update the intended data of the length
    frame.data = uint64ToBytes(frameData | raw_value);
}

//return value in the CanFrame from the start bit
uint64_t CanBitCodec::unpackSignal(const CanFrame& frame, uint8_t start_bit, uint8_t length){
    
    uint64_t frameData = bytesToUint64(frame.data);
    uint64_t mask = getMaskByLength(length);

    return (frameData >> start_bit) & mask;
}
