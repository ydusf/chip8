#pragma once

#include <cstdint>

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

}; 


// Standard Control Flow
inline void OP_1nnn(State& state, uint16_t opcode) // JP addr
{

}; 

inline void OP_2nnn(State& state, uint16_t opcode) // CALL addr
{

};

inline void OP_3xnn(State& state, uint16_t opcode) // SE Vx, byte
{

};

inline void OP_4xnn(State& state, uint16_t opcode) // SNE Vx, byte
{

};

inline void OP_5xy0(State& state, uint16_t opcode) // SE Vx, Vy
{

};


// Data Processing
inline void OP_6xnn(State& state, uint16_t opcode) // LD Vx, byte
{

}; 
inline void OP_7xnn(State& state, uint16_t opcode) // ADD Vx, byte
{

}; 


// 8-series
inline void OP_8xy0(State& state, uint16_t opcode) // LD Vx, Vy
{

}; 
inline void OP_8xy1(State& state, uint16_t opcode) // OR Vx, Vy
{

}; 

inline void OP_8xy2(State& state, uint16_t opcode) // AND Vx, Vy
{

}; 

inline void OP_8xy3(State& state, uint16_t opcode) // XOR Vx, Vy
{

}; 

inline void OP_8xy4(State& state, uint16_t opcode) // ADD Vx, Vy
{

}; 

inline void OP_8xy5(State& state, uint16_t opcode) // SUB Vx, Vy
{

}; 

inline void OP_8xy6(State& state, uint16_t opcode) // SHR Vx {, Vy}
{

}; 

inline void OP_8xy7(State& state, uint16_t opcode) // SUBN Vx, Vy
{

}; 

inline void OP_8xyE(State& state, uint16_t opcode) // SHL Vx {, Vy}
{

}; 


// More Logic and Memory
inline void OP_9xy0(State& state, uint16_t opcode)  // SNE Vx, Vy
{

}; 

inline void OP_Annn(State& state, uint16_t opcode) // LD I, addr
{

}; 

inline void OP_Bnnn(State& state, uint16_t opcode) // JP V0, addr

{

}; 

inline void OP_Cxnn(State& state, uint16_t opcode) // RND Vx, byte
{

}; 

inline void OP_Dxyn(State& state, uint16_t opcode) // DRW Vx, Vy, nibble
{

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

}; 

inline void OP_Fx18(State& state, uint16_t opcode) // LD ST, Vx
{

}; 
inline void OP_Fx1E(State& state, uint16_t opcode) // ADD I, Vx
{

}; 

inline void OP_Fx29(State& state, uint16_t opcode) // LD F, Vx
{

}; 

inline void OP_Fx33(State& state, uint16_t opcode) // LD B, Vx
{

}; 

inline void OP_Fx55(State& state, uint16_t opcode) // LD [I], Vx
{

}; 

inline void OP_Fx65(State& state, uint16_t opcode) // LD Vx, [I]
{

}; 
