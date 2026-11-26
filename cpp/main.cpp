#include <iostream>

#include "CanBitCodec.h"
#include <bitset>
#include <string>

using namespace std;

static void printPayloadHex(CanFrame& cf){
    cout << hex << "0x";
    for(auto it = cf.data.begin(); it != cf.data.end(); it++){
        cout << static_cast<int>(*it);
    }
    cout << dec << endl;
}

static void printPayloadBin(CanFrame& cf){
    cout << "0b|";
    for(auto it = cf.data.begin(); it != cf.data.end(); it++){
        cout << bitset<8>(static_cast<int>(*it)) << "|";
    }
    cout << endl;
    cout << dec << endl;
}

//result = subprocess.run([str(EXE_PATH), "pack", str(start_bit), str(length), str(raw_value)]
int main(int argc, char* argv[]){

    CanFrame chassisFrame{id:0x200};
    
    string mode = argv[1];
    uint64_t start_bit = stoi(argv[2]);
    uint64_t length = stoi(argv[3]);
    uint64_t raw = stoi(argv[4]);

    /*
    cout << start_bit << endl;
    cout << length << endl;
    cout << raw << endl;
    */

/*
    if(test_start_bit + test_length > 64){
        cout << "length out of range\n" << endl;
        return 0;
    }

    cout << "start_bit: " << static_cast<int>(test_start_bit) << " with length: " << static_cast<int>(test_length) << endl;
    cout << "input value is " << input_val << endl;

    uint64_t result = 0;
    CanBitCodec::packSignal(chassisFrame, test_start_bit, test_length, input_val);

    printPayloadHex(chassisFrame);
    printPayloadBin(chassisFrame);
    */
}