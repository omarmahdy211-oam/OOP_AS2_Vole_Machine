#ifndef MAINMEMORY_H
#define MAINMEMORY_H

#include <iostream>
#include <iomanip>
using namespace std;

class MainMemory {
private:
    int cells[256] = {};

public:
    void write(int address, int value);
    int read(int address) const;
    void display() const;
};

#endif // MAINMEMORY_H
