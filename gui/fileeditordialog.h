/* -*- C++ -*-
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

#ifndef FILEEDITORDIALOG_H
#define FILEEDITORDIALOG_H

#include <QDialog>
#include <QObject>
#include <QString>

class CodeEditor;

/**
 * @brief A dialog that opens a source file in the built-in editor.
 *
 * Used as a fallback on platforms where no external editor is available
 * (for example HarmonyOS where apps are sandboxed and cannot launch each
 * other or share file access).
 */
class FileEditorDialog : public QDialog {
    Q_OBJECT
public:
    explicit FileEditorDialog(const QString &filename, int line, const QString &message, QWidget *parent = nullptr);
    ~FileEditorDialog() override;

private:
    CodeEditor *mEditor;
};

#endif // FILEEDITORDIALOG_H
