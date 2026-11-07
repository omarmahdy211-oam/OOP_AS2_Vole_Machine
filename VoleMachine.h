#ifndef VOLEMACHINE_H
#define VOLEMACHINE_H

#include <string>
#include <vector>

#include "MainMemory.h"
#include "RegisterBank.h"
#include "ProgramCounter.h"
#include "InstructionRegister.h"
#include "ALU.h"

class VoleMachine {
private:
    bool isRunning = false;
    ALU alu;

public:
    MainMemory memory;
    RegisterBank registers;
    ProgramCounter pc;
    InstructionRegister ir;

    std::string screenOutput;   // كل اللي اتكتب على العنوان FF
    std::string message;        // رسالة حالة/خطأ للـ GUI

    bool loadProgram(int start, const std::vector<int>& instructions);
    void reset();

    void load();              // Opcode 1
    void store();             // Opcode 3
    void move();              // Opcode 4
    void arithmeticLogic();   // Opcodes 5, 6, 7, 8, 9
    void rotate();            // Opcode A
    void jump();              // Opcode B
    void halt();              // Opcode C

    void step();              // Fetch, Decode, Execute
    void run();

    bool running() const { return isRunning; }
};

#endif // VOLEMACHINE_H