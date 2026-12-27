#pragma once
// Delphi-style path helpers. On Windows '\\', '/' and ':' all delimit; elsewhere only '/' does (a backslash or colon is an
// ordinary character of a Linux file name).
#include <QString>

namespace ren {

#ifdef Q_OS_WIN
constexpr QChar kSep = u'\\';  // the separator the helpers add
inline bool isDelim(QChar c) {
    return c == u'\\' || c == u'/' || c == u':';
}
#else
constexpr QChar kSep = u'/';
inline bool isDelim(QChar c) {
    return c == u'/';
}
#endif

inline int lastDelim(const QString& p) {
    for (int i = int(p.size()) - 1; i >= 0; --i) {
        if (isDelim(p[i])) {
            return i;
        }
    }
    return -1;
}
inline QString extractFileName(const QString& p) {
    return p.mid(lastDelim(p) + 1);
}
inline QString extractFilePath(const QString& p) {
    return p.left(lastDelim(p) + 1);
}
inline QString extractFileExt(const QString& p) {
    int dot = int(p.lastIndexOf(u'.'));
    return dot > lastDelim(p) ? p.mid(dot) : QString();
}
inline QString changeFileExt(const QString& p, const QString& ext) {
    int dot = int(p.lastIndexOf(u'.'));
    return (dot > lastDelim(p) ? p.left(dot) : p) + ext;
}
inline QString excludeTrailingBackslash(const QString& p) {
    return (p.endsWith(kSep) || p.endsWith(u'/')) ? p.chopped(1) : p;
}
inline QString includeTrailingBackslash(const QString& p) {
    return (p.endsWith(kSep) || p.endsWith(u'/')) ? p : p + kSep;
}
// Existing files can have suffixes outside the conservative mask heuristic below.
inline bool hasSourceExt(const QString& name) {
    const auto dot = name.lastIndexOf(u'.');
    return dot > lastDelim(name) + 1 && dot + 1 < name.size();
}
inline bool hasExplicitExt(const QString& name, bool literalSuffix = false) {
    const int slash = lastDelim(name);
    const int dot = int(name.lastIndexOf(u'.'));
    if (dot <= slash + 1) {  // no dot, or leading dot like ".gitignore"
        return false;
    }
    const qsizetype len = name.size() - dot - 1;
    if (len < 1 || (!literalSuffix && len > 10)) {
        return false;
    }
    bool hasLetter = false;
    for (qsizetype i = dot + 1; i < name.size(); ++i) {
        const char16_t u = name[i].unicode();
        const bool letter = (u >= u'a' && u <= u'z') || (u >= u'A' && u <= u'Z');
        const bool digit = u >= u'0' && u <= u'9';
        if (!letter && !digit) {
            return false;
        }
        hasLetter = hasLetter || letter;
    }
    return hasLetter;
}

}  // namespace ren
