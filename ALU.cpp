#include "ALU.h"
#include <cmath>

int ALU::add(int x, int y)    { return (x + y) & 0xFF; }
int ALU::bitOr(int x, int y)  { return (x | y) & 0xFF; }
int ALU::bitAnd(int x, int y) { return (x & y) & 0xFF; }
int ALU::bitXor(int x, int y) { return (x ^ y) & 0xFF; }

int ALU::rotateRight(int x, int steps) {
    steps %= 8;
    x &= 0xFF;
    return ((x >> steps) | (x << (8 - steps))) & 0xFF;
}

// Format: 1 sign bit | 3 exponent bits (excess-4) | 4 mantissa bits
// value = +/- (mantissa / 16) * 2^(exponent - 4)
double ALU::decodeFloat(int bits) {
    int sign = (bits >> 7) & 1;
    int exp  = (bits >> 4) & 7;
    int man  = bits & 0xF;

    double value = (man / 16.0) * std::pow(2.0, exp - 4);
    return sign ? -value : value;
}

int ALU::encodeFloat(double value) {
    if (value == 0)
        return 0;

    int sign = value < 0 ? 1 : 0;
    value = std::fabs(value);

    int e;
    double m = std::frexp(value, &e);   // value = m * 2^e, m in [0.5, 1)
    int exp = e + 4;
    int man = (int)(m * 16);            // truncation

    if (exp > 7)
        return (sign << 7) | 0x7F;      // overflow: largest value
    if (exp < 0)
        return 0;                       // underflow: zero

    return (sign << 7) | (exp << 4) | (man & 0xF);
}

int ALU::addFloat(int x, int y) {
    return encodeFloat(decodeFloat(x) + decodeFloat(y));
}
