#include <iostream>
#include <iomanip>

#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#include <algorithm>
#include <vector>


struct State
{
    uint8_t mem[4096]; // memory
    uint16_t stack[16]; // stack
    uint8_t vregs[16]; // V registers
    uint16_t ireg; // I register
    uint16_t pc; // program counter
    uint8_t sp; // stack pointer
    uint8_t dtreg; // display timer register
    uint8_t streg; // sound timer register

    void init()
    {
        pc = 0x200;
        std::fill(std::begin(mem), std::end(mem), 0);
        std::fill(std::begin(vregs), std::end(vregs), 0);
        load_font();
    }

    void load_font()
    {   
        // The standard CHIP-8 font set (0-9, A-F)
        const uint8_t fontset[80] = {
            0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
            0x20, 0x60, 0x20, 0x20, 0x70, // 1
            0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
            0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
            0x90, 0x90, 0xF0, 0x10, 0x10, // 4
            0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
            0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
            0xF0, 0x10, 0x20, 0x40, 0x40, // 7
            0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
            0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
            0xF0, 0x90, 0xF0, 0x90, 0x90, // A
            0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
            0xF0, 0x80, 0x80, 0x80, 0xF0, // C
            0xE0, 0x90, 0x90, 0x90, 0xE0, // D
            0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
            0xF0, 0x80, 0xF0, 0x80, 0x80  // F
        };

        for (std::size_t i{}; i < 80; ++i)
        {
            mem[i] = fontset[i];
        }
    };

    void load_into_mem(const char* ch8_file)
    {
        std::ifstream file(ch8_file, std::ios::binary | std::ios::ate);

        if(file.is_open())
        {
            std::cout << "File opened." << '\n';

            std::streamsize size = file.tellg();
            file.seekg(0, std::ios::beg);

            if (size > 0 && size <= 3584) 
            {
                std::cout << "File loaded into memory." << '\n';

                file.read(reinterpret_cast<char*>(&mem[0x200]), size);
            }

            file.close();
        }
    }

    void print_bytes()
    {
        for(std::size_t i{0x200}; i < 0x250; ++i) 
        {
            std::cout << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(mem[i]) << " ";

            if ((i + 1) % 16 == 0) 
            {
                std::cout << '\n';
            }
        }

        std::cout << std::dec << '\n';
    }
};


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

int main()
{
    State state;
    state.init();

    const std::string hex_data = 
        "00 E0 A2 2A 60 0C 61 08 D0 1F 70 09 A2 39 D0 1F "
        "A2 48 70 08 D0 1F 12 28 00 EE 80 00 80 00 80 00 "
        "80 00 00 00 00 00 00 00 12 12 12 12 12 12 12 12 "
        "00 00 00 00 00 00 00 00 3C 3C 3C 3C 3C 3C 3C 3C "
        "3C 3C 3C 3C 3C 3C 3C 3C 00 00 00 00 00 00 00 00";

    load_hex_into_binary_file(hex_data, "ibm.ch8");

    state.load_into_mem("ibm.ch8");

    state.print_bytes();




}