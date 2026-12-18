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

    // Where the sound files live. Qt's WebAssembly media player only plays
    // audio it can open as a local file (it reads it with QFile into a blob
    // URL) and does not understand qrc: URLs, so in the browser point it at
    // the resources through a file: URL with a ":/" resource path. The web
    // build embeds MP3 copies, because browsers refuse the audio/vorbis type
    // that Qt gives .ogg files (see src/CMakeLists.txt).
#ifdef Q_OS_WASM
    const QString soundBase = QUrl::fromLocalFile(QStringLiteral(":/web-sounds/")).toString();
    const QString soundExt = QStringLiteral(".mp3");
#else
    const QString soundBase = QStringLiteral("qrc:/contents/ui/sounds/");
    const QString soundExt = QStringLiteral(".ogg");
#endif
    engine.rootContext()->setContextProperty(QStringLiteral("soundBase"), soundBase);
    engine.rootContext()->setContextProperty(QStringLiteral("soundExt"), soundExt);

    engine.load(QUrl(QStringLiteral("qrc:/contents/ui/samegame.qml")));

    if (engine.rootObjects().isEmpty()) {
        return -1;
    }

    return app.exec();
}
