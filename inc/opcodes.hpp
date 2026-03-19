#pragma once

#include <cstdint>
#include <iterator>

#include "state.hpp"


// 0-series
inline void OP_0nnn(State& state, uint16_t opcode) // SYS addr
{

}; 

inline void OP_00E0(State& state, uint16_t opcode) // CLS
{
    
}; 

inline void OP_00EE(State& state, uint16_t opcode) // RET
{
    state.sp--;
    state.pc = state.stack[state.sp];
}; 


// Standard Control Flow
inline void OP_1nnn(State& state, uint16_t opcode) // JP addr
{
    uint16_t nnn = opcode & 0x0FFF;
    state.pc = nnn;
}; 

inline void OP_2nnn(State& state, uint16_t opcode) // CALL addr
{
    state.stack[state.sp] = state.pc;
    state.sp++;

    uint16_t nnn = opcode & 0x0FFF;
    state.pc = nnn;
};

inline void OP_3xnn(State& state, uint16_t opcode) // SE Vx, byte
{
    uint8_t nn = static_cast<uint8_t>(opcode & 0x00FF);
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    if(nn == state.vregs[x])
    {
        state.pc += 2;
    }
};

inline void OP_4xnn(State& state, uint16_t opcode) // SNE Vx, byte
{
    uint8_t nn = static_cast<uint8_t>(opcode & 0x00FF);
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    if(nn != state.vregs[x])
    {
        state.pc += 2;
    }
};

inline void OP_5xy0(State& state, uint16_t opcode) // SE Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    if(state.vregs[x] == state.vregs[y])
    {
        state.pc += 2;
    }
};


// Data Processing
inline void OP_6xnn(State& state, uint16_t opcode) // LD Vx, byte
{
    uint8_t nn = static_cast<uint8_t>(opcode & 0x00FF);
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    state.vregs[x] = nn;
}; 
inline void OP_7xnn(State& state, uint16_t opcode) // ADD Vx, byte
{
    uint8_t nn = static_cast<uint8_t>(opcode & 0x00FF);
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    state.vregs[x] += nn;
}; 


// 8-series
inline void OP_8xy0(State& state, uint16_t opcode) // LD Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    state.vregs[x] = state.vregs[y];
}; 

inline void OP_8xy1(State& state, uint16_t opcode) // OR Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    state.vregs[x] = state.vregs[x] | state.vregs[y];
}; 

inline void OP_8xy2(State& state, uint16_t opcode) // AND Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    state.vregs[x] = state.vregs[x] & state.vregs[y];
}; 

inline void OP_8xy3(State& state, uint16_t opcode) // XOR Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    state.vregs[x] = state.vregs[x] ^ state.vregs[y];
}; 

inline void OP_8xy4(State& state, uint16_t opcode) // ADD Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    uint16_t res = state.vregs[x] + state.vregs[y];
    uint8_t carry = res > 255 ? 1 : 0;
    state.vregs[x] = res & 0x00FF;
    state.vregs[0xF] = carry;
}; 

inline void OP_8xy5(State& state, uint16_t opcode) // SUB Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    uint8_t carry = (state.vregs[x] >= state.vregs[y]) ? 1 : 0;
    state.vregs[x] = state.vregs[x] - state.vregs[y];
    state.vregs[0xF] = carry;
}; 

inline void OP_8xy6(State& state, uint16_t opcode) // SHR Vx {, Vy}
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t carry = state.vregs[x] & 0x1; 
    state.vregs[x] >>= 1;
    state.vregs[0xF] = carry;
}; 

inline void OP_8xy7(State& state, uint16_t opcode) // SUBN Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    uint8_t carry = (state.vregs[y] >= state.vregs[x]) ? 1 : 0;
    state.vregs[x] = state.vregs[y] - state.vregs[x];
    state.vregs[0xF] = carry;
}; 

inline void OP_8xyE(State& state, uint16_t opcode) // SHL Vx {, Vy}
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t carry = (state.vregs[x] & 0x80) >> 7; 
    state.vregs[x] <<= 1;
    state.vregs[0xF] = carry;       
}; 


// More Logic and Memory
inline void OP_9xy0(State& state, uint16_t opcode)  // SNE Vx, Vy
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    if(state.vregs[x] != state.vregs[y])
    {
        state.pc += 2;
    }
}; 

inline void OP_Annn(State& state, uint16_t opcode) // LD I, addr
{
    uint16_t nnn = opcode & 0x0FFF;
    state.ireg = nnn;
}; 

inline void OP_Bnnn(State& state, uint16_t opcode) // JP V0, addr
{
    uint16_t nnn = opcode & 0x0FFF;
    state.pc = nnn + state.vregs[0x0];
}; 

inline void OP_Cxnn(State& state, uint16_t opcode) // RND Vx, byte
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t nn = static_cast<uint8_t>(opcode & 0x00FF);
    uint8_t rand_byte = static_cast<uint8_t>(rand() % 255);
    state.vregs[x] = rand_byte & nn;
}; 

inline void OP_Dxyn(State& state, uint16_t opcode) // DRW Vx, Vy, nibble
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t y = static_cast<uint8_t>((opcode & 0x00F0) >> 4);
    uint8_t n = static_cast<uint8_t>(opcode & 0x000F);
    
    // uint8_t bytes[n];
    // for(std::size_t i{}; i < n; ++i)
    // {
    //     bytes[i] = state.mem[state.ireg + i];
    // }


    // MORE NEEDS DOING HERE MORE NEEDS DOING HERE
    // MORE NEEDS DOING HERE MORE NEEDS DOING HERE
    // MORE NEEDS DOING HERE MORE NEEDS DOING HERE
    // MORE NEEDS DOING HERE MORE NEEDS DOING HERE
    // MORE NEEDS DOING HERE MORE NEEDS DOING HERE
}; 


// E-series
inline void OP_Ex9E(State& state, uint16_t opcode) // SKP Vx
{
    
}; 

inline void OP_ExA1(State& state, uint16_t opcode) // SKNP Vx
{

}; 


// F-series
inline void OP_Fx07(State& state, uint16_t opcode) // LD Vx, DT
{

}; 

inline void OP_Fx0A(State& state, uint16_t opcode) // LD Vx, K
{

}; 

inline void OP_Fx15(State& state, uint16_t opcode) // LD DT, Vx
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    state.dtreg = state.vregs[x];
}; 

inline void OP_Fx18(State& state, uint16_t opcode) // LD ST, Vx
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    state.streg = state.vregs[x];
}; 

inline void OP_Fx1E(State& state, uint16_t opcode) // ADD I, Vx
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    state.ireg += state.vregs[x];
}; 

inline void OP_Fx29(State& state, uint16_t opcode) // LD F, Vx
{

}; 

inline void OP_Fx33(State& state, uint16_t opcode) // LD B, Vx
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    uint8_t vx = state.vregs[x];
    state.mem[state.ireg] = vx / 100;
    state.mem[state.ireg + 1] = (vx / 10) % 10;
    state.mem[state.ireg + 2] = vx % 10;
}; 

inline void OP_Fx55(State& state, uint16_t opcode) // LD [I], Vx
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    for(std::size_t i{}; i <= x; ++i)
    {
        state.mem[state.ireg + i] = state.vregs[i];
    }
}; 

inline void OP_Fx65(State& state, uint16_t opcode) // LD Vx, [I]
{
    uint8_t x = static_cast<uint8_t>((opcode & 0x0F00) >> 8);
    for(std::size_t i{}; i <= x; ++i)
    {
        state.vregs[i] = state.mem[state.ireg + i];
    }
}; 
