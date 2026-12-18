#include <iostream>

#include "CanBitCodec.h"
#include <bitset>
#include <string>
#include <array>
#include <iomanip>
#include <string_view>
#include <charconv>

const int ARGC_EXPECTED = 6;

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

    if(hex_str.size() < 16){
        throw invalid_argument("Hex payload must be at least 16.");
    }
    
    array<uint8_t, 8> arr = {0};
    string tempstr = "";

    for(int i = 0; i < 8; i++){
        tempstr = hex_str.substr(i * 2, 2);
        arr[i] = static_cast<uint8_t>(stoi(tempstr, nullptr, 16));
    }

    return arr;
}

int main(int argc, char* argv[]){

    CanFrame canFrame{id:0x000};
    
    uint64_t start_bit = 0;
    uint64_t length = 100;
    uint64_t raw = 0;
    string pload = "";

    if(argc == 1){ /* without args */

        start_bit = 10;
        length = 12;
        raw = 750;
        string str = "00000000002ee000";

        CanFrame cf{id:0x200, data:parseHexPayload(str)};
        uint64_t result = CanBitCodec::unpackSignal(cf, start_bit, length);

        cout << dec << "result: " << result << endl;

        printPayloadHex(cf);
        printPayloadBin(cf);

        return 0;
    } else if(argc != ARGC_EXPECTED){
       cerr << "Insufficient args. Expected: can_codec.exe {pack|unpack} start_bit bit_length {raw_value(packing)|hex_payload(unpacking)}";
       return 1;
    }
                    
    string mode = argv[1];
    try{
        start_bit = stoull(argv[2]);
        length = stoull(argv[3]);
    } catch(exception& e){
        cerr << "Unexpected input values for start bit or length: " << e.what() << endl;
        return 1;
    }
    
    /* Validate length and start bit */
    if((length == 0) || 
       (start_bit + length > 64))
    {
        cerr << "Length out of range" << endl;
        return 1;
    }
    if(length == 64 && start_bit != 0){
        cerr << "Data to be stored out of range" << endl;
        return 1;
    }

    if(start_bit > 63){
        cerr << "start bit must not be over 63 (63 is the last bit location): " << start_bit << endl;
        return 1;
    }

    /* mode operations */
    // Todo: validate argv5 is string of hex num
    if(mode == "pack"){ //  result = subprocess.run([str(EXE_PATH), "pack", str(start_bit), str(length), str(raw_value)]
        string_view str = argv[4];

        unsigned long long int value{};
        auto [ptr, ec] = from_chars(str.data(),  str.data() + str.size(), value);
        if ((ec == errc() && ptr == str.data() + str.size()) == false){
            cerr << "Unexpected raw value."<< endl;
            return 1;
        }
        try{
            raw = stoull(argv[4]);
        } catch(exception& e){
            cerr << "Unexpected raw value: " << e.what() << endl;
            return 1;
        }

        //Validate argv[5] here. try catch then return cerr as argv[4]
        {

        }

        //update canframe that is received from python.
        string orig_hex_str_payload = argv[5]; //need to validate it.
        canFrame.data = parseHexPayload(orig_hex_str_payload);

        CanBitCodec::packSignal(canFrame, start_bit, length, raw);
        printPayloadHex(canFrame);
    }
    else if(mode == "unpack"){ //  result = subprocess.run([str(EXE_PATH), "unpack", str(start_bit), str(length), hex_payload],
        
        uint64_t result = 0;
        pload = argv[4];
        CanFrame cf;
        cf.id = 0x200;

        try{
            cf.data = parseHexPayload(pload);
        }catch(const exception& e){
            cerr << "Invalid Hex input: " << e.what() << endl;
            return 1;
        }
        
        result = CanBitCodec::unpackSignal(cf, start_bit, length);
        cout << dec << result << endl;
    }
    else{
        cerr << "Unknown mode" << endl;
        return 1;
    }
    return 0;
}

