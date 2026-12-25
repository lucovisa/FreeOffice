#pragma once
#include <QString>

// единая тёмная тема для всего приложения
inline QString freeOfficeStyle() {
    return R"(
        QMainWindow, QWidget { background: #1e1e1e; color: #d4d4d4; }
        QMenuBar { background: #252526; color: #d4d4d4; }
        QMenuBar::item:selected { background: #094771; }
        QMenu { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; }
        QMenu::item:selected { background: #094771; }
        QToolBar { background: #252526; border: none; spacing: 4px; padding: 4px; }
        QToolButton { background: transparent; color: #d4d4d4; padding: 6px; border-radius: 4px; }
        QToolButton:hover { background: #094771; }
        QToolButton:pressed { background: #0e639c; }
        QTabWidget::pane { border: 1px solid #3c3c3c; background: #1e1e1e; }
        QTabBar::tab { background: #2d2d2d; color: #d4d4d4; padding: 6px 12px; border: 1px solid #3c3c3c; }
        QTabBar::tab:selected { background: #1e1e1e; }
        QTabBar::tab:hover { background: #094771; }
        QTextEdit, QPlainTextEdit { background: #1e1e1e; color: #d4d4d4; border: 1px solid #3c3c3c; selection-background-color: #264f78; font-family: "Fira Code", "JetBrains Mono", monospace; font-size: 13px; }
        QTableView { background: #1e1e1e; color: #d4d4d4; gridline-color: #3c3c3c; border: 1px solid #3c3c3c; }
        QHeaderView::section { background: #2d2d2d; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 4px; }
        QListWidget { background: #1e1e1e; color: #d4d4d4; border: 1px solid #3c3c3c; }
        QPushButton { background: #094771; color: #fff; padding: 6px 14px; border-radius: 4px; border: none; }
        QPushButton:hover { background: #0e639c; }
        QLineEdit { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 4px; border-radius: 4px; }
        QStatusBar { background: #007acc; color: #fff; }
        QScrollBar:vertical { background: #1e1e1e; width: 12px; }
        QScrollBar::handle:vertical { background: #3c3c3c; border-radius: 6px; }
        QScrollBar::handle:vertical:hover { background: #094771; }
    )";
}