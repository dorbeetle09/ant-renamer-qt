// Round trip of the action editor: an action loaded into the controls (ActionPanel::setFromAction, used to edit
// an action of the plan) and read back (ActionPanel::makeAction) must be identical, for every action type.
//
// Every attribute the action saves is changed to a different value before the round trip, so a field added to
// an action (or a new action type) that has no bind() in ActionPanel::buildPages makes this test fail.
#include "actionpanel.h"
#include "lngtranslator.h"
#include "ren_actions.h"

#include <QApplication>
#include <QComboBox>
#include <QPushButton>
#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QXmlStreamWriter>

#include <cstdio>

using namespace Qt::StringLiterals;
using namespace ren;

static QString serialize(const Action& a) {
    QByteArray b;
    QXmlStreamWriter w(&b);
    a.save(w);
    return QString::fromUtf8(b);
}

// Another valid value for every attribute of the saved action (the root element is left alone).
static QString mutated(const QString& xml) {
    static const QRegularExpression attr(u" ([A-Za-z]+)=\"([^\"]*)\""_s);
    const qsizetype from = xml.indexOf(u"<Batch>"_s);
    QString out = xml.left(from), tail = xml.mid(from);
    qsizetype last = 0;
    QString res;
    for (auto it = attr.globalMatch(tail); it.hasNext();) {
        const auto m = it.next();
        const QString name = m.captured(1), v = m.captured(2);
        QString nv;
        if (name == u"WhichDate") {
            nv = u"0"_s;  // only 0 or 1 exist
        } else if (v == u"True" || v == u"False") {
            nv = v == u"True" ? u"False"_s : u"True"_s;
        } else if (v == u"0") {
            nv = u"1"_s;
        } else if (!v.isEmpty() && v.at(0).isDigit()) {
            nv = QString::number(v.toInt() + 1);  // stays above the minimum of 1
        } else {
            nv = v + u"x"_s;
        }
        res += tail.mid(last, m.capturedStart(2) - last) + nv;
        last = m.capturedEnd(2);
    }
    return out + res + tail.mid(last);
}

// Language files: the loader must cope with what editors and translators do to them.
static int lngChecks() {
    int bad = 0;
    auto expect = [&bad](const QString& got, const QString& want, const char* what) {
        if (got != want) {
            std::fprintf(stderr, "FAIL language loader, %s:\n  got : %s\n  want: %s\n", what, qPrintable(got), qPrintable(want));
            ++bad;
        }
    };
    QTemporaryDir dir;
    auto write = [&](const QString& name, const QByteArray& data) {
        QFile f(dir.filePath(name));
        if (f.open(QIODevice::WriteOnly)) {
            f.write(data);
        }
    };
    const QByteArray head = "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<Application><MainForm>\n";
    const QByteArray tail = "</MainForm></Application>\n";
    write(u"English.lng"_s,
          head +
              "<ActionGo Caption=\"Go\" Hint=\"Go|Start\"/>\n<Pos Caption=\" at position %s\"/>\n<Plain Caption=\"Plain\"/>\n" +
              tail);
    auto tr = [](const LngTranslator& l, const char* s) { return l.translate("Ren", s); };

    // a UTF-8 BOM (Notepad and friends add one) must not make the file unreadable
    write(u"Bom.lng"_s, QByteArray("\xEF\xBB\xBF") + head +
                            "<ActionGo Caption=\"D\xC3\xA9marrer\" Hint=\"D\xC3\xA9marrer|Lancer\"/>\n<Pos Caption=\"\xC3\xA0 la "
                            "position %s\"/>\n<Plain Caption=\"Simple\"/>\n" +
                            tail);
    LngTranslator bom;
    expect(bom.loadLanguage(dir.path(), u"Bom"_s) ? u"loaded"_s : u"not loaded"_s, u"loaded"_s, "BOM file loads");
    expect(tr(bom, "Go"), u"D\u00e9marrer"_s, "BOM file: caption");
    expect(tr(bom, "Start"), u"Lancer"_s, "BOM file: second half of a hint");
    // the English text decides about the spaces glued around a piece of text
    expect(tr(bom, " at position %1"), u" \u00e0 la position %1"_s, "leading space kept, %s becomes %1");

    // declared UTF-8 but written in windows-1252: read as windows-1252 instead of showing replacement characters
    write(u"Latin.lng"_s, head + "<ActionGo Caption=\"D\xE9marrer\"/>\n" + tail);
    LngTranslator latin;
    latin.loadLanguage(dir.path(), u"Latin"_s);
    expect(tr(latin, "Go"), u"D\u00e9marrer"_s, "invalid UTF-8 falls back to windows-1252");

    // a damaged file (entity without its semicolon) still gives what was read before the damage
    write(u"Broken.lng"_s,
          head + "<Plain Caption=\"Simple\"/>\n<ActionGo Caption=\"Lancer &#34\"/>\n<Pos Caption=\"x\"/>\n" + tail);
    LngTranslator broken;
    broken.loadLanguage(dir.path(), u"Broken"_s);
    expect(tr(broken, "Plain"), u"Simple"_s, "damaged file: text before the error is kept");

    // the texts added by Ant Renamer Qt live in the real language files (section QtPort), not in the code
    LngTranslator fr;
    fr.loadLanguage(QStringLiteral(LNG_SOURCE_DIR), u"French"_s);
    expect(tr(fr, "Settings storage"), u"Stockage des réglages"_s, "real French.lng: added text");
    expect(tr(fr, "Modification of action %1"), u"Modification de l'action %1"_s, "real French.lng: placeholder");
    expect(tr(fr, "Web site address: "), u"Adresse du site web : "_s, "real French.lng: trailing space");
    expect(tr(fr, "Light / dark"), u"Clair / sombre"_s, "real French.lng: theme button");
    expect(tr(fr, "Could not read %1"), u"Impossible de lire %1"_s, "real French.lng: message of the batch files");
    expect(tr(fr, "Invalid regular expression: %1"), u"Expression régulière non valide : %1"_s, "real French.lng: regular expression error");
    expect(tr(fr, "Reverted"), u"Rétabli"_s, "real French.lng: log column");

    // locale -> language mapping: Traditional vs Simplified Chinese (Simplified sorts first alphabetically)
    const QStringList stems = {u"Chinese (Simplified)"_s, u"Chinese (Traditional)"_s, u"English"_s, u"French"_s};
    expect(languageForLocale(QLocale(u"zh_TW"_s), stems), u"Chinese (Traditional)"_s, "zh_TW -> Traditional");
    expect(languageForLocale(QLocale(u"zh_HK"_s), stems), u"Chinese (Traditional)"_s, "zh_HK -> Traditional");
    expect(languageForLocale(QLocale(u"zh_MO"_s), stems), u"Chinese (Traditional)"_s, "zh_MO -> Traditional");
    expect(languageForLocale(QLocale(u"zh_Hant"_s), stems), u"Chinese (Traditional)"_s, "zh_Hant -> Traditional");
    expect(languageForLocale(QLocale(u"zh_CN"_s), stems), u"Chinese (Simplified)"_s, "zh_CN -> Simplified");
    expect(languageForLocale(QLocale(u"zh_SG"_s), stems), u"Chinese (Simplified)"_s, "zh_SG -> Simplified");
    expect(languageForLocale(QLocale(u"zh_Hans"_s), stems), u"Chinese (Simplified)"_s, "zh_Hans -> Simplified");
    expect(languageForLocale(QLocale(u"zh_Hans_TW"_s), stems), u"Chinese (Simplified)"_s, "zh_Hans_TW -> Simplified");
    expect(languageForLocale(QLocale(u"fr_FR"_s), stems), u"French"_s, "fr_FR -> French");
    expect(languageForLocale(QLocale(u"sw_KE"_s), stems), u"English"_s, "unknown -> English");
    return bad;
}

int main(int argc, char** argv) {
#ifndef Q_OS_WIN  // no display on the Linux CI; on Windows the deployed "windows" plugin is the only one and nothing is shown
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM")) {
        qputenv("QT_QPA_PLATFORM", "offscreen");
    }
#endif
    QStandardPaths::setTestModeEnabled(true);  // never touch the real settings
    QApplication app(argc, argv);
    ActionPanel panel;
    int failures = 0;

    const int last = int(ActionType::Epub);
    if (ActionList::create(ActionType(last + 1))->type() != ActionType::Unknown) {
        std::fprintf(stderr,
                     "FAIL: there is a new action type: add its page and bind() calls to ActionPanel::buildPages and to this test\n");
        ++failures;
    }

    QTemporaryDir fileDir;  // ctest may run the two tests at the same time: no shared name in the temp folder
    const QString file = fileDir.filePath(u"antrenamer-test-panel.arb"_s);
    for (int t = 0; t <= last; ++t) {
        ActionList defaults;
        defaults.add(ActionType(t));
        if (!defaults.save(file)) {
            std::fprintf(stderr, "FAIL type %d: cannot write %s\n", t, qPrintable(file));
            ++failures;
            continue;
        }
        QFile in(file);
        if (!in.open(QIODevice::ReadOnly)) {
            std::fprintf(stderr, "FAIL type %d: cannot read %s\n", t, qPrintable(file));
            ++failures;
            continue;
        }
        const QString xml = QString::fromUtf8(in.readAll());
        in.close();
        QFile out(file);
        if (!out.open(QIODevice::WriteOnly)) {
            std::fprintf(stderr, "FAIL type %d: cannot rewrite %s\n", t, qPrintable(file));
            ++failures;
            continue;
        }
        out.write(mutated(xml).toUtf8());
        out.close();

        ActionList list;
        if (!list.load(file) || list.size() != 1) {
            std::fprintf(stderr, "FAIL type %d: cannot load the changed action\n", t);
            ++failures;
            continue;
        }
        // the two actions that keep a text outside their attributes
        if (t == int(ActionType::MultstrRepl)) {
            static_cast<ActionMultstrRepl&>(list.at(0)).setChars = u"a\tb\nc\td\n"_s;
        }
        if (t == int(ActionType::FromList)) {
            static_cast<ActionFromList&>(list.at(0)).listContents = u"x\ny"_s;
        }

        panel.setFromAction(list.at(0));
        const auto back = panel.makeAction(false);
        const QString a = serialize(list.at(0)), b = back ? serialize(*back) : QString();
        if (a != b) {
            std::fprintf(stderr, "FAIL type %d:\n  loaded : %s\n  read back: %s\n", t, qPrintable(a), qPrintable(b));
            ++failures;
        }
    }
    QFile::remove(file);
    {  // presets: the settings of any action are saved under a name and come back
        panel.selectAction(int(ActionType::Random));
        ActionRandom r;
        r.mask = u"preset_%random%"_s;
        r.method = 3;
        r.length = 5;
        panel.setFromAction(r);
        auto* name = panel.findChild<QComboBox*>(u"presetName"_s);
        auto* save = panel.findChild<QPushButton*>(u"presetSave"_s);
        if (!name || !save) {
            std::fprintf(stderr, "FAIL presets: controls not found\n");
            ++failures;
        } else {
            name->setCurrentText(u"my preset"_s);
            save->click();
            r.mask = u"other"_s;
            r.length = 9;
            panel.setFromAction(r);
            name->setCurrentText(u"my preset"_s);
            emit name->activated(name->findText(u"my preset"_s));
            const auto back = panel.makeAction(false);
            const auto* rb = dynamic_cast<ActionRandom*>(back.get());
            if (!rb || rb->mask != u"preset_%random%"_s || rb->length != 5 || rb->method != 3) {
                std::fprintf(stderr, "FAIL presets: the saved settings did not come back\n");
                ++failures;
            }
        }
    }
    {  // the presets shipped with the program (from the recipes) are in the list and set the controls
        panel.selectAction(int(ActionType::Regexp));
        auto* name = panel.findChild<QComboBox*>(u"presetName"_s);
        const int at = name ? name->findText(u"Collapse multiple spaces"_s) : -1;
        const auto* rb = at < 0 ? nullptr : (name->setCurrentIndex(at), emit name->activated(at), dynamic_cast<ActionRegexp*>(panel.makeAction(false).release()));
        if (!rb || rb->expr != u" {2,}"_s || rb->repl != u" "_s) {
            std::fprintf(stderr, "FAIL presets: shipped preset not applied\n");
            ++failures;
        }
        delete rb;
    }
    {  // every shipped preset does what its name says on realistic names
        const auto shipped = [&](ActionType type, const QString& preset, const QStringList& files, const QStringList& want,
                                 const QDateTime& mtime = {}) {
            QTemporaryDir td;
            const QString d = td.path() + u'/';
            FileList fl;
            for (const QString& f : files) {
                QDir().mkpath(QFileInfo(d + f).absolutePath());
                QFile w(d + f);
                if (w.open(QIODevice::WriteOnly)) {
                    w.write("x");
                    w.close();
                }
                if (mtime.isValid()) {
                    QFile m(d + f);
                    if (m.open(QIODevice::ReadWrite)) {
                        m.setFileTime(mtime, QFileDevice::FileModificationTime);
                    }
                }
                fl.add(d + f);
            }
            panel.selectAction(int(type));
            auto* name = panel.findChild<QComboBox*>(u"presetName"_s);
            const int at = name ? name->findText(preset) : -1;
            if (at < 0) {
                std::fprintf(stderr, "FAIL shipped preset \"%s\" is not in the list\n", qPrintable(preset));
                ++failures;
                return;
            }
            name->setCurrentIndex(at);
            emit name->activated(at);
            ActionList al;
            al.add(panel.makeAction(false));
            al.perform(fl, Op::Preview);
            QStringList got;
            for (size_t i = 0; i < fl.size(); ++i) {
                got << (fl.at(i).preview.isEmpty() ? fl.at(i).fileName() : fl.at(i).preview);
            }
            if (got != want) {
                std::fprintf(stderr, "FAIL shipped preset \"%s\":\n  got : %s\n  want: %s\n", qPrintable(preset),
                             qPrintable(got.join(u" | "_s)), qPrintable(want.join(u" | "_s)));
                ++failures;
            }
        };
        const auto S = [](const char* a) { return QString::fromUtf8(a); };
        shipped(ActionType::StringRepl, S("Spaces to underscores"), {S("my file 1.txt")}, {S("my_file_1.txt")});
        shipped(ActionType::StringRepl, S("Underscores to spaces"), {S("my_file_1.txt")}, {S("my file 1.txt")});
        shipped(ActionType::StringInsert, S("Suffix _web before the extension"), {S("IMG_1.jpg")}, {S("IMG_1_web.jpg")});
        shipped(ActionType::StringInsert, S("Prefix with the parent folder name"), {S("Paris/IMG_1.jpg")}, {S("Paris_IMG_1.jpg")});
        shipped(ActionType::CharDel, S("Remove the first 5 characters"), {S("2024_IMG_1.jpg")}, {S("IMG_1.jpg")});
        shipped(ActionType::ChangeExt, S("Append .bak to the name"), {S("a.txt")}, {S("a.txt.bak")});
        shipped(ActionType::Enum, S("File 001, File 002..."), {S("a.jpg"), S("b.jpg")}, {S("File 001.jpg"), S("File 002.jpg")});
        shipped(ActionType::Enum, S("Keep the name, add _001"), {S("a.jpg"), S("b.jpg")}, {S("a_001.jpg"), S("b_002.jpg")});
        shipped(ActionType::Enum, S("Restart at 1 in each folder"), {S("x/a.jpg"), S("x/b.jpg"), S("y/c.jpg")},
                {S("a_001.jpg"), S("b_002.jpg"), S("c_001.jpg")});
        shipped(ActionType::Enum, S("Count down from 100"), {S("a.jpg"), S("b.jpg")}, {S("File 100.jpg"), S("File 099.jpg")});
        shipped(ActionType::Enum, S("Letters: name_A, name_B..."), {S("a.jpg"), S("b.jpg")}, {S("a_A.jpg"), S("b_B.jpg")});
        const QDateTime t(QDate(2026, 10, 15), QTime(22, 35, 15));
        shipped(ActionType::DateTime, S("File date in front: 2026-10-15_name"), {S("IMG_1.jpg")}, {S("2026-10-15_IMG_1_000.jpg")}, t);
        shipped(ActionType::DateTime, S("Date and time in front: 20261015_223515_name"), {S("IMG_1.jpg")},
                {S("20261015_223515_IMG_1_000.jpg")}, t);
        shipped(ActionType::DateTime, S("Year/month folders: 2026/10/name"), {S("IMG_1.jpg")}, {S("2026/10/IMG_1_000.jpg")}, t);
        shipped(ActionType::Case, S("Capital letter on every word"), {S("mon beau fichier-2.txt")}, {S("Mon Beau Fichier-2.txt")});
        shipped(ActionType::Case, S("All lower case, extension included"), {S("PHOTO Grand.JPG")}, {S("photo grand.jpg")});
        shipped(ActionType::Case, S("Lower case extension"), {S("PHOTO.JPG")}, {S("PHOTO.jpg")});
        shipped(ActionType::Regexp, S("Remove a numeric prefix (001 - )"), {S("001 - Titre.mp3")}, {S("Titre.mp3")});
        shipped(ActionType::Regexp, S("Collapse multiple spaces"), {S("a   b    c.txt")}, {S("a b c.txt")});
        shipped(ActionType::Regexp, S("Dots to spaces, except the extension's"), {S("my.great.file.name.txt")},
                {S("my great file name.txt")});
        shipped(ActionType::Regexp, S("Swap Artist - Title"), {S("Blur - Song 2.mp3"), S("A - B.flac")},
                {S("Song 2 - Blur.mp3"), S("B - A.flac")});
        shipped(ActionType::Regexp, S("Year first: Film (1999)"), {S("Film (1999).mkv"), S("Autre (2001).avi")},
                {S("1999 - Film.mkv"), S("2001 - Autre.avi")});
        shipped(ActionType::Regexp, S("Keep only the number of IMG_0042_x"), {S("IMG_0042_copy.jpg"), S("IMG_7.png")},
                {S("0042.jpg"), S("7.png")});
        shipped(ActionType::Regexp, S("Remove text in brackets"), {S("Song [HD] (live).mp3"), S("a (1).txt")},
                {S("Song.mp3"), S("a.txt")});
        // the random ones: shape of the names, none twice; the presets must not depend on what was set before
        const auto randomNames = [&](const QString& preset) {
            QTemporaryDir td;
            FileList fl;
            for (const char* f : {"a.jpg", "b.jpg", "c.jpg", "d.jpg", "e.jpg"}) {
                QFile w(td.path() + u'/' + QString::fromLatin1(f));
                if (!w.open(QIODevice::WriteOnly) || w.write("x") != 1) {
                    return QStringList{};
                }
                fl.add(w.fileName());
            }
            panel.selectAction(int(ActionType::Random));
            auto* name = panel.findChild<QComboBox*>(u"presetName"_s);
            const int at = name->findText(preset);
            name->setCurrentIndex(at);
            emit name->activated(at);
            ActionList al;
            al.add(panel.makeAction(false));
            al.perform(fl, Op::Preview);
            QStringList out;
            for (size_t i = 0; i < fl.size(); ++i) {
                out << fl.at(i).preview;
            }
            return out;
        };
        for (const auto& [preset, re] : {std::pair{S("Anonymise with GUIDs"), QRegularExpression(uR"(^\{[0-9A-F-]{36}\}\.jpg$)"_s)},
                                         std::pair{S("Anonymise with 8 readable characters"),
                                                   QRegularExpression(uR"(^[2-9A-HJ-NP-Za-km-z]{8}\.jpg$)"_s)}}) {
            const QStringList n = randomNames(preset);
            bool ok = n.size() == 5 && QSet<QString>(n.begin(), n.end()).size() == 5;
            for (const QString& x : n) {
                ok = ok && re.match(x).hasMatch();
            }
            if (!ok) {
                std::fprintf(stderr, "FAIL shipped preset \"%s\": %s\n", qPrintable(preset), qPrintable(n.join(u" | "_s)));
                ++failures;
            }
        }
    }
    failures += lngChecks();
    std::fprintf(stderr, failures ? "panel round trip: %d failure(s)\n" : "panel round trip: all %d action types OK\n",
                 failures ? failures : last + 1);
    return failures ? 1 : 0;
}
