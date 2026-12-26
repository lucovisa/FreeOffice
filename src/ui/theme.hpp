#pragma once
#include <QString>
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>
#include <QSettings>

enum class ThemeMode { Auto, Light, Dark };

inline ThemeMode currentThemeMode() {
    QSettings s("FreeOffice", "FreeOffice");
    const QString v = s.value("ui/theme", "auto").toString();
    if (v == "light") return ThemeMode::Light;
    if (v == "dark")  return ThemeMode::Dark;
    return ThemeMode::Auto;
}

inline bool systemPrefersDark() {
    // если у системы светлая палитра то светлая тема иначе темная
    return qApp->palette().color(QPalette::Window).lightness() < 128;
}

inline bool effectiveDark() {
    auto m = currentThemeMode();
    if (m == ThemeMode::Dark)  return true;
    if (m == ThemeMode::Light) return false;
    return systemPrefersDark();
}

inline QString lightStyle() {
    return R"(
        QMainWindow, QWidget { background: #fafafa; color: #1e1e1e; font-family: "Segoe UI", "Noto Sans", sans-serif; font-size: 10pt; }
        QMenuBar { background: #ffffff; color: #1e1e1e; padding: 2px; border-bottom: 1px solid #e0e0e0; }
        QMenuBar::item { padding: 6px 12px; border-radius: 3px; }
        QMenuBar::item:selected { background: #e5f1fb; }
        QMenu { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; padding: 4px; }
        QMenu::item { padding: 6px 24px 6px 12px; border-radius: 3px; }
        QMenu::item:selected { background: #e5f1fb; }
        QMenu::separator { height: 1px; background: #e0e0e0; margin: 4px 8px; }
        QTabWidget#ribbonTabs::pane { background: #f3f3f3; border: none; border-bottom: 1px solid #d0d0d0; }
        QTabWidget#ribbonTabs QTabBar::tab { background: #f3f3f3; color: #1e1e1e; padding: 6px 14px; border: 1px solid transparent; border-bottom: none; margin-right: 2px; }
        QTabWidget#ribbonTabs QTabBar::tab:selected { background: #ffffff; border: 1px solid #d0d0d0; border-bottom: none; font-weight: 600; }
        QTabWidget#ribbonTabs QTabBar::tab:hover { background: #e5f1fb; }
        QToolButton { background: transparent; color: #1e1e1e; padding: 4px 6px; border-radius: 3px; }
        QToolButton:hover { background: #e5f1fb; }
        QToolButton:pressed, QToolButton:checked { background: #cce4f7; }
        QTabWidget::pane { border: none; background: #fafafa; }
        QTabBar::tab { background: #f3f3f3; color: #1e1e1e; padding: 6px 14px; border: 1px solid #d0d0d0; border-bottom: none; margin-right: 2px; }
        QTabBar::tab:selected { background: #fafafa; font-weight: 600; }
        QTextEdit, QPlainTextEdit { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; selection-background-color: #0078d4; selection-color: #ffffff; padding: 8px; }
        QTableView { background: #ffffff; color: #1e1e1e; gridline-color: #e0e0e0; border: 1px solid #d0d0d0; }
        QHeaderView::section { background: #f3f3f3; color: #1e1e1e; border: 1px solid #d0d0d0; padding: 6px; font-weight: 600; }
        QListWidget { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; }
        QListWidget::item { padding: 8px; }
        QListWidget::item:selected { background: #e5f1fb; color: #1e1e1e; }
        QPushButton { background: #0078d4; color: #ffffff; padding: 6px 14px; border-radius: 3px; border: none; font-weight: 500; }
        QPushButton:hover { background: #106ebe; }
        QLineEdit { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; padding: 4px 6px; }
        QLineEdit:focus { border-color: #0078d4; }
        QComboBox { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; padding: 2px 6px; min-height: 22px; }
        QStatusBar { background: #f3f3f3; color: #1e1e1e; border-top: 1px solid #e0e0e0; }
        QScrollBar:vertical { background: #f3f3f3; width: 12px; }
        QScrollBar::handle:vertical { background: #c0c0c0; border-radius: 6px; }
        QScrollBar:horizontal { background: #f3f3f3; height: 12px; }
        QScrollBar::handle:horizontal { background: #c0c0c0; border-radius: 6px; }
    )";
}

inline QString darkStyle() {
    return R"(
        QMainWindow, QWidget { background: #1e1e1e; color: #d4d4d4; font-family: "Segoe UI", "Noto Sans", sans-serif; font-size: 10pt; }
        QMenuBar { background: #252526; color: #d4d4d4; padding: 2px; border-bottom: 1px solid #3c3c3c; }
        QMenuBar::item { padding: 6px 12px; border-radius: 3px; }
        QMenuBar::item:selected { background: #094771; }
        QMenu { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 4px; }
        QMenu::item { padding: 6px 24px 6px 12px; border-radius: 3px; }
        QMenu::item:selected { background: #094771; }
        QMenu::separator { height: 1px; background: #3c3c3c; margin: 4px 8px; }
        QTabWidget#ribbonTabs::pane { background: #2d2d30; border: none; border-bottom: 1px solid #3c3c3c; }
        QTabWidget#ribbonTabs QTabBar::tab { background: #252526; color: #d4d4d4; padding: 6px 14px; border: 1px solid transparent; border-bottom: none; margin-right: 2px; }
        QTabWidget#ribbonTabs QTabBar::tab:selected { background: #1e1e1e; border: 1px solid #3c3c3c; border-bottom: none; font-weight: 600; }
        QTabWidget#ribbonTabs QTabBar::tab:hover { background: #094771; }
        QToolButton { background: transparent; color: #d4d4d4; padding: 4px 6px; border-radius: 3px; }
        QToolButton:hover { background: #094771; }
        QToolButton:pressed, QToolButton:checked { background: #0e639c; }
        QTabWidget::pane { border: none; background: #1e1e1e; }
        QTabBar::tab { background: #2d2d30; color: #d4d4d4; padding: 6px 14px; border: 1px solid #3c3c3c; border-bottom: none; margin-right: 2px; }
        QTabBar::tab:selected { background: #1e1e1e; font-weight: 600; }
        QTextEdit, QPlainTextEdit { background: #1e1e1e; color: #d4d4d4; border: 1px solid #3c3c3c; selection-background-color: #264f78; selection-color: #ffffff; padding: 8px; }
        QTableView { background: #1e1e1e; color: #d4d4d4; gridline-color: #3c3c3c; border: 1px solid #3c3c3c; }
        QHeaderView::section { background: #2d2d30; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 6px; font-weight: 600; }
        QListWidget { background: #1e1e1e; color: #d4d4d4; border: 1px solid #3c3c3c; }
        QListWidget::item { padding: 8px; }
        QListWidget::item:selected { background: #094771; color: #ffffff; }
        QPushButton { background: #0078d4; color: #ffffff; padding: 6px 14px; border-radius: 3px; border: none; font-weight: 500; }
        QPushButton:hover { background: #106ebe; }
        QLineEdit { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 4px 6px; }
        QLineEdit:focus { border-color: #0078d4; }
        QComboBox { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 2px 6px; min-height: 22px; }
        QStatusBar { background: #2d2d30; color: #d4d4d4; border-top: 1px solid #3c3c3c; }
        QScrollBar:vertical { background: #1e1e1e; width: 12px; }
        QScrollBar::handle:vertical { background: #3c3c3c; border-radius: 6px; }
        QScrollBar:horizontal { background: #1e1e1e; height: 12px; }
        QScrollBar::handle:horizontal { background: #3c3c3c; border-radius: 6px; }
    )";
}

inline void applyTheme() {
    qApp->setStyle(QStyleFactory::create("Fusion"));
    qApp->setStyleSheet(effectiveDark() ? darkStyle() : lightStyle());
}