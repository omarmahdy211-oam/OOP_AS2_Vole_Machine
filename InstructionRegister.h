#ifndef INSTRUCTIONREGISTER_H
#define INSTRUCTIONREGISTER_H

class InstructionRegister {
private:
    int instruction = 0;

public:
    void fetch(int x);
    int getInstruction() const;
    int getOpcode() const;
    int getOperand() const;
};

#endif // INSTRUCTIONREGISTER_H
