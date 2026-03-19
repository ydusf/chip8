#include <SDL.h>

#include <iostream>
#include <iomanip>

#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#include <algorithm>
#include <vector>
#include <thread>
#include <chrono>

#include "../inc/state.hpp"


void load_hex_into_binary_file(const std::string& hex_data, const char* file)
{
    std::vector<uint8_t> bytes;
    std::stringstream ss(hex_data);
    std::string byte_str;

    while (ss >> byte_str) 
    {
        uint32_t byte = std::stoul(byte_str, nullptr, 16);
        bytes.push_back(static_cast<uint8_t>(byte));
    }

    std::ofstream out_file(file, std::ios::binary);
    if (out_file.is_open())
    {
        out_file.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
        out_file.close();
        std::cout << "Hex converted to binary and written to: " << file << '\n';
    }
}

int main(int argc, char* argv[])
{
    // State state;
    // state.init();

    // // const std::string hex_data = 
    // //     "00 E0 A2 2A 60 0C 61 08 D0 1F 70 09 A2 39 D0 1F "
    // //     "A2 48 70 08 D0 1F 12 28 00 EE 80 00 80 00 80 00 "
    // //     "80 00 00 00 00 00 00 00 12 12 12 12 12 12 12 12 "
    // //     "00 00 00 00 00 00 00 00 3C 3C 3C 3C 3C 3C 3C 3C "
    // //     "3C 3C 3C 3C 3C 3C 3C 3C 00 00 00 00 00 00 00 00";

    // // load_hex_into_binary_file(hex_data, "ibm.ch8");

    // state.load_into_mem("ibm.ch8");

    // // state.print_bytes(0x200, 0x250);

    // while (true)
    // {
    //     state.cycle();

    //     // Update timers

    //     // Update the screen

    //     std::this_thread::sleep_for(std::chrono::microseconds(1000000 / 700));
    // }
}


