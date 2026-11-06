#include "InstructionRegister.h"

void InstructionRegister::fetch(int x) {
    instruction = x;
}

int InstructionRegister::getInstruction() const {
    return instruction;
}

int InstructionRegister::getOpcode() const {
    return instruction / 4096;
}

int InstructionRegister::getOperand() const {
    return instruction % 4096;
}
