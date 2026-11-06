#ifndef PROGRAMCOUNTER_H
#define PROGRAMCOUNTER_H

class ProgramCounter {
private:
    int address = 0;

public:
    void increment();
    void setValue(int x);
    int getValue() const;
};

#endif // PROGRAMCOUNTER_H
