#include <iostream>

#include "CanBitCodec.h"
#include <bitset>

using namespace std;

int main(){

    CanFrame chassisFrame{id:0x200};

    uint8_t test_start_bit = 10;
    uint8_t test_length = 10;
    uint64_t input_val = 15;

    if(test_start_bit + test_length > 64){
        cout << "length out of range" << endl;
        return 0;
    }

    cout << "start_bit: " << static_cast<int>(test_start_bit) << " with length: " << static_cast<int>(test_length) << endl;
    cout << "input value is " << input_val << endl;

    uint64_t result = 0;
    CanBitCodec::packSignal(chassisFrame, test_start_bit, test_length, input_val);

    cout << hex << "0x";
    for(auto it = chassisFrame.data.begin(); it != chassisFrame.data.end(); it++){
        cout << static_cast<int>(*it);
    }
    cout << endl;

    //bin format
    cout << "0b|";
    for(auto it = chassisFrame.data.begin(); it != chassisFrame.data.end(); it++){
        cout << bitset<8>(static_cast<int>(*it)) << "|";
    }
    cout << endl;
}