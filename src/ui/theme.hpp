#pragma once
#include <QString>
#include <QApplication>
#include <QPalette>
#include <QStyleFactory>
#include <QSettings>
#include <QProcess>

enum class ThemeMode { Auto, Light, Dark };

inline ThemeMode currentThemeMode() {
    QSettings s("FreeOffice", "FreeOffice");
    const QString v = s.value("ui/theme", "auto").toString();
    if (v == "light") return ThemeMode::Light;
    if (v == "dark")  return ThemeMode::Dark;
    return ThemeMode::Auto;
}

inline bool systemPrefersDark() {
    // gnome
    QProcess g;
    g.start("gsettings", {"get", "org.gnome.desktop.interface", "color-scheme"});
    g.waitForFinished(300);
    const QString gs = QString::fromUtf8(g.readAllStandardOutput());
    if (gs.contains("prefer-dark")) return true;
    if (gs.contains("prefer-light")) return false;

    // kde plasma 6
    QProcess k6;
    k6.start("kreadconfig6", {"--file", "kdeglobals", "--group", "General", "--key", "ColorScheme"});
    k6.waitForFinished(300);
    const QString ks6 = QString::fromUtf8(k6.readAllStandardOutput()).toLower();
    if (!ks6.isEmpty()) {
        if (ks6.contains("dark")) return true;
        if (ks6.contains("light") || ks6.contains("breeze") || ks6.contains("default")) return false;
    }

    // kde plasma 5
    QProcess k5;
    k5.start("kreadconfig5", {"--file", "kdeglobals", "--group", "General", "--key", "ColorScheme"});
    k5.waitForFinished(300);
    const QString ks5 = QString::fromUtf8(k5.readAllStandardOutput()).toLower();
    if (!ks5.isEmpty()) {
        if (ks5.contains("dark")) return true;
        if (ks5.contains("light") || ks5.contains("breeze") || ks5.contains("default")) return false;
    }

    // переменные окружения
    const QString desktop = qEnvironmentVariable("XDG_CURRENT_DESKTOP").toLower();
    if (!desktop.isEmpty()) {
        // по палитре всё равно решим в конце
    }

    // финальный fallback по палитре окна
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
        QComboBox { background: #ffffff; color: #1e1e1e; border: 1px solid #d0d0d0; padding: 2px 6px; min-height: 22px; }
        QStatusBar { background: #f3f3f3; color: #1e1e1e; border-top: 1px solid #e0e0e0; }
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
        QMenu::item::selected { background: #094771; }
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
        QComboBox { background: #252526; color: #d4d4d4; border: 1px solid #3c3c3c; padding: 2px 6px; min-height: 22px; }
        QStatusBar { background: #2d2d30; color: #d4d4d4; border-top: 1px solid #3c3c3c; }
    )";
}

inline void applyTheme() {
    qApp->setStyle(QStyleFactory::create("Fusion"));
    qApp->setStyleSheet(effectiveDark() ? darkStyle() : lightStyle());
}