/*
 * Cppcheck - A tool for static C/C++ code analysis
 * Copyright (C) 2007-2024 Cppcheck team.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "cppcheck.h"
#include "common.h"
#include "mainwindow.h"
#include "erroritem.h" // IWYU pragma: keep
#include "translationhandler.h"

#ifdef _WIN32
#include "aboutdialog.h"

#include <QMessageBox>
#else
#include <iostream>
#endif
#include <algorithm>
#include <string>

#include <QApplication>
#include <QCoreApplication>
#include <QIcon>
#include <QSettings>
#include <QString>
#include <QStringList>
#include <QVariant>


static void ShowUsage();
static void ShowVersion();
static bool CheckArgs(const QStringList &args);

int main(int argc, char *argv[])
{

#if (QT_VERSION >= QT_VERSION_CHECK(5, 6, 0)) && (QT_VERSION < QT_VERSION_CHECK(6, 0, 0))
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication app(argc, argv);

    QCoreApplication::setOrganizationName("Cppcheck");
    QCoreApplication::setApplicationName("Cppcheck-GUI");

    app.setStyleSheet(R"(
        QWidget {
            background-color: #f0f0f0;
            color: #1a1a1a;
            font-family: 'Segoe UI', 'Arial', sans-serif;
        }
        QDialog, QMainWindow {
            background-color: #f0f0f0;
        }
        QGroupBox {
            border: 1px solid #b0b0b0;
            border-radius: 4px;
            margin-top: 6px;
            padding-top: 10px;
            font-weight: bold;
            background-color: #f0f0f0;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            padding: 0 4px;
            background-color: #f0f0f0;
            color: #1a1a1a;
        }
        QPushButton {
            background-color: #e0e0e0;
            border: 1px solid #a0a0a0;
            border-radius: 3px;
            padding: 4px 12px;
            min-height: 20px;
            color: #1a1a1a;
        }
        QPushButton:hover {
            background-color: #d0d0d0;
            border-color: #808080;
        }
        QPushButton:pressed {
            background-color: #c0c0c0;
            border-color: #606060;
        }
        QPushButton:disabled {
            background-color: #e8e8e8;
            color: #a0a0a0;
            border-color: #c0c0c0;
        }
        QDialogButtonBox QPushButton {
            min-width: 70px;
        }
        QComboBox {
            background-color: #ffffff;
            border: 1px solid #a0a0a0;
            border-radius: 3px;
            padding: 3px 6px;
            min-height: 20px;
            color: #1a1a1a;
        }
        QComboBox:hover {
            border-color: #808080;
        }
        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: top right;
            width: 20px;
            border-left: 1px solid #a0a0a0;
            background-color: #e0e0e0;
        }
        QComboBox::down-arrow {
            width: 10px;
            height: 10px;
        }
        QComboBox QAbstractItemView {
            background-color: #ffffff;
            border: 1px solid #a0a0a0;
            selection-background-color: #0078d4;
            selection-color: #ffffff;
            color: #1a1a1a;
        }
        QLineEdit, QSpinBox {
            background-color: #ffffff;
            border: 1px solid #a0a0a0;
            border-radius: 3px;
            padding: 3px 6px;
            min-height: 20px;
            color: #1a1a1a;
        }
        QLineEdit:focus, QSpinBox:focus {
            border-color: #0078d4;
        }
        QSpinBox::up-button, QSpinBox::down-button {
            subcontrol-origin: border;
            border: 1px solid #a0a0a0;
            background-color: #e0e0e0;
            width: 16px;
        }
        QSpinBox::up-button {
            subcontrol-position: top right;
            border-bottom: none;
        }
        QSpinBox::down-button {
            subcontrol-position: bottom right;
        }
        QCheckBox, QRadioButton {
            spacing: 6px;
            color: #1a1a1a;
            background-color: transparent;
        }
        QCheckBox::indicator {
            width: 14px;
            height: 14px;
            border: 1px solid #a0a0a0;
            border-radius: 2px;
            background-color: #ffffff;
        }
        QCheckBox::indicator:checked {
            background-color: #0078d4;
            border-color: #0078d4;
        }
        QCheckBox::indicator:hover {
            border-color: #808080;
        }
        QRadioButton::indicator {
            width: 14px;
            height: 14px;
            border: 1px solid #a0a0a0;
            border-radius: 8px;
            background-color: #ffffff;
        }
        QRadioButton::indicator:checked {
            background-color: #0078d4;
            border-color: #0078d4;
        }
        QRadioButton::indicator:hover {
            border-color: #808080;
        }
        QTabWidget::pane {
            border: 1px solid #b0b0b0;
            border-top: none;
            background-color: #f5f5f5;
        }
        QTabBar::tab {
            background-color: #e0e0e0;
            border: 1px solid #b0b0b0;
            border-bottom: none;
            padding: 5px 12px;
            margin-right: 2px;
            border-top-left-radius: 4px;
            border-top-right-radius: 4px;
            color: #1a1a1a;
            outline: none;
        }
        QTabBar::tab:selected {
            background-color: #f5f5f5;
            border-bottom-color: #f5f5f5;
            outline: none;
        }
        QTabBar::tab:hover:!selected {
            background-color: #d0d0d0;
        }
        QTabBar::tab:focus {
            outline: none;
        }
        QListWidget, QTreeWidget {
            background-color: #ffffff;
            border: 1px solid #b0b0b0;
            border-radius: 3px;
            color: #1a1a1a;
            outline: none;
        }
        QListWidget::item, QTreeWidget::item {
            padding: 3px 6px;
        }
        QListWidget::item:selected, QTreeWidget::item:selected {
            background-color: #0078d4;
            color: #ffffff;
        }
        QListWidget::item:hover:!selected, QTreeWidget::item:hover:!selected {
            background-color: #e0e0e0;
        }
        QToolTip {
            background-color: #ffffcc;
            border: 1px solid #a0a0a0;
            color: #1a1a1a;
            padding: 4px;
        }
        QLabel {
            background-color: transparent;
            color: #1a1a1a;
        }
        QSpinBox::disabled, QLineEdit:disabled, QComboBox:disabled {
            background-color: #e8e8e8;
            color: #a0a0a0;
        }
    )");

    auto* settings = new QSettings("Cppcheck", "Cppcheck-GUI", &app);

    // Set data dir..
    const QStringList args = QApplication::arguments();
    auto it = std::find_if(args.cbegin(), args.cend(), [](const QString& arg) {
        return arg.startsWith("--data-dir=");
    });
    if (it != args.end()) {
        settings->setValue("DATADIR", it->mid(11));
        return 0;
    }

    auto* th = new TranslationHandler(&app);
    th->setLanguage(settings->value(SETTINGS_LANGUAGE, th->suggestLanguage()).toString());

    if (!CheckArgs(QApplication::arguments()))
        return 0;

    QApplication::setWindowIcon(QIcon(":cppcheck-gui.png"));

    // Register this metatype that is used to transfer error info
    qRegisterMetaType<ErrorItem>("ErrorItem");

    MainWindow window(th, settings);
    window.show();
    return QApplication::exec();
}

// Check only arguments needing action before GUI is shown.
// Rest of the arguments are handled in MainWindow::HandleCLIParams()
static bool CheckArgs(const QStringList &args)
{
    if (args.contains("-h") || args.contains("--help")) {
        ShowUsage();
        return false;
    }
    if (args.contains("-v") || args.contains("--version")) {
        ShowVersion();
        return false;
    }
    return true;
}

static void ShowUsage()
{
    QString helpMessage = MainWindow::tr(
        "Cppcheck GUI.\n\n"
        "Syntax:\n"
        "    cppcheck-gui [OPTIONS] [files or paths]\n\n"
        "Options:\n"
        "    -h, --help              Print this help\n"
        "    -p <file>               Open given project file and start checking it\n"
        "    -l <file>               Open given results xml file\n"
        "    -d <directory>          Specify the directory that was checked to generate the results xml specified with -l\n"
        "    -v, --version           Show program version\n"
        "    --data-dir=<directory>  This option is for installation scripts so they can configure the directory where\n"
        "                            datafiles are located (translations, cfg). The GUI is not started when this option\n"
        "                            is used.");
#if defined(_WIN32)
    QMessageBox msgBox(QMessageBox::Information,
                       MainWindow::tr("Cppcheck GUI - Command line parameters"),
                       helpMessage,
                       QMessageBox::Ok
                       );
    (void)msgBox.exec();
#else
    std::cout << helpMessage.toStdString() << std::endl;
#endif
}

static void ShowVersion()
{
#if defined(_WIN32)
    AboutDialog *dlg = new AboutDialog(CppCheck::version(), CppCheck::extraVersion(), 0);
    dlg->exec();
    delete dlg;
#else
    std::string versionMessage("Cppcheck ");
    versionMessage += CppCheck::version();
    const char * extraVersion = CppCheck::extraVersion();
    if (*extraVersion != 0)
        versionMessage += std::string(" (") + extraVersion + ")";

    std::cout << versionMessage << std::endl;
#endif
}
