#include "VoleMachine.h"

bool VoleMachine::loadProgram(int start, const std::vector<int>& instructions) {
    int number = (int)instructions.size();

    if (start < 0 || start % 2 != 0 ||
        number <= 0 || start + number * 2 > 256) {
        message = "Invalid program address or size!";
        return false;
    }

    reset();

    for (int i = 0; i < number; i++) {
        int instruction = instructions[i];

        if (instruction < 0 || instruction > 65535) {
            message = "Invalid instruction!";
            return false;
        }

        memory.write(start + i * 2, instruction / 256);
        memory.write(start + i * 2 + 1, instruction % 256);
    }

    pc.setValue(start);
    ir.fetch(0);
    isRunning = true;

    message = "Program loaded successfully";
    return true;
}

void VoleMachine::reset() {
    for (int i = 0; i < 256; i++)
        memory.write(i, 0);

    for (int i = 0; i < 16; i++)
        registers.setRegister(i, 0);

    pc.setValue(0);
    ir.fetch(0);
    screenOutput.clear();
    message.clear();
    isRunning = false;
}

// Opcode 1
void VoleMachine::load() {
    int operand = ir.getOperand();

    int r = operand / 256;
    int address = operand % 256;

    registers.setRegister(r, memory.read(address));
}

// Opcode 3
void VoleMachine::store() {
    int operand = ir.getOperand();

    int r = operand / 256;
    int address = operand % 256;

    int x = registers.getRegister(r);

    if (address == 255) {
        // الشاشة: الحرف المقروء يتكتب كما هو، وغير المقروء يتكتب كـ [HH]
        if ((x >= 32 && x <= 126) || x == 10) {
            screenOutput += char(x);
        }
        else {
            const char* digits = "0123456789ABCDEF";
            screenOutput += '[';
            screenOutput += digits[(x >> 4) & 0xF];
            screenOutput += digits[x & 0xF];
            screenOutput += ']';
        }
    }
    else {
        memory.write(address, x);
    }
}

// Opcode 4
void VoleMachine::move() {
    int operand = ir.getOperand();

    int r = (operand / 16) % 16;
    int s = operand % 16;

    registers.setRegister(s, registers.getRegister(r));
}

// Opcodes 5, 6, 7, 8, 9
void VoleMachine::arithmeticLogic() {
    int operand = ir.getOperand();

    int r = operand / 256;
    int s = (operand / 16) % 16;
    int t = operand % 16;

    int x = registers.getRegister(s);
    int y = registers.getRegister(t);
    int result = 0;

    int opcode = ir.getOpcode();

    if (opcode == 5)
        result = alu.add(x, y);

    else if (opcode == 6)
        result = alu.addFloat(x, y);

    else if (opcode == 7)
        result = alu.bitOr(x, y);

    else if (opcode == 8)
        result = alu.bitAnd(x, y);

    else if (opcode == 9)
        result = alu.bitXor(x, y);

    registers.setRegister(r, result);
}

// Opcode A
void VoleMachine::rotate() {
    int operand = ir.getOperand();

    int r = operand / 256;
    int steps = operand % 16;

    int x = registers.getRegister(r);

    registers.setRegister(r, alu.rotateRight(x, steps));
}

// Opcode B
void VoleMachine::jump() {
    int operand = ir.getOperand();

    int r = operand / 256;
    int address = operand % 256;

    if (registers.getRegister(r) == registers.getRegister(0))
        pc.setValue(address);
}

// Opcode C
void VoleMachine::halt() {
    isRunning = false;
    message = "Program stopped";
}

// Fetch, Decode, Execute
void VoleMachine::step() {
    if (!isRunning)
        return;

    if (pc.getValue() < 0 || pc.getValue() >= 255) {
        halt();
        message = "Invalid PC address!";
        return;
    }

    int instruction = memory.read(pc.getValue()) * 256;
    instruction += memory.read(pc.getValue() + 1);

    ir.fetch(instruction);

    pc.increment();

    int opcode = ir.getOpcode();

    if (opcode == 1)
        load();

    else if (opcode == 2) {
        int operand = ir.getOperand();
        int r = operand / 256;
        int value = operand % 256;

        registers.setRegister(r, value);
    }

    else if (opcode == 3)
        store();

    else if (opcode == 4)
        move();

    else if (opcode == 5 || opcode == 6 || opcode == 7 ||
             opcode == 8 || opcode == 9)
        arithmeticLogic();

    else if (opcode == 10)
        rotate();

    else if (opcode == 11)
        jump();

    else if (opcode == 12) {
        if (ir.getOperand() == 0)
            halt();
        else {
            halt();
            message = "Invalid instruction!";
        }
    }

    else {
        halt();
        message = "Invalid instruction!";
    }
}

void VoleMachine::run() {
    int guard = 0;

    while (isRunning && guard++ < 100000)
        step();

    if (isRunning) {
        isRunning = false;
        message = "Stopped: too many steps (infinite loop?)";
    }
}