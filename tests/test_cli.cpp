// The --dry-run parameter, end to end: the real program is started with QProcess (no window), on files of a temporary
// folder. Nothing may be renamed, the new names go to the standard output, the exit codes are those of -q.
#include "ren_actions.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QTemporaryDir>

#include <cstdio>

using namespace ren;
using namespace Qt::StringLiterals;

static int failures = 0;
#define CHECK(cond)                                                     \
    do {                                                                \
        if (!(cond)) {                                                  \
            std::printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); \
            ++failures;                                                 \
        }                                                               \
    } while (0)

static void touch(const QString& p) {
    QFile f(p);
    if (f.open(QIODevice::WriteOnly)) {
        f.write("x");
    }
}

struct Result {
    int code = -1;
    QString out, err;
};

// The program, with its settings and history in the temporary folder: the user's own ones are never touched.
static Result run(const QStringList& args, const QString& home) {
    QProcess p;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
#ifndef Q_OS_WIN  // no display on the Linux CI; on Windows the deployed "windows" plugin is the only one and nothing is shown
    env.insert(u"QT_QPA_PLATFORM"_s, u"offscreen"_s);
#endif
    env.insert(u"XDG_DATA_HOME"_s, home);
    env.insert(u"XDG_CONFIG_HOME"_s, home);
    env.insert(u"APPDATA"_s, home);
    p.setProcessEnvironment(env);
    p.start(QStringLiteral(ANTREN_EXE), args);
    Result r;
    if (!p.waitForFinished(60000)) {
        p.kill();
        p.waitForFinished();
        return r;
    }
    r.code = p.exitStatus() == QProcess::NormalExit ? p.exitCode() : -2;
    r.out = QString::fromUtf8(p.readAllStandardOutput());
    r.err = QString::fromUtf8(p.readAllStandardError());
    return r;
}

static QStringList names(const QString& dir) {
    return QDir(dir).entryList(QDir::Files, QDir::Name);
}

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    QTemporaryDir tmp;
    CHECK(tmp.isValid());
    const QString home = tmp.filePath(u"home"_s);
    const QString dir = tmp.filePath(u"files"_s);
    QDir().mkpath(home);
    QDir().mkpath(dir);
    touch(dir + u"/a b.txt"_s);
    touch(dir + u"/c d.txt"_s);
    touch(dir + u"/keep.txt"_s);
    const QStringList before = names(dir);

    ActionList batch;  // replace the spaces by underscores
    auto& a = static_cast<ActionStringRepl&>(batch.add(ActionType::StringRepl));
    a.search = u" "_s;
    a.replace = u"_"_s;
    const QString arb = tmp.filePath(u"batch.arb"_s);
    CHECK(batch.save(arb));

    const QString files = QDir::toNativeSeparators(dir + u"/*"_s);
    const QString nativeArb = QDir::toNativeSeparators(arb);

    // 1. the preview: the files stay as they are, exit code 0
    Result r = run({u"--dry-run"_s, u"-b"_s, nativeArb, u"-af"_s, files}, home);
    CHECK(r.code == 0);
    CHECK(names(dir) == before);
    CHECK(r.out.contains(u"a b.txt -> a_b.txt"_s));
    CHECK(r.out.contains(u"c d.txt -> c_d.txt"_s));
    CHECK(!r.out.contains(u"keep.txt"_s));  // unchanged files are not listed
    CHECK(r.err.contains(u"2 file(s)"_s));

    // 2. -g and -x do not make it rename: --dry-run wins
    r = run({u"--dry-run"_s, u"-g"_s, u"-x"_s, u"-b"_s, nativeArb, u"-af"_s, files}, home);
    CHECK(r.code == 0);
    CHECK(names(dir) == before);

    // 3. with a filter: only the files kept are previewed
    r = run({u"--dry-run"_s, u"-b"_s, nativeArb, u"-af"_s, files, u"--filter-name"_s, u"a*"_s}, home);
    CHECK(r.code == 0);
    CHECK(names(dir) == before);
    CHECK(r.out.contains(u"a b.txt -> a_b.txt"_s));
    CHECK(!r.out.contains(u"c d.txt"_s));

    // 4. a value that is not understood: exit code 4, nothing done
    r = run({u"--dry-run"_s, u"-b"_s, nativeArb, u"-af"_s, files, u"--filter-min-size"_s, u"abc"_s}, home);
    CHECK(r.code == 4);
    CHECK(names(dir) == before);
    CHECK(r.out.isEmpty());

    // 5. --dry-run and --set-dates-from-exif cannot be used together: exit code 4
    r = run({u"--dry-run"_s, u"--set-dates-from-exif"_s, u"-af"_s, files}, home);
    CHECK(r.code == 4);
    CHECK(names(dir) == before);

    // 6. refused files (no EXIF info in a text file) are counted on stderr
    ActionList exifBatch;
    auto& ex = static_cast<ActionExif&>(exifBatch.add(ActionType::Exif));
    ex.mask = u"%ExifDateTime%%ext%"_s;
    const QString exifArb = tmp.filePath(u"exif.arb"_s);
    CHECK(exifBatch.save(exifArb));
    r = run({u"--dry-run"_s, u"-b"_s, QDir::toNativeSeparators(exifArb), u"-af"_s, files}, home);
    CHECK(r.code == 0);
    CHECK(r.out.isEmpty());
    CHECK(r.err.contains(u"0 file(s) would be renamed, 3 refused"_s));

    // 6b. what the real run would refuse: a name already used (exit code 1, the reason on stderr), an empty new name (1)
    const QString dir2 = tmp.filePath(u"files2"_s);
    QDir().mkpath(dir2);
    touch(dir2 + u"/x y.txt"_s);
    touch(dir2 + u"/xy.txt"_s);
    const QStringList before2 = names(dir2);
    ActionList noSpace;  // "x y.txt" would become "xy.txt", which is taken
    auto& ns = static_cast<ActionStringRepl&>(noSpace.add(ActionType::StringRepl));
    ns.search = u" "_s;
    ns.replace = QString();
    const QString noSpaceArb = tmp.filePath(u"nospace.arb"_s);
    CHECK(noSpace.save(noSpaceArb));
    r = run({u"--dry-run"_s, u"-b"_s, QDir::toNativeSeparators(noSpaceArb), u"-af"_s, QDir::toNativeSeparators(dir2 + u"/*"_s)},
            home);
    CHECK(r.code == 1);
    CHECK(names(dir2) == before2);
    CHECK(r.out.isEmpty());
    CHECK(r.err.contains(u"x y.txt: a file or a folder with this name already exists"_s));
    CHECK(r.err.contains(u"0 file(s) would be renamed, 1 refused"_s));
    ActionList wipe;  // the whole name (extension included) replaced by nothing
    auto& wp = static_cast<ActionStringRepl&>(wipe.add(ActionType::StringRepl));
    wp.search = u"xy.txt"_s;
    wp.replace = QString();
    wp.inclExt = true;
    const QString wipeArb = tmp.filePath(u"wipe.arb"_s);
    CHECK(wipe.save(wipeArb));
    r = run({u"--dry-run"_s, u"-b"_s, QDir::toNativeSeparators(wipeArb), u"-af"_s, QDir::toNativeSeparators(dir2 + u"/*"_s)},
            home);
    CHECK(r.code == 1);
    CHECK(names(dir2) == before2);
    CHECK(r.err.contains(u"xy.txt: the new name would be empty"_s));

    // 7. no file at all: exit code 2
    r = run({u"--dry-run"_s, u"-b"_s, nativeArb}, home);
    CHECK(r.code == 2);

    // 7b. a single file path passed without -af (e.g. dropped onto the executable) is accepted
    r = run({u"--dry-run"_s, u"-b"_s, nativeArb, QDir::toNativeSeparators(dir + u"/a b.txt"_s)}, home);
    CHECK(r.code == 0);
    CHECK(r.out.contains(u"a b.txt -> a_b.txt"_s));
    CHECK(!r.out.contains(u"c d.txt"_s));

    // 8. without --dry-run the same line really renames (the control: the test would pass even if nothing worked)
    r = run({u"-q"_s, u"-b"_s, nativeArb, u"-af"_s, files}, home);
    CHECK(r.code == 0);
    CHECK(names(dir) == QStringList({u"a_b.txt"_s, u"c_d.txt"_s, u"keep.txt"_s}));

    std::printf(failures ? "%d FAILED\n" : "all CLI checks passed\n", failures);
    return failures ? 1 : 0;
}
