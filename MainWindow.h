#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "VoleMachine.h"

class QTableWidget;
class QPlainTextEdit;
class QLineEdit;
class QLabel;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onLoad();
    void onStep();
    void onRun();
    void onReset();

private:
    void refresh();

    VoleMachine machine;

    QTableWidget *memoryTable;
    QTableWidget *registerTable;
    QPlainTextEdit *programEdit;
    QPlainTextEdit *screenEdit;
    QLineEdit *startEdit;
    QLabel *pcLabel;
    QLabel *irLabel;
    QLabel *statusLabel;
};

#endif // MAINWINDOW_H
