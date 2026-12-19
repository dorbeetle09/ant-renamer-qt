// A new name the destination cannot hold (#88): the check says why, a rename refuses it with a clear text,
// and shortenLongNames cuts the end of the base name while keeping the extension and any duplicate sequence suffix.
// Included by test_core.cpp after CHECK_EQ and touch().
#include <QTemporaryDir>

static void nameLengthCheck() {
    const QString dir = QDir::tempPath() + u'/';  // any existing folder: the limit is the one of its file system
    auto reason = [&](const QString& name) { return nameTooLongReason(dir + name); };

    CHECK_EQ(reason(QString(254, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"too long"_s);  // 258 bytes
    CHECK_EQ(reason(QString(251, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);      // 255 bytes
    CHECK_EQ(reason(QString(252, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"too long"_s);  // 256 bytes
#ifndef Q_OS_WIN
    // 3 bytes per character: 85 characters fit in 255 bytes, 86 do not (on Windows the limit counts characters, they all fit)
    CHECK_EQ(reason(QString(85, QChar(0x6F22))).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);
    CHECK_EQ(reason(QString(86, QChar(0x6F22))), u"name too long (258 bytes, limit 255)"_s);
#else
    CHECK_EQ(reason(QString(256, QChar(0x6F22))), u"name too long (256 characters, limit 255)"_s);
    CHECK_EQ(reason(QString(255, QChar(0x6F22))).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);
#endif

    // the rename says why instead of the system text, and leaves the file where it was
    QTemporaryDir td;
    const QString d = td.path() + u'/';
    touch(d + u"short.txt"_s);
    File f(d + u"short.txt"_s);
    const bool ok = f.rename(QString(300, u'a'));
    CHECK_EQ(ok ? u"renamed"_s : u"refused"_s, u"refused"_s);
    CHECK_EQ(f.status() == State::Error ? u"error"_s : u"other"_s, u"error"_s);
    CHECK_EQ(f.description().contains(u"name too long (300 bytes, limit"_s) || f.description().contains(u"name too long (300 characters, limit"_s)
                 ? u"clear"_s
                 : f.description(),
             u"clear"_s);
    CHECK_EQ(QFileInfo::exists(d + u"short.txt"_s) ? u"still there"_s : u"gone"_s, u"still there"_s);

    // shortenLongNames: cuts the end of the base name and keeps the extension; off by default, nothing changes
    auto fits = [&](const QString& n) { return nameTooLongReason(dir + n).isEmpty() ? u"fits"_s : u"too long"_s; };
    const QString longTxt = QString(300, u'a') + u".txt"_s;
    options().shortenLongNames = false;
    CHECK_EQ(shortenedName(dir, longTxt, false) == longTxt ? u"same"_s : u"changed"_s, u"same"_s);
    options().shortenLongNames = true;
    QString cut = shortenedName(dir, longTxt, false);
    CHECK_EQ(fits(cut), u"fits"_s);
    CHECK_EQ(cut.endsWith(u".txt"_s) && cut.startsWith(QString(200, u'a')) ? u"kept"_s : cut, u"kept"_s);
    CHECK_EQ(shortenedName(dir, u"court.txt"_s, false), u"court.txt"_s);  // fits: untouched
    // a folder part is kept, and only the last component is cut
    CHECK_EQ(shortenedName(dir, u"sub/"_s + longTxt, false).startsWith(u"sub/aaa"_s) ? u"ok"_s : u"bad"_s, u"ok"_s);
    // a character outside the BMP (two UTF-16 units) is cut whole, never in the middle
    const QString emoji = QString::fromUcs4(U"😀").repeated(200) + u".png"_s;
    cut = shortenedName(dir, emoji, false);
    bool paired = true;
    for (qsizetype i = 0; i < cut.size(); ++i) {
        if (cut.at(i).isHighSurrogate()) {
            paired = paired && i + 1 < cut.size() && cut.at(i + 1).isLowSurrogate();
            ++i;
        } else if (cut.at(i).isLowSurrogate()) {
            paired = false;
        }
    }
    CHECK_EQ(paired && cut.endsWith(u".png"_s) ? u"whole"_s : u"broken"_s, u"whole"_s);
    CHECK_EQ(fits(cut), u"fits"_s);
    // a folder has no extension to keep (unless the option says so), a trailing space or dot is dropped
    cut = shortenedName(dir, QString(300, u'd') + u".v2"_s, true);
    CHECK_EQ(fits(cut), u"fits"_s);
    CHECK_EQ(cut.endsWith(u".v2"_s) ? u"ext kept"_s : u"cut"_s, u"cut"_s);
    cut = shortenedName(dir, QString(254, u'a') + u" . "_s + u".txt"_s, false);
    CHECK_EQ(cut.endsWith(u" .txt"_s) || cut.endsWith(u"..txt"_s) ? u"trailing"_s : u"clean"_s, u"clean"_s);

    // two names that become identical once cut are numbered (default: _000, _001), and the number is never the part that is cut
    {
        std::vector<DupItem> items{{dir, shortenedName(dir, QString(300, u'q') + u".jpg"_s, false), dir + u"s1.jpg"_s},
                                   {dir, shortenedName(dir, QString(300, u'q') + u".jpg"_s, false), dir + u"s2.jpg"_s}};
        numberDuplicates(items);
        CHECK_EQ(items[0].name != items[1].name ? u"distinct"_s : u"same"_s, u"distinct"_s);
        CHECK_EQ(fits(items[0].name) + u"/"_s + fits(items[1].name), u"fits/fits"_s);
        CHECK_EQ(items[0].name.endsWith(u"_000.jpg"_s) && items[1].name.endsWith(u"_001.jpg"_s) ? u"numbered"_s : items[0].name.right(12),
                 u"numbered"_s);
    }

    // custom multi-byte separator and digit width: shortened names still fit after adding the configured suffix
    {
        const QString emDash = QString(QChar(0x2014));  // 3 bytes in UTF-8, 1 UTF-16 unit
        options().dupSeparator = emDash;
        options().dupStart = 1;
        options().dupDigits = 4;
        std::vector<DupItem> items{{dir, shortenedName(dir, QString(300, u'r') + u".jpg"_s, false), dir + u"m1.jpg"_s},
                                   {dir, shortenedName(dir, QString(300, u'r') + u".jpg"_s, false), dir + u"m2.jpg"_s}};
        numberDuplicates(items);
        CHECK_EQ(items[0].name != items[1].name ? u"distinct"_s : u"same"_s, u"distinct"_s);
        CHECK_EQ(fits(items[0].name) + u"/"_s + fits(items[1].name), u"fits/fits"_s);
        CHECK_EQ(items[0].name.endsWith(emDash + u"0001.jpg"_s) && items[1].name.endsWith(emDash + u"0002.jpg"_s)
                     ? u"numbered"_s
                     : items[0].name.right(12),
                 u"numbered"_s);
        options().dupSeparator = u"_"_s;
        options().dupStart = 0;
        options().dupDigits = 3;
    }

    options().shortenLongNames = false;
}
