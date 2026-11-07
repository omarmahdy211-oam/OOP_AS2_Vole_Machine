==================================================================
CS213: Programming II - Assignment 2 (Part 3)
Vole Machine Simulator with GUI
==================================================================
Faculty of Computers and Artificial Intelligence, Cairo University
First Semester, Year 2026-2027
Instructor: Dr. Mohammad El-Ramly
Section: S1
Date: 6 November 2026

------------------------------------------------------------------
Team Members
------------------------------------------------------------------
Student 1: Mohamed Ibrahem Meawed - 20240459
Student 2: Anas Rafat Ramdan      - 20250093
Student 3: Omar Ahmed Mahdy       - 20250420
Student 4: Eyad Ahmed EL-Sayed    - 20250897
Team leader phone: 01550266376

==================================================================
1. About the Project
==================================================================
An object-oriented simulator for the Vole machine (Brookshear) written
in C++17, with a Qt 6 (Widgets) graphical user interface.

Machine model:
- Main memory: 256 cells (addresses 00 to FF), 8 bits per cell.
- 16 general-purpose registers (R0 to RF), 8 bits each.
- Program Counter (PC) and Instruction Register (IR).
- Each instruction is 16 bits, stored in two consecutive memory cells.
- The PC advances by 2 after every fetch.

Features:
- Load a program into memory at a chosen EVEN start address (hex).
- Load a program from a text file (Open File button) or type it in the
  program box.
- Overwrite any register or memory cell with a new value (double-click
  the cell, type a hex value 00-FF, press Enter).
- Fetch / decode / execute cycle.
- Run the whole program at once, or step by step.
- The GUI shows: memory as a 16x16 matrix, PC, IR, the 16 registers,
  and the screen output. During execution the current instruction cells
  are highlighted in yellow.
- Programs containing invalid instructions are rejected when loading,
  and an invalid instruction stops execution with an error message.
- Reset clears memory, registers, PC, IR and the screen.

Supported instructions:
 1RXY  load register R from memory cell XY
 2RXY  load register R with the value XY
 3RXY  store register R in memory cell XY
 3RFF  store register R to the screen (address FF)
 40RS  move register R to register S
 5RST  add (two's complement), result in R
 6RST  add (floating point), result in R
 7RST  OR
 8RST  AND
 9RST  XOR
 AR0X  rotate register R right X times (circular)
 BRXY  jump to XY if register R equals register 0
 C000  halt

Floating point format (opcode 6): 1 sign bit, 3 exponent bits
(excess-4), 4 mantissa bits. Value = +/- (mantissa/16) * 2^(exponent-4).

Screen (address FF): a printable ASCII value is shown as a character;
any other value is shown as [HH] in hex (for example 0F is shown as [0F]).

Safety: Run stops after 100000 steps (possible infinite loop), and a
PC outside memory halts the machine.

==================================================================
2. Requirements
==================================================================
- Operating system: Windows <10 / 11>
- Compiler: MinGW 64-bit (Qt MinGW kit)
- C++ standard: C++17
- Qt: 6.12.0 (Widgets module)
- CMake: 3.16 or newer
- IDE (optional): CLion / Qt Creator

==================================================================
3. How to Install and Build
==================================================================
1. Install Qt 6.12.0 using the Qt Online Installer and select the
   "MinGW 64-bit" kit (default path: C:/Qt/6.12.0/mingw_64).
2. Extract the project zip file.
3. Open the project folder (the one containing CMakeLists.txt) in
   CLion or Qt Creator.
4. If Qt is installed in a different folder, pass
      -DCMAKE_PREFIX_PATH=<your Qt folder>/mingw_64
   in the CMake options (or edit CMAKE_PREFIX_PATH in CMakeLists.txt).
5. Select the Qt MinGW toolchain, then Build > Build Project.
   The executable VoleGUI.exe is created in the build folder.
6. To run VoleGUI.exe outside the IDE, run from the Qt MinGW
   command prompt:
      windeployqt VoleGUI.exe

==================================================================
4. How to Run (GUI)
==================================================================
The window has three parts: input (left), PC / IR / registers / screen
(middle), and the 16x16 memory matrix (right).

1. Run VoleGUI.exe.
2. Type the start address in "Start address" (hex, even number,
   e.g. 00, 02, F0).
3. Type or paste the program in the "Program" box (format in section 5),
   or click "Open File" to load a .txt program file.
4. Click "Load". The program is copied into memory and the PC is set
   to the start address. A program with an invalid instruction is
   rejected with an error message.
5. Click "Step" to execute one instruction, or "Run" to execute the
   whole program. All displays update after each action.
6. To overwrite a register or a memory cell, double-click it, type a hex
   value (00-FF) and press Enter.
7. Click "Reset" to clear the machine, then load another program.
8. Messages (loaded, stopped, errors) appear at the bottom.

==================================================================
5. Program File Format
==================================================================
- One instruction per line: four hex digits (e.g. 2005).
- Everything after the four hex digits is ignored (comments start with ;).
- Empty lines and comment-only lines (starting with ;) are ignored.

Example (adds 5 and 7 and shows the result 0C on the screen):
    ; Add 5 and 7
    2005   ; load 05 into R0
    2107   ; load 07 into R1
    5201   ; R2 = R0 + R1
    32FF   ; screen <- R2
    C000   ; halt

==================================================================
6. Project Structure
==================================================================
CMakeLists.txt                    Build configuration (Qt6 Widgets)
main.cpp                          Application entry point, GUI style
MainWindow.h / .cpp               GUI window and buttons: <who>
VoleMachine.h / .cpp              Connects all parts, fetch/decode/execute,
                                  run and step: <who>
ALU.h / .cpp                      Arithmetic and logic operations: <who>
MainMemory.h / .cpp               256 x 8-bit memory: <who>
RegisterBank.h / .cpp             The 16 registers R0-RF: <who>
ProgramCounter.h / .cpp           Program counter: <who>
InstructionRegister.h / .cpp      Instruction register: <who>
samples/                          10 test programs (program_01 .. program_10)
screenshots/                      10 GUI screenshots (screenshot_01 .. _10)

==================================================================
7. Sample Programs and Testing
==================================================================
The folder samples/ contains the 10 Vole programs used for testing.
All of them were loaded and run successfully (start address 00).
Each screenshot in screenshots/ shows the state after Run.

 program_01.txt : arithmetic + AND chain
                  Expected: screen [01], R4=15, R5=21, R7=01
 program_02.txt : countdown from 3 using a jump loop
                  Expected: screen [03][02][01]
 program_03.txt : add 5 and 3
                  Expected: R3=08
 program_04.txt : countdown from 5 using a jump loop
                  Expected: screen [05][04][03][02][01]
 program_05.txt : AND / ADD / MOVE / XOR / OR chain
                  Expected: screen [10], R8=10
 program_06.txt : OR then store into memory cell 02
                  Expected: R2=3F, memory[02]=3F (code after C000
                  is not executed)
 program_07.txt : load from memory, AND, conditional jump
                  Expected: screen [00]
 program_08.txt : ADD, AND, store to memory F0-F2 and to the screen
                  Expected: screen [0F], memory F0=0F, F1=03, F2=11
 program_09.txt : bitwise OR of 06 and 08
                  Expected: screen [0E]
 program_10.txt : add 7 and 7, store in memory cell 00
                  Expected: R2=0E, memory[00]=0E, screen empty

==================================================================
8. Screenshots
==================================================================
Folder screenshots/ (PNG files):
 screenshot_01.png : program_01 after Run
 screenshot_02.png : program_02 after Run
 screenshot_03.png : program_03 after Run
 screenshot_04.png : program_04 after Run
 screenshot_05.png : program_05 after Run
 screenshot_06.png : program_06 after Run
 screenshot_07.png : program_07 after Run
 screenshot_08.png : program_08 after Run
 screenshot_09.png : program_09 after Run
 screenshot_10.png : program_10 after Run
GitHub project screenshots: <add file names or "see report">

==================================================================
9. Work Breakdown
==================================================================
Mohamed Ibrahem : MainMemory-registerbank
Anas            : VoleMachine
Omar            : IR-PC-Main
Eyad            : VoleMachine
GUI             : Mohamed Ibrahem
Report / design / videos : All The Team

Collaboration was done through a private GitHub repository.

==================================================================
10. Videos
==================================================================
AI design process video: https://drive.google.com/file/d/1iGj1PTrQWc85V-QRuZrzDf2ZFSgBsZ3P/view?usp=drivesdk 
GUI demonstration video: https://drive.google.com/file/d/1sX00OZnOTPbV7uFn-sxCYhPBi5mLS2LZ/view?usp=drivesdk

==================================================================
11. Githup link: https://github.com/omarmahdy211-oam/OOP_AS2_Vole_Machine
==================================================================
12. Document link: https://drive.google.com/file/d/1pl7HOzjKFuU1n5pV9A3rZcYKRvWGe-wh/view?usp=sharing
