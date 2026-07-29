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

#include "translationhandler.h"

#include "config.h"
#include "common.h"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QMessageBox>
#include <QTranslator>
#include <QtGlobal>


// Provide own translations for standard buttons. This (garbage) code is needed to enforce them to appear in .ts files even after "lupdate gui.pro"
UNUSED static void unused()
{
    Q_UNUSED(QT_TRANSLATE_NOOP("QPlatformTheme", "OK"))
    Q_UNUSED(QT_TRANSLATE_NOOP("QPlatformTheme", "Cancel"))
    Q_UNUSED(QT_TRANSLATE_NOOP("QPlatformTheme", "Close"))
    Q_UNUSED(QT_TRANSLATE_NOOP("QPlatformTheme", "Save"))
}

TranslationHandler::TranslationHandler(QObject *parent) :
    QObject(parent),
    mCurrentLanguage("en")
{
    // Add our available languages
    // Keep this list sorted
    addTranslation("Chinese (Simplified)", "cppcheck_zh_CN");
    addTranslation("Chinese (Traditional)", "cppcheck_zh_TW");
    addTranslation("Dutch", "cppcheck_nl");
    addTranslation("English", "cppcheck_en");
    addTranslation("Finnish", "cppcheck_fi");
    addTranslation("French", "cppcheck_fr");
    addTranslation("German", "cppcheck_de");
    addTranslation("Italian", "cppcheck_it");
    addTranslation("Japanese", "cppcheck_ja");
    addTranslation("Georgian", "cppcheck_ka");
    addTranslation("Korean", "cppcheck_ko");
    addTranslation("Russian", "cppcheck_ru");
    addTranslation("Serbian", "cppcheck_sr");
    addTranslation("Spanish", "cppcheck_es");
    addTranslation("Swedish", "cppcheck_sv");
}

bool TranslationHandler::setLanguage(const QString &code)
{
    //If English is the language. Code can be e.g. en_US
    if (code.indexOf("en") == 0) {
        //Just remove all extra translators
        if (mTranslator) {
            qApp->removeTranslator(mTranslator);
            delete mTranslator;
            mTranslator = nullptr;
        }

        mCurrentLanguage = code;
        return true;
    }

    //Make sure the translator is otherwise valid
    const int index = getLanguageIndexByCode(code);
    if (index == -1)
        return false;

    // Make sure there is a translator
    if (!mTranslator)
        mTranslator = new QTranslator(this);

    //Load the new language from Qt resources first, then try filesystem
    const QString baseName = mTranslations[index].mFilename;
    if (mTranslator->load(":/translations/" + baseName + ".qm"))
        ;
    else if (mTranslator->load(":/lang/" + baseName + ".qm"))
        ;
    else if (mTranslator->load(":/" + baseName + ".qm"))
        ;
    else {
        const QString appPath = QFileInfo(QCoreApplication::applicationFilePath()).canonicalPath();
        QString datadir = getDataDir();
        QString translationFile;
        if (QFile::exists(datadir + "/lang/" + baseName + ".qm"))
            translationFile = datadir + "/lang/" + baseName + ".qm";
        else if (QFile::exists(datadir + "/" + baseName + ".qm"))
            translationFile = datadir + "/" + baseName + ".qm";
        else
            translationFile = appPath + "/" + baseName + ".qm";

        if (!mTranslator->load(translationFile)) {
            qWarning("Failed to load translation: %s", qPrintable(translationFile));
            return false;
        }
    }

    qApp->installTranslator(mTranslator);
    mCurrentLanguage = code;
    return true;
}

const QString& TranslationHandler::getCurrentLanguage() const
{
    return mCurrentLanguage;
}

QString TranslationHandler::suggestLanguage() const
{
    //Get language from system locale's name ie sv_SE or zh_CN
    QString language = QLocale::system().name();
    //qDebug()<<"Your language is"<<language;

    //And see if we can find it from our list of language files
    const int index = getLanguageIndexByCode(language);

    //If nothing found, return English
    if (index < 0) {
        return "en";
    }

    return language;
}

void TranslationHandler::addTranslation(const char *name, const char *filename)
{
    TranslationInfo info;
    info.mName = name;
    info.mFilename = filename;
    const int codeLength = QString(filename).length() - QString(filename).indexOf('_') - 1;
    info.mCode = QString(filename).right(codeLength);
    mTranslations.append(info);
}

int TranslationHandler::getLanguageIndexByCode(const QString &code) const
{
    int index = -1;
    for (int i = 0; i < mTranslations.size(); i++) {
        if (mTranslations[i].mCode == code || mTranslations[i].mCode == code.left(2)) {
            index = i;
            break;
        }
    }
    return index;
}
