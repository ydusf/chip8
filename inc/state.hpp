#pragma once

#include <cstdint>
#include <cstddef>

struct State
{
    using Instruction = void (*)(State&, uint16_t);

    uint8_t mem[4096]; // memory
    uint16_t stack[16]; // stack
    uint8_t vregs[16]; // V registers
    uint16_t ireg; // I register
    uint16_t pc; // program counter
    uint8_t sp; // stack pointer
    uint8_t dtreg; // display timer register
    uint8_t streg; // sound timer register

    // tables for instruction function pointers
    Instruction main_table[0xF + 1];
    Instruction table0[0xFF + 1];
    Instruction table8[0xF + 1];
    Instruction tableE[0xFF + 1];
    Instruction tableF[0xFF + 1];

    void init();
    void load_font();
    void setup_instruction_tables();

    void cycle();
    uint16_t fetch();
    void execute(uint16_t opcode);

    void load_into_mem(const char* ch8_file);
    void print_bytes(std::size_t from, std::size_t to);
};