#include <QApplication>
#include <QCommandLineParser>
#include <QIcon>
#include <QLocale>
#include <QMessageBox>
#include <QSettings>
#include <cstdio>
#include "mainwindow.h"
#include "apppaths.h"
#include "cli.h"
#include "i18n.h"

#ifndef CHROMAZ_VERSION
#define CHROMAZ_VERSION "1.0.0"
#endif

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QCoreApplication::setApplicationName("ChromaZ");
    QCoreApplication::setApplicationVersion(CHROMAZ_VERSION);
    QApplication::setWindowIcon(QIcon(QStringLiteral(":/chromaz.png")));   // окно и панель задач

    QCommandLineParser parser;
    Cli::setupParser(parser);
    if (!parser.parse(a.arguments())) {
        const QString msg = parser.errorText() + "\n\n" + Cli::helpText();
        std::fputs(msg.toLocal8Bit().constData(), stderr);
#ifdef Q_OS_WIN   // у GUI-приложения Windows нет консоли
        QMessageBox::critical(nullptr, "ChromaZ", msg);
#endif
        return 2;
    }
    if (parser.isSet("help") || parser.isSet("version")) {
        const QString text = parser.isSet("help") ? Cli::helpText()
                                                  : QString("ChromaZ %1\n").arg(CHROMAZ_VERSION);
        std::fputs(text.toLocal8Bit().constData(), stdout);
#ifdef Q_OS_WIN
        QMessageBox::information(nullptr, "ChromaZ", text);
#endif
        return 0;
    }

    // Перевод интерфейса — до создания окна. В пакетном режиме (--quit) вывод для скриптов остаётся
    // английским: ставятся только английские формы множественного числа.
    if (!parser.isSet("quit")) {
        const QString setting = AppPaths::settings()->value(I18n::kSettingKey, QStringLiteral("auto")).toString();
        I18n::install(a, I18n::chooseLanguage(setting, QLocale::system().uiLanguages(), I18n::availableLanguages()));
    } else {
        I18n::install(a, QStringLiteral("en"));
    }

    MainWindow w;
    w.show();
    if (parser.positionalArguments().isEmpty() && parser.optionNames().isEmpty())
        w.maybeRestoreAutosave();
    else
        w.applyCommandLine(parser);
    return a.exec();
}
