/*
 * SPDX-FileCopyrightText: (C) 2020 Carl Schwan <carl@carlschwan.eu>
 *
 * SPDX-LicenseRef: GPL-3.0-or-later
 */
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickStyle>
#include <QIcon>

#ifdef Q_OS_WASM
#include <emscripten/val.h>
#endif

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Samegame"));
    app.setApplicationVersion(QStringLiteral("1.0"));
    app.setOrganizationName(QStringLiteral("KDE"));

#ifdef Q_OS_ANDROID
    QQuickStyle::setStyle(QStringLiteral("Material"));
#endif

    app.setWindowIcon(QIcon(QStringLiteral(":/contents/ui/shared/pics/star.png")));

    QQmlApplicationEngine engine;

    // Where the sound files live. Qt's WebAssembly media player hands the URL
    // to an HTML <audio> element, which cannot read qrc:, so the web build
    // ships the sounds next to the page and plays them over HTTP.
#ifdef Q_OS_WASM
    const QUrl page(QString::fromStdString(
        emscripten::val::global("location")["href"].as<std::string>()));
    const QString soundBase = page.resolved(QUrl(QStringLiteral("sounds/"))).toString();
#else
    const QString soundBase = QStringLiteral("qrc:/contents/ui/sounds/");
#endif
    engine.rootContext()->setContextProperty(QStringLiteral("soundBase"), soundBase);

    engine.load(QUrl(QStringLiteral("qrc:/contents/ui/samegame.qml")));

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}
