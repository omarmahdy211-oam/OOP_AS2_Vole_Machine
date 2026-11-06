#include "MainMemory.h"
using namespace std;

void MainMemory::write(int address, int value) {
    cells[address] = value;
}

int MainMemory::read(int address) const {
    return cells[address];
}

void MainMemory::display() const {
    cout << "\nMemory:\n";

    for (int i = 0; i < 256; i++) {
        if (i % 16 == 0)
            cout << "\n";

        cout << hex << uppercase
             << setw(2) << setfill('0') << cells[i] << " ";
    }

    cout << dec << "\n";
}
