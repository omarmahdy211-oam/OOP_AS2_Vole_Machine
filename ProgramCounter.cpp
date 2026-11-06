#include "ProgramCounter.h"

void ProgramCounter::increment() {
    address += 2;
}

void ProgramCounter::setValue(int x) {
    address = x;
}

int ProgramCounter::getValue() const {
    return address;
}
