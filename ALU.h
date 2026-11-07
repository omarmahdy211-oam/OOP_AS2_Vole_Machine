#ifndef ALU_H
#define ALU_H

class ALU {
public:
    int add(int x, int y);              // opcode 5: two's complement
    int addFloat(int x, int y);         // opcode 6: floating point
    int bitOr(int x, int y);            // opcode 7
    int bitAnd(int x, int y);           // opcode 8
    int bitXor(int x, int y);           // opcode 9
    int rotateRight(int x, int steps);  // opcode A

private:
    double decodeFloat(int bits);
    int encodeFloat(double value);
};

#endif // ALU_H
