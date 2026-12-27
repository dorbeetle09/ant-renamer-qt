// Smallest useful check of the core: previews, real renames on disk, revert, batch XML round-trip.
#include "ren_actions.h"
#include "ren_exif.h"
#include "ren_format.h"
#include "ren_id3.h"
#include "ren_path.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>

#include <cstdio>

using namespace ren;
using namespace Qt::StringLiterals;

static int failures = 0;
#define CHECK_EQ(actual, expected)                                                                               \
    do {                                                                                                         \
        const QString a_ = (actual), e_ = (expected);                                                            \
        if (a_ != e_) {                                                                                          \
            ++failures;                                                                                          \
            std::printf("FAIL %s:%d  %s\n   got: %s\n  want: %s\n", __FILE__, __LINE__, #actual, qPrintable(a_), \
                        qPrintable(e_));                                                                         \
        }                                                                                                        \
    } while (0)

#include "epub_check.h"
#include "id3_check.h"
#include "update_check.h"

static void touch(const QString& p) {
    QFile f(p);
    if (f.open(QIODevice::WriteOnly)) {
        f.write("x");
    }
}

// Preview a single name through one action (the file does not need to exist).
template <class A, class Fn> static QString prev(const QString& name, Fn setup, bool isFolder = false) {
    A a;
    setup(a);
#ifdef Q_OS_WIN
    return a.makeNewName(u"C:\\data\\sub\\"_s + name, isFolder);
#else
    return a.makeNewName(u"/data/sub/"_s + name, isFolder);
#endif
}

#include "robust_check.h"
#include "duplicates_check.h"
#include "name_length_check.h"
#include "filter_check.h"
#include "date_check.h"

int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);

    // paths
#ifdef Q_OS_WIN
    CHECK_EQ(extractFileExt(u"C:\\a.b\\file"_s), u""_s);
#else
    CHECK_EQ(extractFileExt(u"/a.b/file"_s), u""_s);
    CHECK_EQ(extractFileName(u"/data/a:b\\c.txt"_s), u"a:b\\c.txt"_s);  // ':' and '\' are ordinary characters here
    CHECK_EQ(extractFilePath(u"/data/a:b.txt"_s), u"/data/"_s);
    CHECK_EQ(prev<ActionStringIns>(u"a:b.txt"_s,
                                   [](auto& a) {
                                       a.newString = u"%folder-1%_"_s;
                                       a.pos = 0;
                                   }),
             u"data_a:b.txt"_s);
#endif
    CHECK_EQ(extractFileExt(u"x/y.tar.gz"_s), u".gz"_s);
    CHECK_EQ(changeFileExt(u"a.txt"_s, u".md"_s), u"a.md"_s);

    // ids: a removed File or Action is no longer found (the views keep ids, never pointers)
    {
        FileList fl;
        const quint64 a = fl.add(u"x/a.txt"_s).id(), b = fl.add(u"x/b.txt"_s).id();
        CHECK_EQ(QString::number(a != b), u"1"_s);
        fl.remove(fl.byId(a));
        CHECK_EQ(QString::number(fl.byId(a) == nullptr), u"1"_s);
        CHECK_EQ(QString::number(fl.byId(b) != nullptr), u"1"_s);
        fl.clear();
        CHECK_EQ(QString::number(fl.byId(b) == nullptr), u"1"_s);
        ActionList al;
        const quint64 x = al.add(ActionType::Case).id();
        CHECK_EQ(QString::number(al.byId(x) != nullptr), u"1"_s);
        al.remove(0);
        CHECK_EQ(QString::number(al.byId(x) == nullptr), u"1"_s);
    }

    // advancedFormat
    auto get = [](const QString& t, QString& v) {
        if (t == u"a") {
            v = u"AA"_s;
            return true;
        }
        if (t == u"e") {
            v.clear();
            return true;
        }
        return false;
    };
    CHECK_EQ(advancedFormat(u"%a%-%%-%zz%"_s, get), u"AA-%-%zz%"_s);
    CHECK_EQ(advancedFormat(u"$if(%a%,yes,no)"_s, get, AllowIf | AllowQuotes), u"yes"_s);
    CHECK_EQ(advancedFormat(u"$if(%e%,yes,no)!"_s, get, AllowIf | AllowQuotes), u"no!"_s);
    CHECK_EQ(advancedFormat(u"$if(%a%,\" (\"%a%\")\",)"_s, get, AllowIf | AllowQuotes), u" (AA)"_s);
    CHECK_EQ(advancedFormat(u"cost $5"_s, get, AllowIf), u"cost 5"_s);  // lone $ is dropped (as in Delphi) and must not hang

    // formatDateTime
    CHECK_EQ(formatDateTime(u"yyyy'-'mm'-'dd hh:nn:ss"_s, QDateTime(QDate(2024, 3, 9), QTime(7, 5, 4))),
             u"2024-03-09 07:05:04"_s);
    CHECK_EQ(formatDateTime(u"hh:mm"_s, QDateTime(QDate(2024, 3, 9), QTime(7, 5, 4))), u"07:05"_s);
    // 12-hour clock: am/pm, AM/PM, a/p and ampm switch every hour
    CHECK_EQ(formatDateTime(u"hh'-'nn am/pm"_s, QDateTime(QDate(2024, 3, 9), QTime(22, 35, 4))), u"10-35 pm"_s);
    CHECK_EQ(formatDateTime(u"h AM/PM"_s, QDateTime(QDate(2024, 3, 9), QTime(0, 5, 4))), u"12 AM"_s);
    CHECK_EQ(formatDateTime(u"hh a/p"_s, QDateTime(QDate(2024, 3, 9), QTime(12, 5, 4))), u"12 p"_s);
    CHECK_EQ(formatDateTime(u"hh ampm"_s, QDateTime(QDate(2024, 3, 9), QTime(13, 5, 4))), u"01 PM"_s);
    CHECK_EQ(formatDateTime(u"hh \"am/pm\""_s, QDateTime(QDate(2024, 3, 9), QTime(13, 5, 4))),
             u"13 am/pm"_s);  // quoted: plain text, 24-hour

    // actions (previews)
    CHECK_EQ(prev<ActionChangeExt>(u"a.txt"_s, [](auto& a) { a.newExtension = u".md"_s; }), u"a.md"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"foo bar foo.txt"_s,
                                    [](auto& a) {
                                        a.search = u"foo"_s;
                                        a.replace = u"X"_s;
                                    }),
             u"X bar X.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"foo bar foo.txt"_s,
                                    [](auto& a) {
                                        a.search = u"foo"_s;
                                        a.replace = u"X"_s;
                                        a.all = false;
                                    }),
             u"X bar foo.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"IMG_001_copie (1).jpg"_s,
                                    [](auto& a) {
                                        a.search = u"IMG_*_copie"_s;
                                        a.replace = u"Photo"_s;
                                        a.wildcards = true;
                                    }),
             u"Photo (1).jpg"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"a1b2.txt"_s,
                                    [](auto& a) {
                                        a.search = u"a?b"_s;
                                        a.replace = u"."_s;
                                        a.wildcards = true;
                                    }),
             u".2.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"foo foo.txt"_s, [](auto& a) { a.search = u"foo"_s; a.replace = u"X"_s; a.where = 1; }), u"X foo.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"foo foo.txt"_s, [](auto& a) { a.search = u"foo"_s; a.replace = u"X"_s; a.where = 2; }), u"foo X.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"a foo.txt"_s, [](auto& a) { a.search = u"foo"_s; a.replace = u"X"_s; a.where = 1; }), u"a foo.txt"_s);
    CHECK_EQ(prev<ActionStringRepl>(u"IMG_1_x.txt"_s, [](auto& a) { a.search = u"IMG_*_"_s; a.replace = u"P"_s; a.wildcards = true; a.where = 1; }), u"Px.txt"_s);
    CHECK_EQ(prev<ActionStringIns>(u"abc.txt"_s,
                                   [](auto& a) {
                                       a.newString = u"__"_s;
                                       a.pos = 1;
                                   }),
             u"a__bc.txt"_s);
    CHECK_EQ(prev<ActionStringIns>(u"abc.txt"_s,
                                   [](auto& a) {
                                       a.newString = u"%folder1%-"_s;
                                       a.pos = 0;
                                   }),
             u"sub-abc.txt"_s);
    CHECK_EQ(prev<ActionMoveStr>(u"abcdef.txt"_s,
                                 [](auto& a) {
                                     a.fromPos = 0;
                                     a.count = 2;
                                     a.toBegin = false;
                                     a.toPos = 0;
                                 }),
             u"cdefab.txt"_s);
    CHECK_EQ(prev<ActionCharDel>(u"abcdef.txt"_s,
                                 [](auto& a) {
                                     a.nbChar = 2;
                                     a.pos = 1;
                                 }),
             u"adef.txt"_s);
    CHECK_EQ(prev<ActionCharDel>(u"abcdef.txt"_s,
                                 [](auto& a) {
                                     a.nbChar = 2;
                                     a.afterString = 1;
                                     a.str = u"b"_s;
                                 }),
             u"abef.txt"_s);
    CHECK_EQ(prev<ActionCase>(u"hello big world.TXT"_s, [](auto& a) { a.caseType = 0; }), u"Hello Big World.TXT"_s);
    CHECK_EQ(prev<ActionCase>(u"hello.txt"_s,
                              [](auto& a) {
                                  a.caseType = 2;
                                  a.onlyExt = true;
                              }),
             u"hello.TXT"_s);
    // Flatpak document portal: only a file given alone is refused; ordinary paths of every system are left alone
    for (const QString& p : {u"/run/user/1000/doc/AbC_d-1/IMG 1.jpg"_s, u"/run/user/1000/doc/AbC_d-1/IMG_1.jpg"_s,
                             u"/run/user/1000/doc/AbC_d-1/Photos"_s /* the granted folder itself: no sibling can be created */}) {
        CHECK_EQ(ren::isPortalSingleFile(p) ? u"y"_s : u"n"_s, u"y"_s);
    }
    for (const QString& p : {u"/run/user/1000/doc/AbC_d-1/Photos/IMG_1.jpg"_s, u"/run/user/1000/doc/AbC_d-1/Photos/Sub/IMG_1.jpg"_s,
                             u"/run/user/1000/doc/AbC_d-1"_s, u"/run/user/1000/other/x/IMG_1.jpg"_s,
                             u"/home/me/doc/x/IMG_1.jpg"_s, u"/home/me/Pictures/IMG_1.jpg"_s, u"/tmp/a/b/c.jpg"_s,
                             u"C:/Users/me/doc/x/IMG_1.jpg"_s, u"C:\\Users\\me\\IMG_1.jpg"_s, u""_s}) {
        CHECK_EQ(ren::isPortalSingleFile(p) ? u"y"_s : u"n"_s, u"n"_s);
    }
    CHECK_EQ(prev<ActionRegexp>(u"IMG_0042.jpg"_s,
                                [](auto& a) {
                                    a.expr = u"^img_(\\d+)"_s;
                                    a.repl = u"photo-$1"_s;
                                }),
             u"photo-0042.jpg"_s);
    CHECK_EQ(prev<ActionRegexp>(u"a.txt"_s, [](auto& a) { a.expr = u"("_s; }).startsWith(u"<RegExp Error>"_s) ? u"ok"_s
                                                                                                              : u"bad"_s,
             u"ok"_s);
    CHECK_EQ(prev<ActionMultstrRepl>(u"caf\u00e9.txt"_s, [](auto& a) { a.setChars = u"\u00e9\te\n"_s; }), u"cafe.txt"_s);

    // EXIF %num% counter (the file has no EXIF, so only the XML round-trip is checked)
    {
        ActionList l;
        auto& x = static_cast<ActionExif&>(l.add(ActionType::Exif));
        x.mask = u"%num%"_s;
        x.numStart = 5;
        x.numDigits = 2;
        x.numIncr = 3;
        x.numRestart = true;
        QTemporaryDir xd;  // not a fixed name in the shared temp folder: ctest may run the tests in parallel
        const QString xp = xd.filePath(u"ren_exif_test.arb"_s);
        l.save(xp);
        ActionList l2;
        l2.load(xp);
        auto& y = static_cast<ActionExif&>(l2.at(0));
        CHECK_EQ(QString::number(y.numStart) + u"/"_s + QString::number(y.numDigits) + u"/"_s + QString::number(y.numIncr) +
                     (y.numRestart ? u"/r"_s : u""_s),
                 u"5/2/3/r"_s);
    }

    // IPTC + XMP: a synthetic JPEG with an APP13 (UTF-8 IPTC) and an APP1 XMP packet
    {
        auto dataset = [](int set, const QByteArray& v) {
            QByteArray r("\x1c\x02", 2);
            r += char(set);
            r += char(v.size() >> 8);
            r += char(v.size() & 255);
            r += v;
            return r;
        };
        QByteArray iim("\x1c\x01\x5a\x00\x03\x1b%G", 8);
        iim += dataset(25, "red") + dataset(25, "caf\xc3\xa9") + dataset(90, "Paris") + dataset(55, "20240517");
        if (iim.size() % 2) {
            iim += '\0';
        }
        QByteArray ps("Photoshop 3.0\0", 14);
        ps += QByteArray("8BIM\x04\x04\x00\x00", 8);
        const int n = iim.size();
        ps += char(n >> 24);
        ps += char(n >> 16);
        ps += char(n >> 8);
        ps += char(n);
        ps += iim;
        const QByteArray xmp(
            "<x:xmpmeta xmlns:x=\"adobe:ns:meta/\"><rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">"
            "<rdf:Description xmlns:dc=\"http://purl.org/dc/elements/1.1/\" xmlns:xmp=\"http://ns.adobe.com/xap/1.0/\" "
            "xmp:Rating=\"4\">"
            "<dc:title><rdf:Alt><rdf:li xml:lang=\"x-default\">Sunset</rdf:li></rdf:Alt></dc:title>"
            "<dc:subject><rdf:Bag><rdf:li>sea</rdf:li><rdf:li>sky</rdf:li></rdf:Bag></dc:subject>"
            "<xmp:CreateDate>2024-05-17T14:30:05+02:00</xmp:CreateDate>"
            "</rdf:Description></rdf:RDF></x:xmpmeta>");
        const QByteArray xp = QByteArray("http://ns.adobe.com/xap/1.0/\0", 29) + xmp;
        auto seg = [](char marker, const QByteArray& payload) {
            const int len = payload.size() + 2;
            return QByteArray("\xff", 1) + marker + char(len >> 8) + char(len & 255) + payload;
        };
        QTemporaryDir jd;
        QFile jf(jd.filePath(u"t.jpg"_s));
        if (jf.open(QIODevice::WriteOnly)) {
            jf.write(QByteArray("\xff\xd8", 2) + seg('\xed', ps) + seg('\xe1', xp) + QByteArray("\xff\xda\x00\x02", 4));
        }
        jf.close();
        QMap<QString, QString> t;
        CHECK_EQ(readExif(jf.fileName(), t) ? u"ok"_s : u"none"_s, u"ok"_s);
        CHECK_EQ(t.value(u"IptcKeywords"_s), u"red, caf\u00e9"_s);
        CHECK_EQ(t.value(u"IptcCity"_s), u"Paris"_s);
        CHECK_EQ(t.value(u"IptcDateCreated"_s), u"2024:05:17"_s);
        CHECK_EQ(t.value(u"XmpTitle"_s), u"Sunset"_s);
        CHECK_EQ(t.value(u"XmpKeywords"_s), u"sea, sky"_s);
        CHECK_EQ(t.value(u"XmpRating"_s), u"4"_s);
        CHECK_EQ(t.value(u"XmpCreateDate"_s), u"2024:05:17 14:30:05"_s);
        CHECK_EQ(isKnownExifTag(u"xmpkeywords"_s) && isKnownExifTag(u"IptcCity"_s) ? u"ok"_s : u"no"_s, u"ok"_s);
    }

    // Sidecars: they follow their picture (IMG.xmp, IMG.CR2.xmp, IMG.dop), come back on revert, and are read first
    {
        QTemporaryDir sd;
        const QString d = sd.path() + u'/';
        const QByteArray xmp(
            "<x:xmpmeta xmlns:x=\"adobe:ns:meta/\"><rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">"
            "<rdf:Description xmlns:xmp=\"http://ns.adobe.com/xap/1.0/\" xmp:Rating=\"3\"/></rdf:RDF></x:xmpmeta>");
        for (const char* n : {"a.jpg", "b.cr2"}) {
            QFile f(d + QString::fromLatin1(n));
            if (f.open(QIODevice::WriteOnly)) {
                f.write("xxxxxxxxxxxxxxxxxxxx");
            }
        }
        for (const char* n : {"a.jpg.xmp", "b.xmp", "b.dop"}) {
            QFile f(d + QString::fromLatin1(n));
            if (f.open(QIODevice::WriteOnly)) {
                f.write(xmp);
            }
        }
        auto has = [&](const char* n) { return QFile::exists(d + QString::fromLatin1(n)) ? u"y"_s : u"n"_s; };
        QMap<QString, QString> t;
        readExif(d + u"b.cr2"_s, t);  // the RAW itself has no metadata: the rating comes from b.xmp
        CHECK_EQ(t.value(u"XmpRating"_s), u"3"_s);

        FileList fl;
        fl.add(d + u"a.jpg"_s);
        fl.add(d + u"b.cr2"_s);
        fl.add(d + u"b.xmp"_s);  // also in the list: it must follow
        CHECK_EQ(fl.at(0).rename(u"z.jpg"_s) ? u"ok"_s : u"fail"_s, u"ok"_s);
        CHECK_EQ(fl.at(1).rename(u"y.cr2"_s) ? u"ok"_s : u"fail"_s, u"ok"_s);
        CHECK_EQ(has("z.jpg.xmp") + has("a.jpg.xmp") + has("y.xmp") + has("b.xmp") + has("y.dop") + has("b.dop"), u"ynynyn"_s);
        CHECK_EQ(fl.at(2).fileName(), u"y.xmp"_s);
        fl.at(1).revert();
        fl.at(0).revert();
        CHECK_EQ(has("a.jpg.xmp") + has("z.jpg.xmp") + has("b.xmp") + has("y.xmp") + has("b.dop") + has("y.dop"), u"ynynyn"_s);

        {  // Windows paths (backslashes), the .xmp being in the list as IMG.CR2.xmp: it must follow too
            QTemporaryDir nd;
            const QString n = QDir::toNativeSeparators(nd.path()) + QDir::separator();
            for (const char* f : {"p.dng", "p.dng.xmp"}) {
                QFile w(n + QString::fromLatin1(f));
                if (w.open(QIODevice::WriteOnly)) {
                    w.write(xmp);
                }
            }
            FileList nl;
            nl.add(n + u"p.dng"_s);
            nl.add(n + u"p.dng.xmp"_s);
            nl.at(0).rename(u"q.dng"_s);
            CHECK_EQ(nl.at(1).fileName(), u"q.dng.xmp"_s);
        }

        {  // a JPEG takes its RAW along; a RAW takes its sidecar, not the JPEG
            QTemporaryDir rd;
            const QString r = rd.path() + u'/';
            for (const char* f : {"c.jpg", "c.ORF", "c.xmp"}) {
                QFile w(r + QString::fromLatin1(f));
                if (w.open(QIODevice::WriteOnly)) {
                    w.write("x");
                }
            }
            FileList rl;
            rl.add(r + u"c.ORF"_s);
            rl.add(r + u"c.jpg"_s);
            ActionList rb;
            static_cast<ActionEnum&>(rb.add(ActionType::Enum)).mask = u"n%num%%ext%"_s;
            rb.perform(rl, Op::Preview);  // the RAW shows the new name of its JPEG
            CHECK_EQ(rl.at(0).preview + u" "_s + rl.at(1).preview, u"n001.ORF n001.jpg"_s);
            rb.perform(rl, Op::Rename);
            CHECK_EQ(rl.at(0).fileName() + u" "_s + rl.at(1).fileName(), u"n001.ORF n001.jpg"_s);
            CHECK_EQ(QFile::exists(r + u"n001.xmp"_s) ? u"y"_s : u"n"_s, u"y"_s);
            rl.at(1).rename(u"d.jpg"_s);
            CHECK_EQ(QFile::exists(r + u"d.ORF"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QFile::exists(r + u"d.xmp"_s) ? u"y"_s : u"n"_s, u"y"_s);
        }

        // a sidecar with '[' and ']' in its name must not be treated as a glob or touch another file ("img 1.ORF")
        {
            QTemporaryDir bd;
            const QString b = bd.path() + u'/';
            for (const char* f : {"img [1].jpg", "img [1].ORF", "img [1].xmp", "img 1.ORF"}) {
                touch(b + QString::fromLatin1(f));
            }
            FileList bl;
            bl.add(b + u"img [1].jpg"_s);
            bl.add(b + u"img [1].xmp"_s);
            CHECK_EQ(bl.at(0).rename(u"renamed [1].jpg"_s) ? u"ok"_s : u"fail"_s, u"ok"_s);
            CHECK_EQ(QFile::exists(b + u"renamed [1].ORF"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QFile::exists(b + u"renamed [1].xmp"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QFile::exists(b + u"img 1.ORF"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(bl.at(1).fileName(), u"renamed [1].xmp"_s);
        }

        options().renameSidecar = false;
        fl.at(0).rename(u"z.jpg"_s);
        CHECK_EQ(has("a.jpg.xmp") + has("z.jpg.xmp"), u"yn"_s);
        options().renameSidecar = true;
    }

    id3Checks();
    epubChecks();
    updateChecks();
    {  // exported preview: quotes doubled, unchanged file keeps its name
        FileList el;
        File& a = el.add(u"/tmp/a\"b.txt"_s);
        a.preview = u"c.txt"_s;
        File& b = el.add(u"/tmp/d.txt"_s);
        const std::vector<const File*> v = {&a, &b};
        CHECK_EQ(exportPreview(v, true),
                 u"\"Folder\";\"Name\";\"New name\"\r\n\"/tmp/\";\"a\"\"b.txt\";\"c.txt\"\r\n\"/tmp/\";\"d.txt\";\"d.txt\"\r\n"_s);
        CHECK_EQ(exportPreview(v, false), u"c.txt\nd.txt\n"_s);
    }
    {  // a spreadsheet must not read a file name as a formula
        CHECK_EQ(csvField(u"=1+1"_s), u"\"'=1+1\""_s);
        CHECK_EQ(csvField(u"-1.jpg"_s), u"\"'-1.jpg\""_s);
        CHECK_EQ(csvField(u"a=b"_s), u"\"a=b\""_s);
        CHECK_EQ(csvField(QString()), u"\"\""_s);
    }
    {  // a huge level must not hang; a deep path keeps every level (Linux allows far more than 260 short folders)
        CHECK_EQ(prev<ActionStringIns>(u"abc.txt"_s,
                                       [](auto& a) {
                                           a.newString = u"%folder999999999%-"_s;
                                           a.pos = 0;
                                       }),
                 u"-abc.txt"_s);
        CHECK_EQ(prev<ActionStringIns>(u"abc.txt"_s,
                                       [](auto& a) {
                                           a.newString = u"%folder-999999999%-"_s;
                                           a.pos = 0;
                                       }),
                 u"-abc.txt"_s);
        QString deep;
        for (int i = 1; i <= 300; ++i) {
            deep += u"/d"_s + QString::number(i);
        }
        ActionStringIns d;
        d.newString = u"%folder261%"_s;
        d.pos = 0;
        CHECK_EQ(d.makeNewName(deep + u"/file.txt"_s, false), u"d40file.txt"_s);  // level 1 is d300, level 261 is d40
        QString fromRoot = u"d1"_s;  // %folder-N% counts from the root with the native separator
        for (int i = 2; i <= 300; ++i) {
            fromRoot += QString(kSep) + u"d"_s + QString::number(i);
        }
        d.newString = u"%folder-261%"_s;
        CHECK_EQ(d.makeNewName(fromRoot + QString(kSep) + u"file.txt"_s, false), u"d261file.txt"_s);  // d1 is -1
    }
    {  // a source that is gone is an error (counted, exit code 1 with -q), not a plain skip
        QTemporaryDir gd;
        FileList gl;
        gl.add(gd.path() + u"/gone.txt"_s);
        ActionList gone;
        static_cast<ActionCase&>(gone.add(ActionType::Case)).caseType = 2;
        gone.perform(gl, Op::Rename);
        CHECK_EQ(gl.at(0).status() == State::Error ? u"error"_s : u"other"_s, u"error"_s);
    }
    {  // --dry-run: what the real run would do, per file, without touching anything
        using K = DryRunLine::Kind;
        QTemporaryDir dd;
        const QString d = dd.path() + u'/';
        for (const char* n : {"a.txt", "b.txt", "c.txt", "h.txt"}) {
            touch(d + QString::fromLatin1(n));
        }
        auto kinds = [](const std::vector<DryRunLine>& p) {
            QString s;
            for (const DryRunLine& l : p) {
                s += l.kind == K::Rename      ? u'R'
                     : l.kind == K::Unchanged ? u'U'
                     : l.kind == K::Skipped   ? u'S'
                     : l.error                ? u'E'
                                              : u'I';
            }
            return s;
        };
        {  // two files given one name: the first takes it, the second would fail; a missing file is an error too
            FileList fl;
            fl.add(d + u"a.txt"_s).position = 0;
            fl.add(d + u"b.txt"_s).position = 1;
            fl.add(d + u"gone.txt"_s).position = 2;
            ActionList al;
            static_cast<ActionEnum&>(al.add(ActionType::Enum)).mask = u"same.txt"_s;
            al.perform(fl, Op::Preview);
            const auto plan = dryRunPlan(fl);
            CHECK_EQ(kinds(plan), u"REE"_s);
            CHECK_EQ(plan[1].reason, u"another file of the list gets this name first"_s);
            CHECK_EQ(plan[2].reason, u"source file not found"_s);
            CHECK_EQ(QFile::exists(d + u"a.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);  // nothing was renamed
        }
        {  // a name already used on the disk, the same name (unchanged), an empty name (extension replaced by nothing)
            FileList fl;
            fl.add(d + u"a.txt"_s).position = 0;
            fl.add(d + u"c.txt"_s).position = 1;
            ActionList al;
            static_cast<ActionEnum&>(al.add(ActionType::Enum)).mask = u"c.txt"_s;
            al.perform(fl, Op::Preview);
            const auto plan = dryRunPlan(fl);
            CHECK_EQ(kinds(plan), u"EU"_s);
            CHECK_EQ(plan[0].reason, u"a file or a folder with this name already exists"_s);
            FileList fe;
            fe.add(d + u"a.txt"_s).position = 0;
            ActionList ae;
            auto& r = static_cast<ActionStringRepl&>(ae.add(ActionType::StringRepl));
            r.search = u"a.txt"_s;
            r.replace = QString();
            r.inclExt = true;
            ae.perform(fe, Op::Preview);
            const auto pe = dryRunPlan(fe);
            CHECK_EQ(kinds(pe), u"E"_s);
            CHECK_EQ(pe[0].reason, u"the new name would be empty"_s);
        }
        {  // a hidden file is left alone (Options::skipHidden)
            FileList fl;
            File& h = fl.add(d + u"h.txt"_s);
            h.position = 0;
            h.hidden = true;
            ActionList al;
            static_cast<ActionEnum&>(al.add(ActionType::Enum)).mask = u"z.txt"_s;
            al.perform(fl, Op::Preview);
            CHECK_EQ(kinds(dryRunPlan(fl)), u"S"_s);
        }
    }
    robustnessChecks();

    // real files: enum + case-only rename + revert + batch round-trip
    QTemporaryDir tmp;
    const QString dir = tmp.path() + u'/';
    {  // date action: f and e stand for the name and the extension outside double quotes, whatever the quotes around
        touch(dir + u"stamp.txt"_s);
        ActionDateTime d;
        d.mask = u"\"x\"f\"y\"e"_s;
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false), u"xstampy.txt"_s);
        d.mask = u"yyyy'-'e"_s;
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false).mid(4), u"-.txt"_s);
        d.mask = u"'file_'yyyy'_'e"_s;  // f and e inside single quotes stay literal, never expanded into quotes
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false).left(5), u"file_"_s);
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false).right(5), u"_.txt"_s);
        options().keepExtIfOmitted = true;
        d.mask = u"f'.webmanifest'"_s;
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false), u"stamp.webmanifest"_s);
        d.mask = u"f\".webmanifest\""_s;
        CHECK_EQ(d.makeNewName(dir + u"stamp.txt"_s, false), u"stamp.webmanifest"_s);
        options().keepExtIfOmitted = false;
        QFile::remove(dir + u"stamp.txt"_s);
    }
    {  // file tags: size and checksums of "abc"
        QFile f(dir + u"abc.txt"_s);
        CHECK_EQ(QString::number(f.open(QIODevice::WriteOnly)), u"1"_s);
        f.write("abc");
        f.close();
        ActionEnum e;
        e.mask = u"%size%_%crc32%_%md5%_%sha1%"_s;
        CHECK_EQ(e.makeNewName(dir + u"abc.txt"_s, false),
                 u"3_352441c2_900150983cd24fb0d6963f7d28e17f72_a9993e364706816aba3e25717850c26c9cd0d89d"_s);
        QFile::remove(dir + u"abc.txt"_s);
    }
    {  // encoding repair: UTF-8 read as ISO-8859-1 is fixed, a genuine Latin-1 name is left alone
        ActionMultstrRepl m;
        m.repairEncoding = true;
        CHECK_EQ(m.makeNewName(u"/data/sub/CafÃ©.txt"_s, false), u"Café.txt"_s);
        CHECK_EQ(m.makeNewName(u"/data/sub/Café.txt"_s, false), u"Café.txt"_s);
        CHECK_EQ(m.makeNewName(u"/data/sub/Ã©tÃ©.txt"_s, false), u"été.txt"_s);
    }
    {  // enumeration by letters: the counter starts at 0 here (no init), so the first name has no letter
        ActionEnum e;
        e.mask = u"%num%.txt"_s;
        e.numStyle = 1;
        e.increment = 26;
        QString got;
        for (int i = 0; i < 3; ++i) {
            got += e.makeNewName(u"/data/sub/x.txt"_s, false) + u' ';
        }
        CHECK_EQ(got, u".txt Z.txt AZ.txt "_s);
        ActionEnum l;
        l.mask = u"%num%"_s;
        l.numStyle = 2;
        l.increment = 703;
        l.makeNewName(u"/data/sub/x.txt"_s, false);
        CHECK_EQ(l.makeNewName(u"/data/sub/x.txt"_s, false), u"aaa"_s);
    }
    {  // random names from a set: right characters, prefix and suffix, never the same name twice (even with a tiny set)
        ActionRandom r;
        r.method = 3;
        r.useDigits = false;
        r.useUpper = true;
        r.noLookalike = true;
        r.length = 1;
        r.prefix = u"p"_s;
        r.suffix = u"s"_s;
        r.mask = u"%random%"_s;
        QSet<QString> seen;
        bool ok = true;
        for (int i = 0; i < 300; ++i) {  // more names than letters (23 without O and I): the length grows
            const QString n = r.makeNewName(u"/data/sub/x.txt"_s, false);
            ok = ok && !seen.contains(n.toLower()) && n.startsWith(u'p') && n.endsWith(u's') && !n.contains(u'O') && !n.contains(u'I');
            seen.insert(n.toLower());
        }
        CHECK_EQ(QString::number(ok), u"1"_s);
    }
    touch(dir + u"b.txt"_s);
    touch(dir + u"a.txt"_s);

    FileList files;
    files.add(dir + u"a.txt"_s).position = 0;
    files.add(dir + u"b.txt"_s).position = 1;

    ActionList batch;
    auto& en = static_cast<ActionEnum&>(batch.add(ActionType::Enum));
    en.mask = u"pic%num%%ext%"_s;
    en.digits = 2;

    batch.perform(files, Op::Preview);
    CHECK_EQ(files.at(0).preview, u"pic01.txt"_s);
    CHECK_EQ(files.at(1).preview, u"pic02.txt"_s);

    batch.perform(files, Op::Rename);
    CHECK_EQ(files.at(0).fileName(), u"pic01.txt"_s);
    CHECK_EQ(QFile::exists(dir + u"pic02.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);

    {  // JPG + RAW pairs share one number; a repeated extension starts a new one
        QTemporaryDir t2;
        const QString d2 = t2.path() + u'/';
        FileList f2;
        int pos = 0;
        for (const char* n : {"IMG_1.CR2", "IMG_1.JPG", "IMG_1.jpg", "IMG_2.CR2", "IMG_2.JPG"}) {
            touch(d2 + QString::fromLatin1(n));
            f2.add(d2 + QString::fromLatin1(n)).position = pos++;
        }
        ActionList pairs;
        auto& pe = static_cast<ActionEnum&>(pairs.add(ActionType::Enum));
        pe.mask = u"p%num%%ext%"_s;
        pe.digits = 1;
        pe.sharePairs = true;
        pairs.perform(f2, Op::Preview);
        CHECK_EQ(f2.at(0).preview, u"p1.CR2"_s);
        CHECK_EQ(f2.at(1).preview, u"p1.JPG"_s);
        CHECK_EQ(f2.at(2).preview, u"p2.jpg"_s);  // same extension (case-insensitive) as IMG_1.JPG
        CHECK_EQ(f2.at(3).preview, u"p3.CR2"_s);
        CHECK_EQ(f2.at(4).preview, u"p3.JPG"_s);
    }

    batch.perform(files, Op::Revert);
    CHECK_EQ(files.at(1).fileName(), u"b.txt"_s);
    CHECK_EQ(QFile::exists(dir + u"a.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);

    {  // session journal: passes are undone one after the other, newest first
        QTemporaryDir t3;
        const QString d3 = t3.path() + u'/';
        for (const char* n : {"x.txt", "y.txt"}) {
            touch(d3 + QString::fromLatin1(n));
        }
        touch(d3 + u"x.txt.xmp"_s);
        FileList jf;
        Journal journal;
        jf.setJournal(&journal);
        jf.add(d3 + u"x.txt"_s).position = 0;
        jf.add(d3 + u"y.txt"_s).position = 1;

        ActionList p1;  // pass 1: pic1, pic2
        auto& e1 = static_cast<ActionEnum&>(p1.add(ActionType::Enum));
        e1.mask = u"pic%num%%ext%"_s;
        e1.digits = 1;
        p1.perform(jf, Op::Rename);
        ActionList p2;  // pass 2: upper case
        auto& c2 = static_cast<ActionCase&>(p2.add(ActionType::Case));
        c2.caseType = 2;
        c2.includeExt = true;
        p2.perform(jf, Op::Rename);
        ActionList p3;  // pass 3: two actions in one pass
        static_cast<ActionStringRepl&>(p3.add(ActionType::StringRepl)).search = u"PIC"_s;
        auto& e3 = static_cast<ActionEnum&>(p3.add(ActionType::Enum));
        e3.mask = u"z%num%%ext%"_s;
        e3.digits = 1;
        p3.perform(jf, Op::Rename);

        CHECK_EQ(QString::number(journal.size()), u"4"_s);  // the job of pass 3 has two actions: two passes
        CHECK_EQ(QFile::exists(d3 + u"z1.TXT"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(QFile::exists(d3 + u"z1.TXT.xmp"_s) ? u"y"_s : u"n"_s, u"y"_s);  // sidecar followed

        CHECK_EQ(QString::number(jf.undoPasses(1)), u"1"_s);  // the last action of the job only
        CHECK_EQ(jf.at(0).fileName(), u"new1.TXT"_s);
        CHECK_EQ(QString::number(jf.undoPasses(1)), u"1"_s);  // then its first action
        CHECK_EQ(jf.at(0).fileName(), u"PIC1.TXT"_s);
        CHECK_EQ(QString::number(journal.size()), u"2"_s);
        CHECK_EQ(QString::number(jf.undoPasses(5)), u"2"_s);  // back to the start, never past it
        CHECK_EQ(jf.at(0).fileName(), u"x.txt"_s);
        CHECK_EQ(jf.at(1).fileName(), u"y.txt"_s);
        CHECK_EQ(QFile::exists(d3 + u"x.txt.xmp"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(QString::number(journal.size()), u"0"_s);

        // a file moved outside the program stops the undo, the pass stays
        p1.perform(jf, Op::Rename);
        QFile::rename(d3 + u"pic1.txt"_s, d3 + u"elsewhere.txt"_s);
        CHECK_EQ(QString::number(jf.undoPasses(1)), u"0"_s);
        CHECK_EQ(QString::number(journal.size()), u"1"_s);
    }

    {  // the journal kept on disk: a new run undoes the passes of the previous one, but not a file that changed
        QTemporaryDir t4;
        const QString d4 = t4.path() + u'/';
        for (const char* n : {"x.txt", "y.txt"}) {
            touch(d4 + QString::fromLatin1(n));
        }
        FileList f1;
        Journal j1;
        f1.setJournal(&j1);
        f1.add(d4 + u"x.txt"_s).position = 0;
        f1.add(d4 + u"y.txt"_s).position = 1;
        ActionList enumA;
        auto& enc = static_cast<ActionEnum&>(enumA.add(ActionType::Enum));
        enc.mask = u"pic%num%%ext%"_s;
        enc.digits = 1;
        enumA.perform(f1, Op::Rename);
        const QByteArray saved = j1.toJson();

        Journal j2;  // "next run": nothing in the list, only the file
        FileList f2;
        f2.setJournal(&j2);
        CHECK_EQ(j2.fromJson(saved) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(j2.fromJson("not json") ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(QString::number(j2.size()), u"1"_s);
        CHECK_EQ(QString::number(f2.undoPasses(1)), u"1"_s);
        CHECK_EQ(QFile::exists(d4 + u"x.txt"_s) && QFile::exists(d4 + u"y.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);

        // Two sessions: the passes of the first one are undone without touching the second one
        {
            QTemporaryDir t6;
            const QString d6 = t6.path() + u'/';
            for (const char* n : {"a.txt", "b.txt"}) {
                touch(d6 + QString::fromLatin1(n));
            }
            FileList fa;
            Journal ja;
            fa.setJournal(&ja);
            fa.add(d6 + u"a.txt"_s).position = 0;
            ActionList toP;
            auto& ep = static_cast<ActionEnum&>(toP.add(ActionType::Enum));
            ep.mask = u"p%num%%ext%"_s;
            ep.digits = 1;
            toP.perform(fa, Op::Rename);  // session 1: a.txt -> p1.txt
            Journal jb;                   // next run: session 2 renames b.txt
            CHECK_EQ(jb.fromJson(ja.toJson()) ? u"y"_s : u"n"_s, u"y"_s);
            FileList fb;
            fb.setJournal(&jb);
            fb.add(d6 + u"b.txt"_s).position = 0;
            ActionList toQ;
            auto& eq = static_cast<ActionEnum&>(toQ.add(ActionType::Enum));
            eq.mask = u"q%num%%ext%"_s;
            eq.digits = 1;
            toQ.perform(fb, Op::Rename);  // session 2: b.txt -> q1.txt
            CHECK_EQ(QString::number(jb.size()), u"2"_s);
            CHECK_EQ(QString::number(jb.passes().front().session) + QString::number(jb.passes().back().session), u"12"_s);
            CHECK_EQ(QString::number(fb.undoPasses(1, {}, 1)), u"1"_s);  // session 1, under the newest pass
            CHECK_EQ(QFile::exists(d6 + u"a.txt"_s) && QFile::exists(d6 + u"q1.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QString::number(jb.size()), u"1"_s);
            CHECK_EQ(QString::number(fb.undoPasses(1)), u"1"_s);  // the newest one: session 2
            CHECK_EQ(QFile::exists(d6 + u"b.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
        }

        // Again, then another file takes the name of the last renamed one (other size): it is not renamed back
        FileList f4;
        Journal j4;
        f4.setJournal(&j4);
        f4.add(d4 + u"x.txt"_s).position = 0;
        f4.add(d4 + u"y.txt"_s).position = 1;
        enumA.perform(f4, Op::Rename);
        QFile other(d4 + u"pic2.txt"_s);
        CHECK_EQ(other.open(QIODevice::WriteOnly) ? u"y"_s : u"n"_s, u"y"_s);
        other.write("another file");
        other.close();
        Journal j5;
        FileList f5;
        f5.setJournal(&j5);
        CHECK_EQ(j5.fromJson(j4.toJson()) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(QString::number(f5.undoPasses(1)), u"0"_s);
        CHECK_EQ(QFile::exists(d4 + u"y.txt"_s) ? u"y"_s : u"n"_s, u"n"_s);  // not touched
        CHECK_EQ(QString::number(j5.size()), u"1"_s);

        // "Copy instead of rename": the undo deletes the copy (the original was never touched), unless the copy was changed
        {
            QTemporaryDir t7;
            const QString d7 = t7.path() + u'/';
            touch(d7 + u"c.txt"_s);
            options().copy = true;
            FileList fc;
            Journal jc;
            fc.setJournal(&jc);
            fc.add(d7 + u"c.txt"_s).position = 0;
            ActionList toC;
            auto& ec = static_cast<ActionEnum&>(toC.add(ActionType::Enum));
            ec.mask = u"cp%num%%ext%"_s;
            ec.digits = 1;
            toC.perform(fc, Op::Rename);
            options().copy = false;
            CHECK_EQ(QFile::exists(d7 + u"c.txt"_s) && QFile::exists(d7 + u"cp1.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QString::number(jc.size()), u"1"_s);
            CHECK_EQ(jc.passes().back().moves.front().copy ? u"y"_s : u"n"_s, u"y"_s);
            Journal jd;  // the flag survives the file on disk
            CHECK_EQ(jd.fromJson(jc.toJson()) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(jd.passes().back().moves.front().copy ? u"y"_s : u"n"_s, u"y"_s);

            QFile edit(d7 + u"cp1.txt"_s);  // changed since: kept, the pass stays
            CHECK_EQ(edit.open(QIODevice::Append) ? u"y"_s : u"n"_s, u"y"_s);
            edit.write("more");
            edit.close();
            CHECK_EQ(QString::number(fc.undoPasses(1)), u"0"_s);
            CHECK_EQ(QFile::exists(d7 + u"cp1.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QString::number(jc.size()), u"1"_s);

            // an unchanged copy is deleted
            touch(d7 + u"e.txt"_s);
            options().copy = true;
            FileList fe;
            Journal je;
            fe.setJournal(&je);
            fe.add(d7 + u"e.txt"_s).position = 0;
            ActionList toE;
            auto& ee = static_cast<ActionEnum&>(toE.add(ActionType::Enum));
            ee.mask = u"ec%num%%ext%"_s;
            ee.digits = 1;
            toE.perform(fe, Op::Rename);
            options().copy = false;
            CHECK_EQ(QFile::exists(d7 + u"ec1.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(QString::number(fe.undoPasses(1)), u"1"_s);
            CHECK_EQ(QFile::exists(d7 + u"e.txt"_s) && !QFile::exists(d7 + u"ec1.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
            CHECK_EQ(fe.at(0).fileName(), u"e.txt"_s);  // the entry is the original again
        }

        // A `-q` run writes the history file while a window is open: each side takes in the passes of the other
        {
            QTemporaryDir t8;
            const QString d8 = t8.path() + u'/';
            for (const char* n : {"m.txt", "n.txt"}) {
                touch(d8 + QString::fromLatin1(n));
            }
            Journal window, quiet;  // both start from the same (empty) history file
            FileList fw, fq;
            fw.setJournal(&window);
            fq.setJournal(&quiet);
            fw.add(d8 + u"m.txt"_s).position = 0;
            fq.add(d8 + u"n.txt"_s).position = 0;
            ActionList toW, toQ;
            auto& ew = static_cast<ActionEnum&>(toW.add(ActionType::Enum));
            ew.mask = u"w%num%%ext%"_s;
            ew.digits = 1;
            auto& eqq = static_cast<ActionEnum&>(toQ.add(ActionType::Enum));
            eqq.mask = u"q%num%%ext%"_s;
            eqq.digits = 1;
            toW.perform(fw, Op::Rename);
            toQ.perform(fq, Op::Rename);
            CHECK_EQ(QString::number(window.mergeFromJson(quiet.toJson())), u"1"_s);  // the window learns the pass of the -q run
            CHECK_EQ(QString::number(window.size()), u"2"_s);
            CHECK_EQ(QString::number(window.mergeFromJson(quiet.toJson())), u"0"_s);  // a second time: nothing new
            CHECK_EQ(QString::number(quiet.mergeFromJson(window.toJson())), u"1"_s);  // and the other way round
            CHECK_EQ(QString::number(quiet.size()), u"2"_s);
            CHECK_EQ(QString::number(window.mergeFromJson("not json")), u"0"_s);
            CHECK_EQ(QString::number(window.size()), u"2"_s);
            const QByteArray both = window.toJson();
            CHECK_EQ(QString::number(window.mergeFromJson(both)), u"0"_s);

            // a pass undone here is not brought back by the older content of the file
            CHECK_EQ(QString::number(fw.undoPasses(1, {}, window.passes().back().session)), u"1"_s);
            CHECK_EQ(QString::number(window.size()), u"1"_s);
            CHECK_EQ(QString::number(window.mergeFromJson(both)), u"0"_s);
            CHECK_EQ(QString::number(window.size()), u"1"_s);
        }
    }

    ActionList upper;  // a.txt -> A.TXT must work although the volume is case-insensitive
    static_cast<ActionCase&>(upper.add(ActionType::Case)).caseType = 2;
    static_cast<ActionCase&>(upper.at(0)).includeExt = true;
    upper.perform(files, Op::Rename);
    CHECK_EQ(files.at(0).fileName(), u"A.TXT"_s);
    CHECK_EQ(files.at(0).status() == State::Ok ? u"ok"_s : files.at(0).description(), u"ok"_s);

    {  // a file flagged hidden is left alone while skipHidden is on, and renamed when it is off
        const QString hp = dir + u"h.txt"_s;
        touch(hp);
        FileList hf;
        hf.add(hp).hidden = true;
        ActionList lo;
        static_cast<ActionCase&>(lo.add(ActionType::Case)).caseType = 2;
        lo.perform(hf, Op::Rename);
        CHECK_EQ(hf.at(0).fileName(), u"h.txt"_s);
        options().skipHidden = false;
        lo.perform(hf, Op::Rename);
        options().skipHidden = true;
        CHECK_EQ(hf.at(0).fileName() != u"h.txt"_s ? u"renamed"_s : u"kept"_s, u"renamed"_s);
    }

    const QString xml = dir + u"batch.xml"_s;
    ActionList mixed;
    static_cast<ActionStringRepl&>(mixed.add(ActionType::StringRepl)).search = u"\u00e9 & <x>"_s;
    static_cast<ActionFromList&>(mixed.add(ActionType::FromList)).listContents = u"one\ntwo"_s;
    CHECK_EQ(mixed.save(xml) ? u"ok"_s : u"bad"_s, u"ok"_s);
    ActionList again;
    CHECK_EQ(again.load(xml) ? u"ok"_s : u"bad"_s, u"ok"_s);
    CHECK_EQ(QString::number(again.size()), u"2"_s);
    CHECK_EQ(again.at(0).description(), mixed.at(0).description());
    CHECK_EQ(again.at(1).description(), mixed.at(1).description());
    CHECK_EQ(static_cast<ActionFromList&>(again.at(1)).listContents, u"one\ntwo"_s);

    {  // hasExplicitExt & maybeKeepExt: dots inside base names or tags must not suppress extension preservation
        CHECK_EQ(hasSourceExt(u"site.webmanifest"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(hasSourceExt(u"dir.x/.gitignore"_s) ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(hasSourceExt(u"a."_s) ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(hasExplicitExt(u"song.mp3"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(hasExplicitExt(u"v2.beta.jpg"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(hasExplicitExt(u"a.txt"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(hasExplicitExt(u"archive.7z"_s) ? u"y"_s : u"n"_s, u"y"_s);
        CHECK_EQ(hasExplicitExt(u"Mr. Brightside"_s) ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(hasExplicitExt(u"v2.beta_001"_s) ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(hasExplicitExt(u"2026.12.16"_s) ? u"y"_s : u"n"_s, u"n"_s);
        CHECK_EQ(hasExplicitExt(u".gitignore"_s) ? u"y"_s : u"n"_s, u"n"_s);

        options().keepExtIfOmitted = true;
        {
            ActionEnum enumKeep;
            enumKeep.mask = u"%name%_%num%"_s;
            enumKeep.startAt = 1;
            enumKeep.digits = 3;
            FileList fl;
            fl.add(u"/data/v2.beta.jpg"_s);
            enumKeep.perform(fl, Op::Preview);
            CHECK_EQ(fl.at(0).preview, u"v2.beta_001.jpg"_s);

            enumKeep.mask = u"%name%"_s;
            fl.at(0).initBeforeJob();
            enumKeep.perform(fl, Op::Preview);
            CHECK_EQ(fl.at(0).preview, u"v2.beta.jpg"_s);

            enumKeep.mask = u"%name%.webmanifest"_s;
            CHECK_EQ(enumKeep.makeNewName(u"a.jpg"_s, false), u"a.webmanifest"_s);

            enumKeep.mask = u"%name%.txt"_s;
            fl.at(0).initBeforeJob();
            enumKeep.perform(fl, Op::Preview);
            CHECK_EQ(fl.at(0).preview, u"v2.beta.txt"_s);

            enumKeep.mask = u"%name%%ext%"_s;
            fl.at(0).initBeforeJob();
            enumKeep.perform(fl, Op::Preview);
            CHECK_EQ(fl.at(0).preview, u"v2.beta.jpg"_s);
        }
        {
            QTemporaryDir md;
            auto makeMp3 = [&](const QString& fname, const QByteArray& title) {
                QByteArray v1(128, '\0');
                v1.replace(0, 3, "TAG");
                v1.replace(3, qMin<qsizetype>(30, title.size()), title.left(30));
                const QString p = md.filePath(fname);
                QFile f(p);
                if (f.open(QIODevice::WriteOnly)) {
                    f.write(v1);
                }
                return p;
            };
            ActionMP3 mp3;
            mp3.mask = u"%title%"_s;
            CHECK_EQ(mp3.makeNewName(makeMp3(u"song.mp3"_s, "Mr. Brightside"), false), u"Mr. Brightside.mp3"_s);
            CHECK_EQ(mp3.makeNewName(makeMp3(u"dre.mp3"_s, "Dr.Dre"), false), u"Dr.Dre.mp3"_s);
        }
        options().keepExtIfOmitted = false;
    }
    {  // ActionRandom method 3 with a single-character pool must not hang once lengths 1..64 are exhausted
        ActionRandom r;
        r.method = 3;
        r.useDigits = false;
        r.useLower = false;
        r.useUpper = false;
        r.custom = u"a"_s;
        r.length = 1;
        r.mask = u"%random%%ext%"_s;
        FileList fl;
        for (int i = 0; i < 70; ++i) {
            fl.add(u"/data/f%1.txt"_s.arg(i));
        }
        r.perform(fl, Op::Preview);
        int okCount = 0, refusedCount = 0;
        for (size_t i = 0; i < fl.size(); ++i) {
            if (!fl.at(i).preview.isEmpty()) {
                ++okCount;
            } else if (fl.at(i).status() == State::Info) {
                ++refusedCount;
            }
        }
        CHECK_EQ(QString::number(okCount), u"64"_s);
        CHECK_EQ(QString::number(refusedCount), u"6"_s);
    }
    {  // FileList::removeIds batch removal keeps remaining order, byId, and path index intact
        QTemporaryDir rd;
        const QString d = rd.path() + u'/';
        FileList fl;
        QList<quint64> ids;
        for (int i = 0; i < 5; ++i) {
            const QString p = d + u"f%1.txt"_s.arg(i);
            touch(p);
            ids << fl.add(p).id();
        }
        fl.removeIds({ids[0], ids[2], ids[4]});
        CHECK_EQ(QString::number(fl.size()), u"2"_s);
        CHECK_EQ(fl.at(0).fileName() + u","_s + fl.at(1).fileName(), u"f1.txt,f3.txt"_s);
        CHECK_EQ(QString::number(fl.byId(ids[0]) == nullptr && fl.byId(ids[2]) == nullptr && fl.byId(ids[4]) == nullptr), u"1"_s);
        CHECK_EQ(QString::number(fl.byId(ids[1]) != nullptr && fl.byId(ids[3]) != nullptr), u"1"_s);
        // verify path index still finds remaining files after rename + undo
        Journal j;
        fl.setJournal(&j);
        ActionList al;
        static_cast<ActionCase&>(al.add(ActionType::Case)).caseType = 2;
        al.perform(fl, Op::Rename);
        CHECK_EQ(fl.at(0).fileName(), u"F1.txt"_s);
        CHECK_EQ(QString::number(fl.undoPasses(1)), u"1"_s);
        CHECK_EQ(fl.at(0).fileName(), u"f1.txt"_s);
    }
    {  // cached regex / multstr replacement must invalidate lazily when fields change between makeNewName() calls
        ActionRegexp re;
        re.expr = u"foo"_s;
        re.repl = u"bar"_s;
        CHECK_EQ(re.makeNewName(u"/d/foo.txt"_s, false), u"bar.txt"_s);
        re.expr = u"bar"_s;
        re.repl = u"baz"_s;
        CHECK_EQ(re.makeNewName(u"/d/bar.txt"_s, false), u"baz.txt"_s);

        ActionMultstrRepl mr;
        mr.setChars = u"a\tX\n"_s;
        CHECK_EQ(mr.makeNewName(u"/d/ab.txt"_s, false), u"Xb.txt"_s);
        mr.setChars = u"b\tY\n"_s;
        CHECK_EQ(mr.makeNewName(u"/d/ab.txt"_s, false), u"aY.txt"_s);

        ActionStringRepl sr;
        sr.wildcards = true;
        sr.search = u"a?c"_s;
        sr.replace = u"Z"_s;
        CHECK_EQ(sr.makeNewName(u"/d/axc.txt"_s, false), u"Z.txt"_s);
        sr.search = u"x?z"_s;
        CHECK_EQ(sr.makeNewName(u"/d/xyz.txt"_s, false), u"Z.txt"_s);
    }

    duplicatesCheck();
    nameLengthCheck();
    filterCheck();
    dateCheck();

    std::printf(failures ? "%d FAILURE(S)\n" : "all core checks passed\n", failures);
    return failures ? 1 : 0;
}
