#include <iostream>

#include "CanBitCodec.h"
#include <bitset>
#include <string>
#include <array>
#include <iomanip>

using namespace std;

static void printPayloadHex(CanFrame& cf){
    cout << hex;
    for(auto it = cf.data.begin(); it != cf.data.end(); it++){
        cout << setw(2) << setfill('0') << static_cast<int>(*it);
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

static array<uint8_t, 8> parseHexPayload(const string& hex_str){
    
    array<uint8_t, 8> arr = {0};
    string tempstr = "";

    for(int i = 0; i < 8; i++){
        tempstr = hex_str.substr(i * 2, 2);
        arr[i] = static_cast<uint8_t>(stoi(tempstr, nullptr, 16));
    }

    return arr;
}

int main(int argc, char* argv[]){

    CanFrame canFrame{id:0x200};
    
    uint64_t start_bit = 12;
    uint64_t length = 10;
    uint64_t raw = 0;
    string pload = "";

    if(argc == 1){
        
        string str = "00000000002ee000";
        CanFrame cf{id:0x200, data:parseHexPayload(str)};
        uint64_t result = CanBitCodec::unpackSignal(cf, start_bit, length);

        cout << dec << "result: " << result << endl;

        printPayloadHex(cf);
        printPayloadBin(cf);

        return 0;
    }

    if(start_bit + length > 64){
        cout << "length out of range\n" << endl;
        return 0;
    }

    string mode = argv[1];
    start_bit = stoi(argv[2]);
    length = stoi(argv[3]);
    if(mode == "pack"){ //  result = subprocess.run([str(EXE_PATH), "pack", str(start_bit), str(length), str(raw_value)]
        
        raw = stoi(argv[4]);
        CanBitCodec::packSignal(canFrame, start_bit, length, raw);
        printPayloadHex(canFrame);
    }
    else if(mode == "unpack"){ //  result = subprocess.run([str(EXE_PATH), "unpack", str(start_bit), str(length), hex_payload],
        
        uint64_t result = 0;
        pload = argv[4];

        CanFrame cf{id:0x200, data:parseHexPayload(pload)};
        
        result = CanBitCodec::unpackSignal(cf, start_bit, length);
        cout << dec << result << endl;
    }
    return 0;
}

