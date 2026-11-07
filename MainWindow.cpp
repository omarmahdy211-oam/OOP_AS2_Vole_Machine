#include "MainWindow.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QPlainTextEdit>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

static QString hex2(int v) {
    return QString::number(v, 16).toUpper().rightJustified(2, '0');
}

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    auto *central = new QWidget;
    setCentralWidget(central);

    // ---------- Left: program input + buttons ----------
    programEdit = new QPlainTextEdit;
    programEdit->setPlaceholderText(
        "One 4-digit HEX instruction per line\n(text after ; is a comment)");
    startEdit = new QLineEdit("0");

    auto *loadBtn  = new QPushButton("Load");
    auto *stepBtn  = new QPushButton("Step");
    auto *runBtn   = new QPushButton("Run");
    auto *resetBtn = new QPushButton("Reset");

    auto *btnRow = new QHBoxLayout;
    btnRow->addWidget(loadBtn);
    btnRow->addWidget(stepBtn);
    btnRow->addWidget(runBtn);
    btnRow->addWidget(resetBtn);

    auto *left = new QVBoxLayout;
    left->addWidget(new QLabel("Start address (decimal, even):"));
    left->addWidget(startEdit);
    left->addWidget(new QLabel("Program:"));
    left->addWidget(programEdit);
    left->addLayout(btnRow);

    // ---------- Middle: registers + PC/IR + screen ----------
    registerTable = new QTableWidget(16, 1);
    registerTable->setHorizontalHeaderLabels({"Value"});
    for (int i = 0; i < 16; i++) {
        registerTable->setVerticalHeaderItem(
            i, new QTableWidgetItem("R" + QString::number(i, 16).toUpper()));
    }
    registerTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    registerTable->horizontalHeader()->setStretchLastSection(true);

    pcLabel = new QLabel("PC: 00");
    irLabel = new QLabel("IR: 0000");

    screenEdit = new QPlainTextEdit;
    screenEdit->setReadOnly(true);

    auto *middle = new QVBoxLayout;
    middle->addWidget(pcLabel);
    middle->addWidget(irLabel);
    middle->addWidget(registerTable);
    middle->addWidget(new QLabel("Screen (address FF):"));
    middle->addWidget(screenEdit);

    // ---------- Right: 16x16 memory ----------
    memoryTable = new QTableWidget(16, 16);
    for (int i = 0; i < 16; i++) {
        QString h = QString::number(i, 16).toUpper();
        memoryTable->setHorizontalHeaderItem(i, new QTableWidgetItem(h));
        memoryTable->setVerticalHeaderItem(i, new QTableWidgetItem(h + "0"));
    }
    memoryTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    memoryTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    auto *right = new QVBoxLayout;
    right->addWidget(new QLabel("Memory:"));
    right->addWidget(memoryTable);

    statusLabel = new QLabel;

    auto *mainRow = new QHBoxLayout;
    mainRow->addLayout(left, 2);
    mainRow->addLayout(middle, 2);
    mainRow->addLayout(right, 4);

    auto *outer = new QVBoxLayout(central);
    outer->addLayout(mainRow);
    outer->addWidget(statusLabel);

    connect(loadBtn,  &QPushButton::clicked, this, &MainWindow::onLoad);
    connect(stepBtn,  &QPushButton::clicked, this, &MainWindow::onStep);
    connect(runBtn,   &QPushButton::clicked, this, &MainWindow::onRun);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::onReset);

    setWindowTitle("Vole Machine Simulator");
    resize(1100, 650);
    refresh();
}

void MainWindow::onLoad() {
    bool ok = false;
    int start = startEdit->text().trimmed().toInt(&ok);
    if (!ok) {
        QMessageBox::warning(this, "Error", "Start address must be a decimal number.");
        return;
    }

    std::vector<int> instructions;
    const QStringList lines = programEdit->toPlainText().split('\n');

    for (QString line : lines) {
        line = line.section(';', 0, 0).trimmed();   // strip comments
        if (line.isEmpty())
            continue;

        int value = line.toInt(&ok, 16);
        if (!ok || line.size() != 4) {
            QMessageBox::warning(this, "Error", "Invalid instruction: " + line);
            return;
        }
        instructions.push_back(value);
    }

    if (!machine.loadProgram(start, instructions)) {
        QMessageBox::warning(this, "Error", QString::fromStdString(machine.message));
    }

    refresh();
}

void MainWindow::onStep() {
    machine.step();
    refresh();
}

void MainWindow::onRun() {
    machine.run();
    refresh();
}

void MainWindow::onReset() {
    machine.reset();
    refresh();
}

void MainWindow::refresh() {
    for (int i = 0; i < 16; i++) {
        auto *item = new QTableWidgetItem(hex2(machine.registers.getRegister(i)));
        item->setTextAlignment(Qt::AlignCenter);
        registerTable->setItem(i, 0, item);
    }

    int pc = machine.pc.getValue();

    for (int a = 0; a < 256; a++) {
        auto *item = new QTableWidgetItem(hex2(machine.memory.read(a)));
        item->setTextAlignment(Qt::AlignCenter);

        if (machine.running() && (a == pc || a == pc + 1)) {
            item->setBackground(Qt::yellow);
            item->setForeground(Qt::black);
        }

        memoryTable->setItem(a / 16, a % 16, item);
    }

    pcLabel->setText("PC: " + hex2(pc));
    irLabel->setText("IR: " + QString::number(machine.ir.getInstruction(), 16)
                                  .toUpper().rightJustified(4, '0'));
    screenEdit->setPlainText(QString::fromStdString(machine.screenOutput));
    statusLabel->setText(QString::fromStdString(machine.message));
}
