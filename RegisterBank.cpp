#include "RegisterBank.h"
using namespace std;

void RegisterBank::setRegister(int r, int x) {
    registers[r] = x % 256;
}

int RegisterBank::getRegister(int r) const {
    return registers[r];
}

void RegisterBank::display() const {
    cout << "\nRegisters:\n";

    for (int i = 0; i < 16; i++) {
        cout << "R" << hex << uppercase << i
             << " = " << dec << registers[i] << endl;
    }
}
