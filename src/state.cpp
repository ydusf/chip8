#include <iostream>
#include <cstring>
#include <fstream>
#include <algorithm>

#include <inttypes.h>

#include "../inc/state.hpp"
#include "../inc/opcodes.hpp"

static void Table0(State& state, uint16_t opcode)
{ 
    state.table0[opcode & 0x00FF](state, opcode); 
}

static void Table8(State& state, uint16_t opcode)
{ 
    state.table8[opcode & 0x000F](state, opcode); 
}

static void TableE(State& state, uint16_t opcode)
{ 
    state.tableE[opcode & 0x00FF](state, opcode); 
}

static void TableF(State& state, uint16_t opcode)
{ 
    state.tableF[opcode & 0x00FF](state, opcode); 
}

void State::init()
{
    pc = 0x200;
    std::fill(std::begin(mem), std::end(mem), 0);
    std::fill(std::begin(stack), std::end(stack), 0);
    std::fill(std::begin(vregs), std::end(vregs), 0);
    ireg = 0;

    load_font();
    setup_instruction_tables();
}

void State::load_font()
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

void State::setup_instruction_tables()
{
    main_table[0x0] = &Table0;
    main_table[0x1] = &OP_1nnn;
    main_table[0x2] = &OP_2nnn;
    main_table[0x3] = &OP_3xnn;
    main_table[0x4] = &OP_4xnn;
    main_table[0x5] = &OP_5xy0;
    main_table[0x6] = &OP_6xnn;
    main_table[0x7] = &OP_7xnn;
    main_table[0x8] = &Table8;
    main_table[0x9] = &OP_9xy0;
    main_table[0xA] = &OP_Annn;
    main_table[0xB] = &OP_Bnnn;
    main_table[0xC] = &OP_Cxnn;
    main_table[0xD] = &OP_Dxyn;
    main_table[0xE] = &TableE;
    main_table[0xF] = &TableF;

    table0[0xE0] = &OP_00E0;
    table0[0xEE] = &OP_00EE;

    table8[0x0] = &OP_8xy0;
    table8[0x1] = &OP_8xy1;
    table8[0x2] = &OP_8xy2;
    table8[0x3] = &OP_8xy3;
    table8[0x4] = &OP_8xy4;
    table8[0x5] = &OP_8xy5;
    table8[0x6] = &OP_8xy6;
    table8[0x7] = &OP_8xy7;
    table8[0xE] = &OP_8xyE;
    
    tableE[0x9E] = &OP_Ex9E;
    tableE[0xA1] = &OP_ExA1;

    tableF[0x07] = &OP_Fx07;
    tableF[0x0A] = &OP_Fx0A;
    tableF[0x15] = &OP_Fx15;
    tableF[0x18] = &OP_Fx18;
    tableF[0x1E] = &OP_Fx1E;
    tableF[0x29] = &OP_Fx29;
    tableF[0x33] = &OP_Fx33;
    tableF[0x55] = &OP_Fx55;
    tableF[0x65] = &OP_Fx65;
}

void State::load_into_mem(const char* ch8_file)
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

void State::cycle()
{
    uint16_t opcode = fetch();
    execute(opcode);
}

uint16_t State::fetch()
{
    uint16_t opcode = (static_cast<uint16_t>(mem[pc]) << 8) | mem[pc + 1];
    pc += 2;
    return opcode;
}

void State::execute(uint16_t opcode)
{
    printf("Executing instruction: 0x%04" PRIX16 "\n", opcode);
    main_table[(opcode & 0xF000) >> 12](*this, opcode);
}

void State::print_bytes(std::size_t from, std::size_t to)
{
    if(from < 0x200 || to > 0x1000)
    {
        std::cout << "Can only read from 0x200 to 0x1000" << '\n';
        return;
    }

    for(std::size_t i{from}; i < to; ++i) 
    {
        std::cout << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(mem[i]) << " ";

        if ((i + 1) % 16 == 0) 
        {
            std::cout << '\n';
        }
    }

    std::cout << std::dec << '\n';
}