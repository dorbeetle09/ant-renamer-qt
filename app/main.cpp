#ifdef ANTREN_DEVAIDS
#include "devaids.h"
#endif
#include "appsettings.h"
#include "dialogs.h"
#include "icons.h"
#include "lngtranslator.h"
#include "mainwindow.h"
#include "shellmenu.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QIcon>
#include <QLocalServer>
#include <QLocalSocket>
#include <QLockFile>
#include <QMessageBox>
#include <QThread>

#include <algorithm>
#include <cstdio>

namespace {

QString serverName() {
    return QStringLiteral("AntRenamerQt-shell-") + qEnvironmentVariable("USERNAME", QStringLiteral("user"));
}

// Hands paths to the instance that owns the lock. Explorer starts one process per selected item, so the first may still
// be starting: retry for a while.
bool forwardToRunningInstance(const QStringList& paths, int timeoutMs) {
    QElapsedTimer t;
    t.start();
    do {
        QLocalSocket s;
        s.connectToServer(serverName());
        if (s.waitForConnected(300)) {
            s.write(paths.join(u'\n').toUtf8());
            s.flush();
            s.waitForBytesWritten(2000);
            s.disconnectFromServer();
            return true;
        }
        QThread::msleep(150);
    } while (t.elapsed() < timeoutMs);
    return false;
}

}  // namespace

int main(int argc, char** argv) {
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Ant Renamer Qt"));
    app.setOrganizationName(QStringLiteral("AntRenamerQt"));
    // Wayland: the dock matches this id with a .desktop file (FLATPAK_ID in a Flatpak, else antrenamer-qt).
    app.setDesktopFileName(qEnvironmentVariable("FLATPAK_ID", QStringLiteral("antrenamer-qt")));
    app.setApplicationVersion(QStringLiteral(AR_APP_VERSION));
    app.setWindowIcon(QIcon(QStringLiteral(":/renamer.ico")));

    // Explorer context menu: `--shell <path>` adds the path to the window that is already open.
    const QStringList args = QCoreApplication::arguments().mid(1);
    // Portable mode keeps the lock in the program folder too (the system temp folder otherwise, or if that folder is read-only).
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString lockDir = isPortable() && QFileInfo(appDir).isWritable() ? appDir : QDir::tempPath();
    QLockFile lock(QDir(lockDir).filePath(QStringLiteral("AntRenamerQt-instance.lock")));
    // no window: neither the instance lock nor the Explorer server
    const bool silent = args.contains(QStringLiteral("-q")) || args.contains(QStringLiteral("--dry-run"));
    const bool primary = !silent && lock.tryLock(0);
    if (const int shellAt = int(args.indexOf(QStringLiteral("--shell"))); shellAt >= 0 && !primary) {
        if (forwardToRunningInstance(args.mid(shellAt + 1), 10000)) {
            return 0;
        }
    }

    QFont base = app.font();
    base.setPointSize(8);
    app.setFont(base);

    auto* lng = new LngTranslator;
    if (lng->loadLanguage(languageDir(), defaultLanguage())) {
        app.installTranslator(lng);
        setLngTranslator(lng);
    } else {
        delete lng;
    }

    // Scripting helpers (installers, tests): register / remove the Explorer menu entry and leave.
    if (args.contains(QStringLiteral("--install-shell")) || args.contains(QStringLiteral("--remove-shell"))) {
        const bool on = args.contains(QStringLiteral("--install-shell"));
        return setShellMenu(on, QCoreApplication::translate("Ren", "Add to Ant Renamer Qt")) ? 0 : 1;
    }

    // Only paths, no switch (a file dropped on the program or its shortcut, "Open with", `Exec=antrenamer-qt %F`): they
    // go to the window that is already open, like `--shell`, instead of being refused.
    const bool onlyPaths =
        !args.isEmpty() && std::none_of(args.cbegin(), args.cend(), [](const QString& a) { return a.startsWith(u'-'); });
    if (!silent && !primary && onlyPaths && forwardToRunningInstance(args, 5000)) {
        return 0;
    }

    // One window at a time: two of them would overwrite each other's undo history and settings. `--shell` and `-q`
    // are out of the rule. An unattended run (-g or -x) must not wait for a click: message on stderr, exit code 3.
    if (!silent && !primary && !args.contains(QStringLiteral("--shell"))) {
        const QString msg =
            QCoreApplication::translate("Ren", "Ant Renamer Qt is already running: only one instance can be open at a time.");
        if (args.contains(QStringLiteral("-g")) || args.contains(QStringLiteral("-x"))) {
            fprintf(stderr, "%s\n", qPrintable(msg));
            return 3;
        }
        QMessageBox::information(nullptr, QStringLiteral("Ant Renamer Qt"), msg);
        return 0;
    }

    // The font of the options before the window exists: a window made with the default font hands it to its children (toolbars,
    // tabs, lists), which then ignore the font chosen in the options until the theme is switched.
    appOptions().load();
    appOptions().applyFont();
    MainWindow w;
    QLocalServer server;
    if (primary) {
        QLocalServer::removeServer(serverName());
        server.listen(serverName());
        QObject::connect(&server, &QLocalServer::newConnection, &w, [&server, &w] {
            while (QLocalSocket* s = server.nextPendingConnection()) {
                QObject::connect(s, &QLocalSocket::readyRead, s,
                                 [s] { s->setProperty("buf", s->property("buf").toByteArray() + s->readAll()); });
                QObject::connect(s, &QLocalSocket::disconnected, &w, [s, &w] {
                    const QByteArray data = s->property("buf").toByteArray() + s->readAll();
                    s->deleteLater();
                    w.addShellPaths(QString::fromUtf8(data).split(u'\n', Qt::SkipEmptyParts));
                });
            }
        });
    }
    if (!silent) {
        w.show();
    }
    w.processCommandLine(args);
#ifdef ANTREN_DEVAIDS
    if (!silent) {
        runDeveloperAids(w, app);
    }
#endif
    return app.exec();
}
