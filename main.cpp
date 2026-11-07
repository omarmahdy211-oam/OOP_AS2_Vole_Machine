#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setStyleSheet(R"(
    QWidget {
        background-color: #000000;
        color: #FFFFFF;
        font-size: 14px;
    }

    QMainWindow {
        background-color: #000000;
    }

    QLabel {
        color: #FFFFFF;
        font-weight: bold;
    }

    QLineEdit {
        background-color: #1A1A1A;
        color: #FFFFFF;
        border: 1px solid #444444;
        border-radius: 5px;
        padding: 6px;
    }

    QPushButton {
        background-color: #252525;
        color: white;
        border: 1px solid #555555;
        border-radius: 5px;
        padding: 7px;
    }

    QPushButton:hover {
        background-color: #444444;
    }

    QTableWidget, QTableView {
        background-color: #111111;
        color: white;
        gridline-color: #444444;
        border: 1px solid #444444;
        selection-background-color: #555555;
        selection-color: white;
    }

    QHeaderView::section {
        background-color: #222222;
        color: white;
        padding: 6px;
        border: 1px solid #444444;
    }

    QListWidget, QTextEdit, QPlainTextEdit {
        background-color: #111111;
        color: white;
        border: 1px solid #444444;
    }

    QScrollBar:vertical {
        background: #111111;
        width: 10px;
    }

    QScrollBar::handle:vertical {
        background: #555555;
        border-radius: 4px;
    }
)");


    MainWindow window;
    window.show();

    return app.exec();
}
