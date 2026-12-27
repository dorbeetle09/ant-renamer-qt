#include "ren_actions.h"

#include "ren_exif.h"
#include "ren_format.h"
#include "ren_path.h"

#include <QCollator>
#include <QCryptographicHash>
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QSet>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSaveFile>
#include <QThread>
#include <QTimeZone>
#include <QUuid>
#include <QXmlStreamReader>

#include <algorithm>
#include <array>
#include <climits>

using namespace Qt::StringLiterals;

namespace ren {

namespace {

// --- Pascal string semantics (1-based, forgiving about out-of-range) ---
QString pasCopy(const QString& s, int idx, int count = INT_MAX) {
    if (idx < 1) {
        idx = 1;
    }
    if (count <= 0 || idx > s.size()) {
        return {};
    }
    return s.mid(idx - 1, count);
}
void pasDelete(QString& s, int idx, int count) {
    if (idx < 1 || idx > s.size() || count <= 0) {
        return;
    }
    s.remove(idx - 1, count);
}
void pasInsert(const QString& what, QString& s, int idx) {
    s.insert(qBound(1, idx, int(s.size()) + 1) - 1, what);
}

qint64 tickCount() {
    return QDateTime::currentMSecsSinceEpoch() & 0xFFFFFFFF;
}

// Characters that cannot appear in a Windows file name; empty stays empty. NUL is dropped (the system would cut the
// name there and the file would lose its extension) and the other control characters become a dash.
QString validateFileName(QString s) {
    s.remove(QChar(0));
    for (QChar& c : s) {
        if (c.unicode() < 0x20 || c.unicode() == 0x7F || c == u'\\' || c == u':' || c == u'/' || c == u'*' || c == u'<' ||
            c == u'>' || c == u'|') {
            c = u'-';
        } else if (c == u'"') {
            c = u'\'';
        } else if (c == u'?') {
            c = u'.';
        }
    }
    return s;
}

int countFolderContents(const QString& folder, bool countFolders, bool countFiles, bool recursive) {
    int n = 0;
    const auto list = QDir(folder).entryInfoList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
    for (const QFileInfo& fi : list) {
        if (fi.isDir()) {
            if (countFolders) {
                ++n;
            }
            if (recursive) {
                n += countFolderContents(fi.absoluteFilePath() + u'/', countFolders, countFiles, true);
            }
        } else if (countFiles) {
            ++n;
        }
    }
    return n;
}

// The name of `fn` with `ext` (without its dot) as extension; no dot at all when `ext` is empty.
QString withExt(const QString& fn, const QString& ext) {
    return changeFileExt(extractFileName(fn), ext.isEmpty() ? QString() : u'.' + ext);
}

// Appends the original extension of `fn` when Options::keepExtIfOmitted is on and the mask did not supply one.
// An extension-like tail in `r` only counts as explicit when it already matches the original extension or appears
// literally in `mask`, so dots inside base names or tags ("Mr. Brightside", "v2.beta") never suppress preservation.
QString maybeKeepExt(QString r, const QString& fn, bool plainFolder, bool usedExt, const QString& mask = {}) {
    if (!options().keepExtIfOmitted || plainFolder || usedExt || r.isEmpty()) {
        return r;
    }
    const QString origExt = extractFileExt(fn);
    if (origExt.isEmpty() || r.endsWith(origExt, Qt::CaseInsensitive)) {
        return r;
    }
    const QString suffix = extractFileExt(r);
    const bool literalSuffix = !suffix.isEmpty() && mask.endsWith(suffix, Qt::CaseInsensitive);
    const bool explicitInMask = hasExplicitExt(r, literalSuffix) && (mask.isEmpty() || mask.contains(suffix, Qt::CaseInsensitive));
    if (!explicitInMask) {
        r += origExt;
    }
    return r;
}

QString padNum(int v, int digits) {  // Delphi '%.Nd'
    QString s = QString::number(qAbs(qint64(v)));
    while (s.size() < digits) {
        s.prepend(u'0');
    }
    return v < 0 ? u'-' + s : s;
}

// Delphi UpperCase only maps ASCII; the "locale" option switches to full Unicode mapping.
QChar mapCase(QChar c, bool upper, bool unicode) {
    if (!unicode && c.unicode() > 127) {
        return c;
    }
    return upper ? c.toUpper() : c.toLower();
}
QString mapCase(const QString& s, bool upper, bool unicode) {
    QString r = s;
    for (QChar& c : r) {
        c = mapCase(c, upper, unicode);
    }
    return r;
}

// Same defaults as TRegExpr: case-insensitive, '.' matches newlines.
QRegularExpression makeRegex(const QString& e) {
    return QRegularExpression(e, QRegularExpression::CaseInsensitiveOption | QRegularExpression::DotMatchesEverythingOption);
}

QString expandTemplate(const QString& t, const QRegularExpressionMatch& m) {
    QString out;
    for (int i = 0; i < t.size(); ++i) {
        const QChar c = t[i];
        if (c == u'$' && i + 1 < t.size()) {
            const QChar n = t[i + 1];
            if (n == u'&') {
                out += m.captured(0);
                ++i;
                continue;
            }
            if (n.isDigit()) {
                out += m.captured(n.digitValue());
                ++i;
                continue;
            }
            if (n == u'{') {
                int e = t.indexOf(u'}', i + 2);
                bool ok = false;
                int g = e > 0 ? t.mid(i + 2, e - i - 2).toInt(&ok) : 0;
                if (ok) {
                    out += m.captured(g);
                    i = e;
                    continue;
                }
            }
        } else if (c == u'\\' && i + 1 < t.size()) {
            const QChar n = t[i + 1];
            out += n == u'n' ? QChar(u'\n') : n == u't' ? QChar(u'\t') : n;
            ++i;
            continue;
        }
        out += c;
    }
    return out;
}

// Size or checksum of the file; empty for a folder or an unreadable file. The file is read only when the tag is used.
QString fileTagValue(const QString& tag, const QString& path) {
    QFile f(path);
    if (QFileInfo(path).isDir() || !f.open(QIODevice::ReadOnly)) {
        return {};
    }
    if (tag == u"size") {
        return QString::number(f.size());
    }
    if (tag == u"crc32") {
        static const auto table = [] {
            std::array<quint32, 256> t{};
            for (quint32 i = 0; i < 256; ++i) {
                quint32 c = i;
                for (int k = 0; k < 8; ++k) {
                    c = c & 1 ? 0xEDB88320u ^ (c >> 1) : c >> 1;
                }
                t[i] = c;
            }
            return t;
        }();
        quint32 crc = 0xFFFFFFFFu;
        while (!f.atEnd()) {
            for (const char b : f.read(1 << 16)) {
                crc = table[(crc ^ quint8(b)) & 0xFF] ^ (crc >> 8);
            }
        }
        return QString::number(~crc, 16).rightJustified(8, u'0');
    }
    QCryptographicHash h(tag == u"md5" ? QCryptographicHash::Md5 : QCryptographicHash::Sha1);
    return h.addData(&f) ? QString::fromLatin1(h.result().toHex()) : QString();
}

// A name whose UTF-8 bytes were read as ISO-8859-1 ("CafÃ©" -> "Café"). A name that does not round-trip (a real "é" in
// Latin-1 is not valid UTF-8, a character above U+00FF cannot come from Latin-1) is returned as it is.
QString repairUtf8(const QString& s) {
    for (const QChar c : s) {
        if (c.unicode() > 0xFF) {
            return s;
        }
    }
    const QByteArray bytes = s.toLatin1();
    const QString r = QString::fromUtf8(bytes);
    return r.toUtf8() == bytes ? r : s;  // the round trip fails on bytes that are not valid UTF-8
}

// Number as letters, like the columns of a spreadsheet: 1 = A, 26 = Z, 27 = AA, 28 = AB. Below 1 there is no letter: "".
QString letterNum(int v, bool upper) {
    QString r;
    for (qint64 n = v; n > 0; n = (n - 1) / 26) {
        r.prepend(QChar(char16_t((upper ? u'A' : u'a') + (n - 1) % 26)));
    }
    return r;
}

struct A {
    const char* key;
    QString val;
    A(const char* k, const QString& v) : key(k), val(v) {}
    A(const char* k, bool b) : key(k), val(b ? u"True"_s : u"False"_s) {}
    A(const char* k, int n) : key(k), val(QString::number(n)) {}
};
void begin(QXmlStreamWriter& w, const char* name, std::initializer_list<A> attrs) {
    w.writeStartElement(QString::fromLatin1(name));
    for (const A& a : attrs) {
        w.writeAttribute(QString::fromLatin1(a.key), a.val);
    }
}
void cdataChild(QXmlStreamWriter& w, const char* name, const QString& text) {
    w.writeStartElement(QString::fromLatin1(name));
    w.writeCDATA(text);
    w.writeEndElement();
}

QStringList splitLines(const QString& s) {
    QStringList l = s.split(QRegularExpression(u"\r\n|\n|\r"_s));
    if (!l.isEmpty() && l.last().isEmpty()) {
        l.removeLast();  // TStringList.Text drops the trailing empty line
    }
    return l;
}

}  // namespace

// --- XmlElem ---
int XmlElem::num(const QString& k, int def) const {
    bool ok = false;
    int v = attrs.value(k).toInt(&ok);
    return ok ? v : def;
}
bool XmlElem::flag(const QString& k, bool def) const {
    if (!attrs.contains(k)) {
        return def;
    }
    const QString v = attrs.value(k).trimmed().toLower();
    return v == u"true" || v == u"1" || v == u"-1" || v == u"yes";
}

// --- Action (base) ---
QString Action::description() const {
    return tr("Do nothing");
}

bool Action::getTag(const QString& tag, QString& value) {
    value.clear();
    if (tag == u"name") {
        value = changeFileExt(extractFileName(fileName_), QString());
        return true;
    }
    if (tag == u"ext") {
        if (!plainFolder()) {
            value = extractFileExt(fileName_);
        }
        return true;
    }
    if (tag.startsWith(u"folder")) {
        QString cur = fileName_;
        const QString nStr = tag.mid(6);
        int n = nStr == u"N" ? 1 : nStr.toInt();
        if (n < 0) {
#ifdef Q_OS_WIN
            if (cur.startsWith(u"\\\\")) {
                cur.remove(0, 2);
            }
#else
            if (cur.startsWith(u'/')) {
                cur.remove(0, 1);
            }
#endif
            for (; n < 0; ++n) {  // Split(cur, sep, value, cur): value = before first separator, cur = rest
                int p = cur.indexOf(kSep);
                if (p < 0) {  // the path ran out of folders: the value stays empty, whatever N is (a huge N must not loop)
                    value.clear();
                    break;
                }
                value = cur.left(p);
                cur = cur.mid(p + 1);
            }
            value.remove(u':');
        } else {
            for (; n > 0; --n) {
                const QString parent = excludeTrailingBackslash(extractFilePath(cur));
                if (parent == cur) {  // the root (or nothing) is reached: going up no further, whatever N is
                    break;
                }
                cur = parent;
            }
            value = extractFileName(cur);
        }
        return true;
    }
    if (tag == u"size" || tag == u"crc32" || tag == u"md5" || tag == u"sha1") {
        value = fileTagValue(tag, sourcePath());
        return true;
    }
    if (tag.startsWith(u"count")) {
        value = QString::number(countFolderContents(includeTrailingBackslash(fileName_), !tag.startsWith(u"countfiles"),
                                                    !tag.startsWith(u"countfolders"), tag.endsWith(u'r')));
        return true;
    }
    return false;
}

QString Action::makeNewName(const QString& fileName, bool isFolder) {
    fileName_ = fileName;
    isFolder_ = isFolder;
    return {};
}

void Action::setInfo(const QString& what) {
    lastError_.description = tr("%1 was not renamed : %2").arg(fileName_, what);
    lastError_.status = State::Info;
}

// Maps each lowercased sidecar path in `list` to {picture, candidate index} in O(n).
// The picture renames its sidecar (.xmp, .dop, RAW...), so the sidecar must not be renamed on its own.
static QHash<QString, std::pair<const File*, int>> buildSidecarMap(FileList& list) {
    QHash<QString, std::pair<const File*, int>> map;
    if (!options().renameSidecar || options().copy) {
        return map;
    }
    for (size_t i = 0; i < list.size(); ++i) {
        const File& g = list.at(i);
        if (g.isFolder()) {
            continue;
        }
        const QStringList c = sidecarCandidates(g.filePath(), sidecarExtensions());
        for (int k = 0; k < c.size(); ++k) {
            const QString key = QDir::fromNativeSeparators(c[k]).toLower();
            if (!map.contains(key)) {
                map.insert(key, {&g, k});
            }
        }
    }
    return map;
}

// Time of the shot in ms: EXIF date + sub-seconds, else the modification date of the file.
static qint64 shotMs(const QString& path) {
    QMap<QString, QString> t;
    if (readExif(path, t)) {
        QString v = t.value(u"DateTimeOriginal"_s);
        if (v.isEmpty()) {
            v = t.value(u"DateTime"_s);
        }
        const QDateTime d = QDateTime::fromString(v, u"yyyy:MM:dd HH:mm:ss"_s);
        if (d.isValid()) {
            return d.toMSecsSinceEpoch() + t.value(u"SubSecTimeOriginal"_s).leftJustified(3, u'0').left(3).toInt();
        }
    }
    return QFileInfo(path).lastModified().toMSecsSinceEpoch();
}

void numberDuplicates(std::vector<DupItem>& items) {
    const Options& opt = options();
    const QString sep = validateFileName(opt.dupSeparator);
    const int startNum = qMax(0, opt.dupStart);
    const int minDigits = qBound(1, opt.dupDigits, 10);
    auto lc = [](const QString& s) { return QDir::fromNativeSeparators(s).toLower(); };
    QSet<QString> sources;  // current names of the batch: a number is never given to a name another file still has
    QHash<QString, QList<int>> groups;
    for (int i = 0; i < int(items.size()); ++i) {
        sources.insert(lc(items[i].source));
        if (!items[i].name.isEmpty()) {
            groups[lc(items[i].folder + changeFileExt(items[i].name, QString()))].append(i);
        }
    }
    auto busy = [&](const DupItem& it, const QString& name) {  // used by another file of the disk or of the batch
        const QString k = lc(it.folder + name);
        return k != lc(it.source) && (sources.contains(k) || QFileInfo::exists(it.folder + name));
    };
    QSet<QString> taken;  // final names (lower case) already assigned or kept unnumbered
    QStringList numbered;
    QStringList keys = groups.keys();
    keys.sort();  // same result whatever the order of the hash
    if (opt.dupAlways) {
        numbered = keys;
    } else {
        for (const QString& key : std::as_const(keys)) {
            const QList<int>& g = groups[key];
            QSet<QString> exts;
            bool need = false;
            for (int i : g) {
                const QString e = lc(extractFileExt(items[i].name));
                need = need || exts.contains(e) || busy(items[i], items[i].name);
                exts.insert(e);
            }
            if (need) {
                numbered << key;
            } else {
                for (int i : g) {
                    taken.insert(lc(items[i].folder + items[i].name));
                }
            }
        }
    }
    QCollator col;
    col.setNumericMode(true);
    col.setCaseSensitivity(Qt::CaseInsensitive);
    for (const QString& key : std::as_const(numbered)) {
        QHash<QString, QList<int>> byExt;
        for (int i : groups[key]) {
            byExt[lc(extractFileExt(items[i].name))].append(i);
        }
        QStringList exts = byExt.keys();
        exts.sort();
        for (const QString& e : std::as_const(exts)) {
            QList<int>& l = byExt[e];
            if (l.size() > 1) {
                QHash<int, qint64> when;
                when.reserve(l.size());
                for (int i : l) {
                    when[i] = shotMs(items[i].source);
                }
                std::stable_sort(l.begin(), l.end(), [&](int a, int b) {
                    if (when[a] != when[b]) {
                        return when[a] < when[b];
                    }
                    const int c = col.compare(extractFileName(items[a].source), extractFileName(items[b].source));
                    return c != 0 ? c < 0 : items[a].source < items[b].source;
                });
            }
            const qint64 maxNum = qint64(startNum) + qMax<qint64>(0, qint64(l.size()) - 1);
            const int width = qMax(minDigits, int(QString::number(maxNum).size()));
            qint64 n = startNum;
            for (int i : l) {
                DupItem& it = items[i];
                const QString base = changeFileExt(it.name, QString()), ext = extractFileExt(it.name);
                QString cand;
                // the numbers skip busy names per extension, so a picture and its RAW can differ if a name is busy
                do {
                    const QString suffix = sep + QString::number(n++).rightJustified(width, u'0');
                    cand = base + suffix + ext;
                    // too long (option "Shorten names"): the end of the base name goes, never the number, so the names stay distinct
                    // if the extension itself had to be cut, the number goes with it and the name is refused as too long
#ifdef Q_OS_WIN
                    const int reserve = int(suffix.size());
#else
                    const int reserve = int(suffix.toUtf8().size());
#endif
                    const QString cut = shortenedName(it.folder, base + ext, false, reserve);
                    if (cut != base + ext && cut.endsWith(ext)) {
                        cand = cut.left(cut.size() - ext.size()) + suffix + ext;
                    }
                } while (taken.contains(lc(it.folder + cand)) || busy(it, cand));
                taken.insert(lc(it.folder + cand));
                it.name = cand;
            }
        }
    }
}

void Action::perform(FileList& list, Op op, const Progress& progress) {
    lastError_ = Error{};
    if (op != Op::Revert) {
        init();
    }
    const auto sidecarMap = op != Op::Revert ? buildSidecarMap(list) : QHash<QString, std::pair<const File*, int>>{};
    auto findPicture = [&sidecarMap](const File& f, int& k) -> const File* {
        if (f.isFolder() || sidecarMap.isEmpty()) {
            return nullptr;
        }
        const auto it = sidecarMap.constFind(QDir::fromNativeSeparators(f.filePath()).toLower());
        if (it == sidecarMap.constEnd() || it.value().first == &f) {
            return nullptr;
        }
        k = it.value().second;
        return it.value().first;
    };
    auto isSidecar = [&findPicture](const File& f) {
        int k;
        return findPicture(f, k) != nullptr;
    };
    const bool dedup = op != Op::Revert && numbersDuplicates() && options().numberDuplicates;
    // A rename takes the files one by one, so the names of the whole action are worked out first: the files of a burst
    // would otherwise all get the same name and the later ones would be refused.
    struct Pre {
        QString name;
        Error err;
        bool done = false;
    };
    std::vector<Pre> pre;
    if (dedup && op == Op::Rename) {
        pre.resize(list.size());
        std::vector<DupItem> items;
        std::vector<size_t> at;
        for (size_t i = 0; i < list.size() && !stopFlag(); ++i) {
            File& f = list.at(i);
            if ((options().skipHidden && f.hidden) || isSidecar(f) || !f.exists()) {
                continue;
            }
            curFile_ = &f;
            lastError_ = Error{};
            pre[i].name = shortenedName(f.fileFolder(), makeNewName(f.filePath(), f.isFolder()), f.isFolder());
            pre[i].err = lastError_;
            pre[i].done = true;
            lastError_ = Error{};
            if (!f.isFolder() && !pre[i].name.isEmpty() && pre[i].err.status == State::NotRenamed) {
                items.push_back({f.fileFolder(), pre[i].name, f.filePath()});
                at.push_back(i);
            }
        }
        numberDuplicates(items);
        for (size_t k = 0; k < items.size(); ++k) {
            pre[at[k]].name = items[k].name;
        }
    }
    for (size_t i = 0; i < list.size(); ++i) {
        if (stopFlag()) {
            break;
        }
        File& f = list.at(i);
        curFile_ = &f;
        if (options().skipHidden && f.hidden) {
            continue;
        }
        if (op != Op::Revert && isSidecar(f)) {  // renamed with its picture (shown after the loop in a preview)
            if (progress) {
                progress(f, position, int(i));
            }
            continue;
        }
        if (op != Op::Preview) {
            QString newName;
            if (!f.exists()) {
                lastError_.description = tr("%1 was not renamed : %2").arg(f.filePath(), tr("Source file not found"));
                lastError_.status = State::Error;
            } else if (op == Op::Rename) {
                if (!pre.empty() && pre[i].done) {
                    newName = pre[i].name;
                    lastError_ = pre[i].err;
                } else {
                    newName = shortenedName(f.fileFolder(), makeNewName(f.filePath(), f.isFolder()), f.isFolder());
                }
            }
            if (lastError_.status != State::NotRenamed) {
                // a missing source is an error (counted, exit code 1 with -q); the other reasons (setInfo) only skip the file
                f.setError(lastError_.description, lastError_.status == State::Error ? State::Error : State::NotRenamed);
                lastError_ = Error{};
            } else if (op == Op::Rename) {
                f.rename(newName);
            } else {
                f.revert();
            }
        } else {
            f.setError(QString(), State::NotRenamed);
            if (f.preview.isEmpty()) {
                f.preview = f.fileName();
            }
            f.preview = shortenedName(f.fileFolder(), makeNewName(f.fileFolder() + f.preview, f.isFolder()), f.isFolder());
            // previews never report action errors (no text, so nothing in the log), but the row shows that the file is left alone
            f.setError(QString(), lastError_.status == State::Info ? State::Info : State::NotRenamed);
            if (lastError_.status == State::Info) {  // kept for --dry-run, not shown anywhere else
                const int k = lastError_.description.indexOf(u" : "_s);
                f.previewNote = k < 0 ? lastError_.description : lastError_.description.mid(k + 3);
            }
            lastError_ = Error{};
        }
        if (progress) {
            progress(f, position, int(i));
        }
    }
    if (op == Op::Preview && dedup) {
        std::vector<DupItem> items;
        std::vector<size_t> at;
        for (size_t i = 0; i < list.size(); ++i) {
            File& f = list.at(i);
            if (!f.isFolder() && !f.preview.isEmpty() && !(options().skipHidden && f.hidden) && !isSidecar(f)) {
                items.push_back({f.fileFolder(), f.preview, f.filePath()});
                at.push_back(i);
            }
        }
        numberDuplicates(items);
        for (size_t k = 0; k < items.size(); ++k) {
            File& f = list.at(at[k]);
            if (f.preview != items[k].name) {
                f.preview = items[k].name;
                if (progress) {
                    progress(f, position, int(at[k]));
                }
            }
        }
    }
    if (op == Op::Preview) {  // a sidecar shows the new name of its picture (its own metadata would not do for a RAW)
        for (size_t i = 0; i < list.size(); ++i) {
            File& f = list.at(i);
            int k;
            if (const File* g = findPicture(f, k)) {
                const QString pn = g->preview.isEmpty() ? g->fileName() : g->preview;
                // IMG.CR2.xmp keeps the whole name of its picture, IMG.xmp only its base name; the extension keeps its case
                // ponytail: a folder change of the picture is not shown
                const QString base = k % 4 >= 2 ? pn : QFileInfo(pn).completeBaseName();
                f.setError(QString(), State::NotRenamed);
                f.preview = base + u'.' + QFileInfo(f.fileName()).suffix();
                if (progress) {  // the files list was told about this file before its preview was known
                    progress(f, position, int(i));
                }
            }
        }
    }
    curFile_ = nullptr;
    finish();
}

// --- ChangeExt ---
QString ActionChangeExt::description() const {
    if (noReplace) {
        return newExtension.isEmpty() ? tr("Do nothing") : tr("Append extension \"%1\"").arg(newExtension);
    }
    return newExtension.isEmpty() ? tr("Remove extension") : tr("Change extension to \"%1\"").arg(newExtension);
}
QString ActionChangeExt::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r = extractFileName(fn);
    if (plainFolder()) {
        return r;
    }
    return noReplace ? r + newExtension : changeFileExt(r, newExtension);
}
void ActionChangeExt::save(QXmlStreamWriter& w) const {
    begin(w, "ChangeExt", {{"NewExt", newExtension}, {"NoReplace", noReplace}});
    w.writeEndElement();
}
void ActionChangeExt::load(const XmlElem& e) {
    newExtension = e.str("NewExt", "ext");
    noReplace = e.flag("NoReplace", false);
}

// --- StringRepl ---
QString ActionStringRepl::description() const {
    QString r = tr("Replace \"%1\" by \"%2\"").arg(search, replace);
    if (all) {
        r += tr(", replace all occurences");
    }
    if (caseSens) {
        r += tr(", case-sensitive");
    }
    if (wildcards) {
        r += tr(", with wildcards");
    }
    if (where == 1) {
        r += tr(", only at the beginning");
    } else if (where == 2) {
        r += tr(", only at the end");
    }
    if (onlyExt) {
        r += tr(", apply to extension instead of name");
    } else if (inclExt) {
        r += tr(", also apply to extension");
    }
    return r;
}
QString ActionStringRepl::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    const auto cs = caseSens ? Qt::CaseSensitive : Qt::CaseInsensitive;
    QString oldName;
    if (onlyExt) {
        if (plainFolder()) {
            return extractFileName(fn);
        }
        oldName = extractFileExt(fn).mid(1);
    } else if (inclExt || plainFolder()) {
        oldName = extractFileName(fn);
    } else {
        oldName = changeFileExt(extractFileName(fn), QString());
    }
    QString r = oldName;
    if (!search.isEmpty() && wildcards) {
        // '*' and '?' are wildcards, everything else is literal; the replacement stays literal.
        if (!wildcardReady_ || cachedWildcardSearch_ != search || cachedWildcardCase_ != caseSens ||
            cachedWildcardWhere_ != where) {
            QString pat;
            for (const QChar c : search) {
                pat += c == u'*' ? QStringLiteral(".*?") : c == u'?' ? QStringLiteral(".") : QRegularExpression::escape(c);
            }
            if (where == 1) {
                pat.prepend(u"\\A"_s);
            } else if (where == 2) {
                pat.append(u"\\z"_s);
            }
            cachedWildcardRe_ = QRegularExpression(
                pat, QRegularExpression::DotMatchesEverythingOption |
                         (caseSens ? QRegularExpression::NoPatternOption : QRegularExpression::CaseInsensitiveOption));
            cachedWildcardSearch_ = search;
            cachedWildcardCase_ = caseSens;
            cachedWildcardWhere_ = where;
            wildcardReady_ = true;
        }
        QString out;
        qsizetype last = 0;
        for (auto it = cachedWildcardRe_.globalMatch(r); it.hasNext();) {
            const auto m = it.next();
            if (m.capturedLength() == 0) {
                continue;  // "*" alone would match the empty string everywhere
            }
            out += r.mid(last, m.capturedStart() - last) + replace;
            last = m.capturedEnd();
            if (!all) {
                break;
            }
        }
        r = out + r.mid(last);
    } else if (!search.isEmpty() && where == 1) {
        if (r.startsWith(search, cs)) {
            r.replace(0, search.size(), replace);
        }
    } else if (!search.isEmpty() && where == 2) {
        if (r.endsWith(search, cs)) {
            r.replace(r.size() - search.size(), search.size(), replace);
        }
    } else if (!search.isEmpty()) {
        if (all) {
            r.replace(search, replace, cs);
        } else if (int p = r.indexOf(search, 0, cs); p >= 0) {
            r.replace(p, search.size(), replace);
        }
    }
    if (onlyExt) {
        return withExt(fn, r);
    }
    if (!inclExt && !plainFolder()) {
        r += extractFileExt(fn);
    }
    return r;
}
void ActionStringRepl::save(QXmlStreamWriter& w) const {
    begin(w, "StrRepl",
          {{"Search", search},
           {"Repl", replace},
           {"AllOccurences", all},
           {"CaseSensitive", caseSens},
           {"IncludeExt", inclExt},
           {"OnlyExt", onlyExt},
           {"Wildcards", wildcards},
           {"Where", where}});
    w.writeEndElement();
}
void ActionStringRepl::load(const XmlElem& e) {
    search = e.str("Search", "old");
    replace = e.str("Repl", "new");
    all = e.flag("AllOccurences", true);
    caseSens = e.flag("CaseSensitive", true);
    inclExt = e.flag("IncludeExt", false);
    onlyExt = e.flag("OnlyExt", false);
    wildcards = e.flag("Wildcards", false);
    where = qBound(0, e.num("Where", 0), 2);
}

// --- MultstrRepl ---
QString ActionMultstrRepl::description() const {
    QString r = tr("Replace multiple strings using set \"%1\"").arg(setName);
    if (includeExt) {
        r += tr(", also apply to extension");
    }
    if (caseSens) {
        r += tr(", case-sensitive");
    }
    if (repairEncoding) {
        r += tr(", repair UTF-8 names read as ISO-8859-1");
    }
    return r;
}
QString ActionMultstrRepl::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r = extractFileName(fn);
    const bool withExt = includeExt || plainFolder();
    if (!withExt) {
        r = changeFileExt(r, QString());
    }
    const auto cs = caseSens ? Qt::CaseSensitive : Qt::CaseInsensitive;
    if (repairEncoding) {
        r = repairUtf8(r);
    }
    if (!pairsReady_ || cachedSetChars_ != setChars) {
        cachedPairs_.clear();
        for (const QString& line : splitLines(setChars)) {
            const int tab = int(line.indexOf(u'\t'));
            if (tab > 0) {
                cachedPairs_.emplace_back(line.left(tab), line.mid(tab + 1));
            }
        }
        cachedSetChars_ = setChars;
        pairsReady_ = true;
    }
    for (const auto& [src, dst] : cachedPairs_) {
        r.replace(src, dst, cs);
    }
    if (!withExt) {
        r += extractFileExt(fn);
    }
    return r;
}
void ActionMultstrRepl::save(QXmlStreamWriter& w) const {
    begin(w, "MultstrRepl", {{"SetName", setName}, {"IncludeExt", includeExt}, {"CaseSensitive", caseSens}, {"RepairEncoding", repairEncoding}});
    cdataChild(w, "SetChars", setChars);
    w.writeEndElement();
}
void ActionMultstrRepl::load(const XmlElem& e) {
    setName = e.str("SetName", QString());
    includeExt = e.flag("IncludeExt", false);
    caseSens = e.flag("CaseSensitive", true);
    repairEncoding = e.flag("RepairEncoding", false);
    setChars = e.childText.value("SetChars");
}

// --- StringIns ---
QString ActionStringIns::description() const {
    QString r = tr("Insert \"%1\" at position %2").arg(newString).arg(pos);
    r += fromBegin ? tr(", from begin") : tr(", from end");
    if (ext) {
        r += tr(", apply to extension instead of name");
    }
    return r;
}
QString ActionStringIns::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r;
    if (!plainFolder()) {
        r = ext ? extractFileExt(fn).mid(1) : changeFileExt(extractFileName(fn), QString());
    } else {
        r = extractFileName(fn);
        if (ext) {
            return r;
        }
    }
    const int insPos = fromBegin ? pos + 1 : int(r.size()) - pos + 1;
    pasInsert(advancedFormat(newString, [this](auto& t, auto& v) { return getTag(t, v); }), r, insPos);
    if (!plainFolder()) {
        return ext ? withExt(fn, r) : r + extractFileExt(fn);
    }
    return r;
}
void ActionStringIns::save(QXmlStreamWriter& w) const {
    begin(w, "StrIns", {{"Str", newString}, {"Pos", pos}, {"FromBegin", fromBegin}, {"Ext", ext}});
    w.writeEndElement();
}
void ActionStringIns::load(const XmlElem& e) {
    newString = e.str("Str", "new");
    pos = qBound(0, e.num("Pos", 0), 1000);
    fromBegin = e.flag("FromBegin", true);
    ext = e.flag("Ext", false);
}

// --- MoveStr ---
QString ActionMoveStr::description() const {
    return tr("Move %1 characters from position %2%3, to position %4%5")
        .arg(count)
        .arg(fromPos)
        .arg(fromBegin ? tr(", from begin") : tr(", from end"))
        .arg(toPos)
        .arg(toBegin ? tr(", from begin") : tr(", from end"));
}
QString ActionMoveStr::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r = plainFolder() ? extractFileName(fn) : changeFileExt(extractFileName(fn), QString());
    int real = fromBegin ? fromPos + 1 : int(r.size()) - fromPos - count + 1;
    const QString moved = pasCopy(r, real, count);
    pasDelete(r, real, count);
    real = toBegin ? toPos + 1 : int(r.size()) - toPos + 1;
    pasInsert(moved, r, real);
    return plainFolder() ? r : r + extractFileExt(fn);
}
void ActionMoveStr::save(QXmlStreamWriter& w) const {
    begin(w, "MoveStr",
          {{"FromPos", fromPos}, {"FromBegin", fromBegin}, {"Count", count}, {"ToPos", toPos}, {"ToBegin", toBegin}});
    w.writeEndElement();
}
void ActionMoveStr::load(const XmlElem& e) {
    fromPos = qBound(0, e.num("FromPos", 0), 1000);
    fromBegin = e.flag("FromBegin", true);
    count = qBound(1, e.num("Count", 1), 1000);
    toPos = qBound(0, e.num("ToPos", 0), 1000);
    toBegin = e.flag("ToBegin", true);
}

// --- CharDel ---
QString ActionCharDel::description() const {
    QString r = tr("Delete %1 characters").arg(nbChar);
    switch (afterString) {
        case 1:
            r += tr(" after the string \"%1\"").arg(str);
            break;
        case 2:
            r += tr(" before the string \"%1\"").arg(str);
            break;
        default:
            r += tr(" at position %1").arg(pos);
            r += fromBegin ? tr(", from begin") : tr(", from end");
    }
    if (ext) {
        r += tr(", apply to extension instead of name");
    }
    return r;
}
QString ActionCharDel::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r;
    if (!plainFolder()) {
        r = ext ? extractFileExt(fn).mid(1) : changeFileExt(extractFileName(fn), QString());
    } else {
        r = extractFileName(fn);
        if (ext) {
            return r;
        }
    }
    const int found = r.indexOf(str) + 1;  // 1-based like Pos(); 0 = not found
    switch (afterString) {
        case 1:
            if (!str.isEmpty() && found > 0) {
                pasDelete(r, found + int(str.size()), nbChar);
            }
            break;
        case 2:
            if (!str.isEmpty() && found > 0) {
                int delPos = found - nbChar, delLen = nbChar;
                if (delPos < 1) {
                    delLen = nbChar - 1 + delPos;
                    delPos = 1;
                }
                pasDelete(r, delPos, delLen);
            }
            break;
        default:
            pasDelete(r, fromBegin ? pos + 1 : int(r.size()) - pos - nbChar + 1, nbChar);
    }
    if (!plainFolder()) {
        return ext ? withExt(fn, r) : r + extractFileExt(fn);
    }
    return r;
}
void ActionCharDel::save(QXmlStreamWriter& w) const {
    begin(w, "CharDel",
          {{"Nb", nbChar}, {"AfterString", afterString}, {"Pos", pos}, {"FromBegin", fromBegin}, {"Str", str}, {"Ext", ext}});
    w.writeEndElement();
}
void ActionCharDel::load(const XmlElem& e) {
    nbChar = qBound(1, e.num("Nb", 1), 1000);
    afterString = qBound(0, e.num("AfterString", 0), 2);
    pos = qBound(0, e.num("Pos", 0), 1000);
    fromBegin = e.flag("FromBegin", true);
    str = e.str("Str", "str");
    ext = e.flag("Ext", false);
}

// --- Enum ---
bool PairGroup::continues(const QString& fn) {
    const QFileInfo fi(fn);
    const QString k = (fi.absolutePath() + u'/' + fi.completeBaseName()).toLower();
    const QString e = fi.suffix().toLower();
    if (k == key && !exts.contains(e)) {
        exts << e;
        return true;
    }
    key = k;
    exts = {e};
    return false;
}
void Counter::step(const QString& fn, int start, int incr, bool restart, bool sharePairs) {
    if (restart) {
        const QString folder = extractFilePath(fn);
        if (folder != prevFolder) {
            cur = start;
            prevFolder = folder;
        }
    }
    if (sharePairs && group.continues(fn)) {
        cur -= incr;
    }
}
QString ActionEnum::description() const {
    return tr("Generate an enumeration with \"%1\" from %2 to %3 by %4").arg(mask).arg(startAt).arg(digits).arg(increment);
}
bool ActionEnum::getTag(const QString& tag, QString& value) {
    if (tag == u"num") {
        value = numStyle == 0 ? padNum(counter_.cur, digits) : letterNum(counter_.cur, numStyle == 1);
        return true;
    }
    return Action::getTag(tag, value);
}
QString ActionEnum::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    counter_.step(fn, startAt, increment, restart, sharePairs);
    bool usedExt = false;
    QString r = advancedFormat(mask, [this, &usedExt](auto& t, auto& v) {
        if (t == u"ext") {
            usedExt = true;
        }
        return getTag(t, v);
    });
    counter_.cur += increment;
    return maybeKeepExt(std::move(r), fn, plainFolder(), usedExt, mask);
}
void ActionEnum::save(QXmlStreamWriter& w) const {
    // The Delphi version stored Increment in "Restart" by mistake; fixed here.
    begin(w, "Enum",
          {{"Mask", mask},
           {"Start", startAt},
           {"Digits", digits},
           {"Incr", increment},
           {"Restart", restart},
           {"SharePairs", sharePairs},
           {"Style", numStyle}});
    w.writeEndElement();
}
void ActionEnum::load(const XmlElem& e) {
    mask = e.str("Mask", "File %num%%ext%");
    startAt = qBound(-999999999, e.num("Start", 1), 999999999);
    digits = qBound(1, e.num("Digits", 3), 20);
    increment = qBound(-999999, e.num("Incr", 1), 999999);
    restart = e.flag("Restart", false);
    sharePairs = e.flag("SharePairs", false);
    numStyle = qBound(0, e.num("Style", 0), 2);
}

// A name with no letter or digit once the extension is left out ("- .epub", " - .mp3"): the file has none of the tags the
// mask asks for, and renaming it would give the same useless name to every such file.
static bool hasContent(const QString& name, const QString& original) {
    QString s = name;
    const QString ext = QFileInfo(original).suffix();
    if (!ext.isEmpty() && s.endsWith(u'.' + ext, Qt::CaseInsensitive)) {
        s.chop(int(ext.size()) + 1);
    }
    for (const QChar c : s) {
        if (c.isLetterOrNumber()) {
            return true;
        }
    }
    return false;
}

// --- MP3 ---
QString ActionMP3::description() const {
    QString r = tr("Generate names with MP3 tags, based on the mask \"%1\"").arg(mask);
    if (twoDigit) {
        r += tr(", insert '0' in track number if required");
    }
    return r;
}
bool ActionMP3::getTag(const QString& tag, QString& v) {
    bool ok = true;
    if (tag == u"author") {
        v = id3_.author.trimmed();
    } else if (tag == u"title") {
        v = id3_.title.trimmed();
    } else if (tag == u"album") {
        v = id3_.album.trimmed();
    } else if (tag == u"year") {
        v = id3_.year.trimmed();
    } else if (tag == u"genre") {
        v = id3_.genreText;
    } else if (tag == u"comm") {
        v = id3_.comment.trimmed();
    } else if (tag == u"track") {
        v = id3_.track ? padNum(id3_.track, twoDigit ? 2 : 1) : QString();
    } else {
        ok = Action::getTag(tag, v);
    }
    v = validateFileName(v);
    return ok;
}
QString ActionMP3::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString err;
    if (!readId3(sourcePath(), id3_, &err)) {
        setInfo(err);
        return {};
    }
    bool usedExt = false;
    QString r = advancedFormat(
        mask,
        [this, &usedExt](auto& t, auto& v) {
            if (t == u"ext") {
                usedExt = true;
            }
            return getTag(t, v);
        },
        AllowIf | AllowQuotes);
    if (!r.isEmpty() && !hasContent(r, fn)) {
        setInfo(tr("No usable tag: the new name would be empty"));
        return {};
    }
    return maybeKeepExt(std::move(r), fn, plainFolder(), usedExt, mask);
}
void ActionMP3::save(QXmlStreamWriter& w) const {
    begin(w, "MP3", {{"Mask", mask}, {"TwoDigit", twoDigit}});
    w.writeEndElement();
}
void ActionMP3::load(const XmlElem& e) {
    mask = e.str("Mask", "%author% - %title%%ext%");
    twoDigit = e.flag("TwoDigit", false);
}

// --- DateTime ---
QString ActionDateTime::description() const {
    QString r = tr("Generate names from files' date and time, based on the mask \"%1\"").arg(mask);
    if (whichDate == 0) {
        r += tr(" using creation date");
    } else if (whichDate == 1) {
        r += tr(" using last modification date");
    }
    if (offset != 0) {
        r += tr(" with %1 s offset").arg(offset);
    }
    return r;
}
QString ActionDateTime::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    const QFileInfo fi(sourcePath());
    QDateTime date = adjustFileTime(whichDate == 0 ? fi.birthTime() : fi.lastModified());
    if (!date.isValid()) {
        date = adjustFileTime(fi.lastModified());
    }
    if (!fi.exists() || !date.isValid()) {
        setInfo(tr("Could not get file date"));
        return {};
    }
    date = date.addSecs(offset);
    // f / e outside single or double quotes stand for the file name / extension, inserted as quoted literals.
    QString fmt;
    QChar quote;
    bool usedExt = false;
    for (const QChar c : mask) {
        if (quote.isNull() && c == u'f') {
            fmt += u'"' + changeFileExt(extractFileName(fn), QString()) + u'"';
        } else if (quote.isNull() && c == u'e') {
            usedExt = true;
            if (!plainFolder()) {
                fmt += u'"' + extractFileExt(fn) + u'"';
            }
        } else {
            if (c == u'"' || c == u'\'') {
                quote = quote == c ? QChar() : quote.isNull() ? c : quote;
            }
            fmt += c;
        }
    }
    const bool quotedEnd = mask.endsWith(u'\'') || mask.endsWith(u'"');
    return maybeKeepExt(formatDateTime(fmt, date), fn, plainFolder(), usedExt, quotedEnd ? mask.chopped(1) : mask);
}
void ActionDateTime::save(QXmlStreamWriter& w) const {
    begin(w, "DateTime", {{"Mask", mask}, {"WhichDate", whichDate}, {"Offset", offset}});
    w.writeEndElement();
}
void ActionDateTime::load(const XmlElem& e) {
    mask = e.str("Mask", "yyyy'-'mm'-'dde");
    whichDate = qBound(0, e.num("WhichDate", 1), 1);
    offset = qBound(-999999999, e.num("Offset", 0), 999999999);
}

// --- Random ---
QString ActionRandom::description() const {
    QString r = tr("Generate random names using mask \"%1\"").arg(mask);
    switch (method) {
        case 0:
            r += tr(", with numbers");
            break;
        case 1:
            r += tr(", using Windows' tick counter");
            break;
        case 2:
            r += tr(", using GUIDs");
            break;
        case 3:
            r += tr(", %1 characters drawn from a chosen set").arg(length);
            break;
        default:
            break;
    }
    return r;
}
// Characters method 3 draws from; the look-alikes (0 O o 1 l I) can be left out. Digits only if nothing else is chosen.
QString ActionRandom::pool() const {
    QString p;
    if (useDigits) {
        p += u"0123456789"_s;
    }
    if (useLower) {
        p += u"abcdefghijklmnopqrstuvwxyz"_s;
    }
    if (useUpper) {
        p += u"ABCDEFGHIJKLMNOPQRSTUVWXYZ"_s;
    }
    QString out;
    for (const QChar c : p + custom) {
        if (!out.contains(c) && !(noLookalike && u"0Oo1lI"_s.contains(c))) {
            out += c;
        }
    }
    return out.isEmpty() ? u"0123456789"_s : out;
}
bool ActionRandom::getTag(const QString& tag, QString& v) {
    if (tag != u"random") {
        return Action::getTag(tag, v);
    }
    int len = qBound(1, length, 64);
    const QString p = method == 3 ? pool() : QString();
    bool singleCharPool = false;
    if (method == 3 && !p.isEmpty()) {
        const QChar first = p[0].toLower();
        singleCharPool = std::all_of(p.cbegin(), p.cend(), [first](QChar c) { return c.toLower() == first; });
    }
    int atMaxTries = 0;
    constexpr int kMaxCollisionTries = 500;
    for (int tries = 1;; ++tries) {
        if (stopFlag()) {
            v.clear();
            setInfo(tr("Operation stopped by user"));
            return true;
        }
        switch (method) {
            case 0:
                v = padNum(QRandomGenerator::global()->bounded(100000000), 8);
                break;
            case 1:
                v = QString::number(tickCount());
                QThread::msleep(10);
                break;
            case 2:
                v = QUuid::createUuid().toString().toUpper();
                break;
            case 3:
                v.clear();
                v.reserve(len);
                for (int i = 0; i < len; ++i) {
                    v += p[QRandomGenerator::global()->bounded(int(p.size()))];
                }
                break;
            default:
                v.clear();
        }
        v = prefix + v + suffix;
        if (used_.contains(v.toLower())) {
            if (method == 3 && singleCharPool) {
                if (len < 64) {
                    ++len;
                    continue;
                }
                v.clear();
                setInfo(tr("Could not generate a unique random name"));
                return true;
            }
            if (method == 3 && len < 64) {
                if (tries % 20 == 0) {
                    ++len;  // the set is nearly used up at this length: a longer name always exists
                }
                continue;
            }
            if (++atMaxTries >= kMaxCollisionTries) {
                v.clear();
                setInfo(tr("Could not generate a unique random name"));
                return true;
            }
            continue;
        }
        used_.insert(v.toLower());
        return true;
    }
}
QString ActionRandom::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    bool usedExt = false;
    QString r = advancedFormat(mask, [this, &usedExt](auto& t, auto& v) {
        if (t == u"ext") {
            usedExt = true;
        }
        return getTag(t, v);
    });
    if (lastError_.status != State::NotRenamed) {
        return {};
    }
    return maybeKeepExt(std::move(r), fn, plainFolder(), usedExt, mask);
}
void ActionRandom::save(QXmlStreamWriter& w) const {
    begin(w, "Random",
          {{"Mask", mask},
           {"Method", method},
           {"Digits", useDigits},
           {"Lower", useLower},
           {"Upper", useUpper},
           {"NoLookalike", noLookalike},
           {"Custom", custom},
           {"Length", length},
           {"Prefix", prefix},
           {"Suffix", suffix}});
    w.writeEndElement();
}
void ActionRandom::load(const XmlElem& e) {
    mask = e.str("Mask", "%random%%ext%");
    method = qBound(0, e.num("Method", 0), 3);
    useDigits = e.flag("Digits", true);
    useLower = e.flag("Lower", false);
    useUpper = e.flag("Upper", false);
    noLookalike = e.flag("NoLookalike", false);
    custom = e.str("Custom", QString());
    length = qBound(1, e.num("Length", 8), 64);
    prefix = e.str("Prefix", QString());
    suffix = e.str("Suffix", QString());
}

// --- Case ---
QString ActionCase::description() const {
    QString r = tr("Change case:");
    switch (caseType) {
        case 0:
            r += tr(" upper first letter following any of the characters \"%1\"").arg(afterChars);
            break;
        case 1:
            r += tr(" upper first letter of the name");
            break;
        case 2:
            r += tr(" all in uppercase");
            break;
        case 3:
            r += tr(" all in lowercase");
            break;
        default:
            break;
    }
    if (useLocale) {
        r += tr(", using Windows' locale settings");
    }
    if (onlyExt) {
        r += tr(", apply to extension instead of name");
    } else if (includeExt) {
        r += tr(", also apply to extension");
    }
    return r;
}
QString ActionCase::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r;
    if (!plainFolder()) {
        r = onlyExt ? extractFileExt(fn) : includeExt ? extractFileName(fn) : changeFileExt(extractFileName(fn), QString());
    } else {
        r = extractFileName(fn);
        if (onlyExt) {
            return r;
        }
    }
    switch (caseType) {
        case 0:
            r = mapCase(r, false, useLocale);
            for (int i = 0; i < r.size(); ++i) {
                if (i == 0 || afterChars.contains(r[i - 1])) {
                    r[i] = mapCase(r[i], true, useLocale);
                }
            }
            break;
        case 1:
            r = mapCase(r, false, useLocale);
            if (!r.isEmpty()) {
                r[0] = mapCase(r[0], true, useLocale);
            }
            break;
        case 2:
            r = mapCase(r, true, useLocale);
            break;
        case 3:
            r = mapCase(r, false, useLocale);
            break;
        default:
            break;
    }
    if (!plainFolder()) {
        if (onlyExt) {
            return changeFileExt(extractFileName(fn), r);
        }
        if (!includeExt) {
            r += extractFileExt(fn);
        }
    }
    return r;
}
void ActionCase::save(QXmlStreamWriter& w) const {
    begin(w, "ChangeCase",
          {{"Option", caseType},
           {"AfterChars", afterChars},
           {"UseLocale", useLocale},
           {"IncludeExt", includeExt},
           {"OnlyExt", onlyExt}});
    w.writeEndElement();
}
void ActionCase::load(const XmlElem& e) {
    caseType = qBound(0, e.num("Option", 0), 3);
    afterChars = e.str("AfterChars", "- .+(");
    useLocale = e.flag("UseLocale", true);
    includeExt = e.flag("IncludeExt", false);
    onlyExt = e.flag("OnlyExt", false);
}

// --- FromList ---
QString ActionFromList::description() const {
    QString r = tr("Rename files using specified list");
    if (appendExt) {
        r += tr(", append original extension");
    }
    if (onlyExt) {
        r += tr(", use items as extensions instead of names");
    }
    return r;
}
void ActionFromList::init() {
    list_ = splitLines(listContents);
}
QString ActionFromList::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString r = extractFileName(fn);
    if (list_.isEmpty()) {
        setInfo(tr("End of list"));
        return r;
    }
    const QString item = list_.takeFirst();
    if (item.isEmpty()) {
        setInfo(tr("Empty line"));
        return r;
    }
    if (onlyExt) {
        if (!plainFolder()) {
            r = changeFileExt(r, u'.' + item);
        }
    } else {
        r = item;
    }
    if (appendExt && !plainFolder()) {
        r += extractFileExt(fn);
    }
    return r;
}
void ActionFromList::save(QXmlStreamWriter& w) const {
    begin(w, "FromList", {{"AppendExt", appendExt}, {"OnlyExt", onlyExt}});
    cdataChild(w, "listContents", listContents);
    w.writeEndElement();
}
void ActionFromList::load(const XmlElem& e) {
    appendExt = e.flag("AppendExt", false);
    onlyExt = e.flag("OnlyExt", false);
    listContents = e.childText.value("listContents");
}

// --- Regexp ---
QString ActionRegexp::description() const {
    return tr("Rename files using a regular expression");
}
QString ActionRegexp::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString name = extractFileName(fn);
    if (expr.isEmpty()) {
        return name;  // an empty expression matches everywhere: nothing to do
    }
    if (!reReady_ || cachedExpr_ != expr) {
        cachedRe_ = makeRegex(expr);
        cachedExpr_ = expr;
        reReady_ = true;
    }
    const QRegularExpression& re = cachedRe_;
    if (!re.isValid()) {
        // The preview shows the error as the name; a real run leaves the file alone (setInfo: "not renamed")
        setInfo(tr("Invalid regular expression: %1").arg(re.errorString()));
        return QStringLiteral("<RegExp Error> ") + re.errorString();
    }
    QString out;
    qsizetype last = 0;
    auto it = re.globalMatch(name);
    while (it.hasNext()) {
        const auto m = it.next();
        out += name.mid(last, m.capturedStart() - last) + expandTemplate(repl, m);
        last = m.capturedEnd();
    }
    return out + name.mid(last);
}
void ActionRegexp::save(QXmlStreamWriter& w) const {
    begin(w, "Regexp", {{"Expr", expr}, {"Repl", repl}});
    w.writeEndElement();
}
void ActionRegexp::load(const XmlElem& e) {
    expr = e.str("Expr", QString());
    repl = e.str("Repl", QString());
}

// --- Exif ---
QString ActionExif::description() const {
    QString r = tr("Generate names with EXIF info, based on the mask \"%1\"").arg(mask);
    if (offset != 0) {
        r += tr(" with %1 s offset").arg(offset);
    }
    return r;
}
bool ActionExif::getTag(const QString& tag, QString& v) {
    bool ok = true;
    if (tag == u"num") {
        v = padNum(counter_.cur, numDigits);
        return true;
    }
    if (isKnownExifTag(tag)) {
        v.clear();
        for (auto it = tags_.constBegin(); it != tags_.constEnd(); ++it) {
            if (it.key().compare(tag, Qt::CaseInsensitive) == 0) {
                v = it.value();
            }
        }
        if (offset != 0 &&
            v.size() == 19) {  // "yyyy:MM:dd HH:mm:ss": shifted as plain calendar fields, whatever the local time zone
            const QDate d = QDate::fromString(v.left(10), QStringLiteral("yyyy:MM:dd"));
            const QTime tm = QTime::fromString(v.mid(11), QStringLiteral("HH:mm:ss"));
            if (d.isValid() && tm.isValid()) {
                QDateTime t;
                t.setTimeZone(QTimeZone(
                    QByteArrayLiteral("UTC")));  // no daylight saving jump in the arithmetic (QTimeZone::UTC needs Qt 6.5)
                t.setDate(d);
                t.setTime(tm);
                v = t.addSecs(offset).toString(QStringLiteral("yyyy:MM:dd HH:mm:ss"));
            }
        }
    } else {
        ok = Action::getTag(tag, v);
    }
    v = validateFileName(v);
    return ok;
}
QString ActionExif::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    tags_.clear();
    if (!readExif(sourcePath(), tags_)) {
        setInfo(tr("No EXIF info found"));
        return {};
    }
    counter_.step(fn, numStart, numIncr, numRestart, numSharePairs);
    bool usedExt = false;
    QString r = advancedFormat(
        mask,
        [this, &usedExt](auto& t, auto& v) {
            if (t == u"ext") {
                usedExt = true;
            }
            return getTag(t, v);
        },
        AllowIf | AllowQuotes);
    counter_.cur += numIncr;
    if (!r.isEmpty() && !hasContent(r, fn)) {
        setInfo(tr("No usable tag: the new name would be empty"));
        return {};
    }
    return maybeKeepExt(std::move(r), fn, plainFolder(), usedExt, mask);
}
void ActionExif::save(QXmlStreamWriter& w) const {
    begin(w, "Exif",
          {{"Mask", mask},
           {"Offset", offset},
           {"Start", numStart},
           {"Digits", numDigits},
           {"Incr", numIncr},
           {"Restart", numRestart},
           {"SharePairs", numSharePairs}});
    w.writeEndElement();
}
void ActionExif::load(const XmlElem& e) {
    mask = e.str("Mask", QString());
    offset = qBound(-999999999, e.num("Offset", 0), 999999999);
    numStart = qBound(-999999999, e.num("Start", 1), 999999999);
    numDigits = qBound(1, e.num("Digits", 3), 20);
    numIncr = qBound(-999999, e.num("Incr", 1), 999999);
    numRestart = e.flag("Restart", false);
    numSharePairs = e.flag("SharePairs", false);
}

// --- EPUB ---
QString ActionEpub::description() const {
    QString r = tr("Generate names with EPUB metadata, based on the mask \"%1\"").arg(mask);
    if (twoDigit) {
        r += tr(", insert '0' in series number if required");
    }
    return r;
}
bool ActionEpub::getTag(const QString& tag, QString& v) {
    bool ok = true;
    if (tag == u"author") {
        v = epub_.author;
    } else if (tag == u"title") {
        v = epub_.title;
    } else if (tag == u"year") {
        v = epub_.year;
    } else if (tag == u"publisher") {
        v = epub_.publisher;
    } else if (tag == u"lang") {
        v = epub_.language;
    } else if (tag == u"isbn") {
        v = epub_.isbn;
    } else if (tag == u"series") {
        v = epub_.series;
    } else if (tag == u"seriesnum") {
        bool isNum = false;
        const double d = epub_.seriesIndex.toDouble(&isNum);  // Calibre writes "1.0"
        v = !isNum ? epub_.seriesIndex : d == int(d) ? padNum(int(d), twoDigit ? 2 : 1) : epub_.seriesIndex;
    } else {
        ok = Action::getTag(tag, v);
    }
    v = validateFileName(v);
    return ok;
}
QString ActionEpub::makeNewName(const QString& fn, bool isFolder) {
    Action::makeNewName(fn, isFolder);
    QString err;
    if (!readEpub(sourcePath(), epub_, &err)) {
        setInfo(err);
        return {};
    }
    bool usedExt = false;
    QString r = advancedFormat(
        mask,
        [this, &usedExt](auto& t, auto& v) {
            if (t == u"ext") {
                usedExt = true;
            }
            return getTag(t, v);
        },
        AllowIf | AllowQuotes);
    if (!r.isEmpty() && !hasContent(r, fn)) {
        setInfo(tr("No usable tag: the new name would be empty"));
        return {};
    }
    return maybeKeepExt(std::move(r), fn, plainFolder(), usedExt, mask);
}
void ActionEpub::save(QXmlStreamWriter& w) const {
    begin(w, "Epub", {{"Mask", mask}, {"TwoDigit", twoDigit}});
    w.writeEndElement();
}
void ActionEpub::load(const XmlElem& e) {
    mask = e.str("Mask", "%author% - %title%%ext%");
    twoDigit = e.flag("TwoDigit", false);
}

// --- ActionList ---
namespace {
struct Named {
    const char* tag;
    ActionType type;
};
const Named kNames[] = {
    {"ChangeExt", ActionType::ChangeExt}, {"StrRepl", ActionType::StringRepl}, {"MultstrRepl", ActionType::MultstrRepl},
    {"StrIns", ActionType::StringInsert}, {"MoveStr", ActionType::MoveString}, {"CharDel", ActionType::CharDel},
    {"Enum", ActionType::Enum},           {"MP3", ActionType::MP3Tag},         {"DateTime", ActionType::DateTime},
    {"Random", ActionType::Random},       {"ChangeCase", ActionType::Case},    {"FromList", ActionType::FromList},
    {"Regexp", ActionType::Regexp},       {"Exif", ActionType::Exif},           {"Epub", ActionType::Epub},
};
}  // namespace

std::unique_ptr<Action> ActionList::create(ActionType t) {
    switch (t) {
        case ActionType::ChangeExt:
            return std::make_unique<ActionChangeExt>();
        case ActionType::StringRepl:
            return std::make_unique<ActionStringRepl>();
        case ActionType::MultstrRepl:
            return std::make_unique<ActionMultstrRepl>();
        case ActionType::StringInsert:
            return std::make_unique<ActionStringIns>();
        case ActionType::MoveString:
            return std::make_unique<ActionMoveStr>();
        case ActionType::CharDel:
            return std::make_unique<ActionCharDel>();
        case ActionType::Enum:
            return std::make_unique<ActionEnum>();
        case ActionType::MP3Tag:
            return std::make_unique<ActionMP3>();
        case ActionType::DateTime:
            return std::make_unique<ActionDateTime>();
        case ActionType::Random:
            return std::make_unique<ActionRandom>();
        case ActionType::Case:
            return std::make_unique<ActionCase>();
        case ActionType::FromList:
            return std::make_unique<ActionFromList>();
        case ActionType::Regexp:
            return std::make_unique<ActionRegexp>();
        case ActionType::Exif:
            return std::make_unique<ActionExif>();
        case ActionType::Epub:
            return std::make_unique<ActionEpub>();
        default:
            return std::make_unique<Action>();
    }
}

Action& ActionList::add(ActionType t) {
    return add(create(t));
}

Action& ActionList::add(std::unique_ptr<Action> a) {
    items_.push_back(std::move(a));
    items_.back()->position = int(items_.size()) - 1;
    return *items_.back();
}

void ActionList::sort() {
    std::stable_sort(items_.begin(), items_.end(), [](auto& a, auto& b) { return a->position < b->position; });
}

void ActionList::perform(FileList& files, Op op, const Progress& progress) {
    for (size_t i = 0; i < files.size(); ++i) {
        files.at(i).initBeforeJob();
    }
    if (op == Op::Revert) {
        Action().perform(files, Op::Revert, progress);
        return;
    }
    // Every action of the batch is a pass of its own in the journal, so a job can be undone step by step.
    Journal* journal = op == Op::Rename ? files.journal() : nullptr;
    int step = 0;
    for (auto& a : items_) {
        if (stopFlag()) {
            break;
        }
        ++step;
        if (journal) {
            journal->beginPass(items_.size() > 1 ? u"%1/%2 : %3"_s.arg(step).arg(items_.size()).arg(a->description())
                                                 : a->description());
        }
        a->perform(files, op, progress);
        if (journal) {
            journal->endPass();
        }
    }
}

bool ActionList::save(const QString& path) const {
    QSaveFile f(path);  // written aside and moved over the old file at the end: a failure leaves the old batch intact
    if (!f.open(QIODevice::WriteOnly)) {
        return false;
    }
    QXmlStreamWriter w(&f);
    w.setAutoFormatting(true);
    w.setAutoFormattingIndent(1);
    w.writeStartDocument();
    w.writeStartElement(u"AntRenamer"_s);
    w.writeAttribute(u"Version"_s, QCoreApplication::applicationVersion());
    w.writeAttribute(u"Date"_s, QDate::currentDate().toString(Qt::ISODate));
    w.writeStartElement(u"Batch"_s);
    for (auto& a : items_) {
        a->save(w);
    }
    w.writeEndElement();
    w.writeEndElement();
    w.writeEndDocument();
    if (w.hasError()) {
        f.cancelWriting();
        return false;
    }
    return f.commit();
}

bool ActionList::load(const QString& path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        return false;
    }
    QXmlStreamReader r(&f);
    std::vector<std::unique_ptr<Action>> loaded;
    bool inBatch = false, sawRoot = false, sawBatch = false;
    while (!r.atEnd()) {
        r.readNext();
        if (r.isEndElement() && inBatch && r.name() == u"Batch") {
            break;
        }
        if (!r.isStartElement()) {
            continue;
        }
        if (!inBatch) {
            if (r.name() == u"AntRenamer") {
                sawRoot = true;
            } else if (r.name() == u"Batch" && sawRoot) {
                inBatch = sawBatch = true;
            } else {
                break;  // not a batch file
            }
            continue;
        }
        XmlElem e;
        e.name = r.name().toString();
        for (const auto& a : r.attributes()) {
            e.attrs.insert(a.name().toString(), a.value().toString());
        }
        while (!(r.isEndElement() && r.name() == e.name) && !r.atEnd()) {  // direct children: text only
            r.readNext();
            if (r.isStartElement()) {
                const QString child = r.name().toString();
                e.childText.insert(child, r.readElementText());
            }
        }
        for (const Named& n : kNames) {
            if (e.name == QLatin1String(n.tag)) {
                auto a = create(n.type);
                a->load(e);
                a->position = int(loaded.size());
                loaded.push_back(std::move(a));
                break;
            }
        }
    }
    if (r.hasError() || !sawRoot || !sawBatch) {
        return false;  // a foreign XML file must not wipe the current batch
    }
    items_ = std::move(loaded);
    return true;
}

}  // namespace ren
