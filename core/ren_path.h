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
inline bool hasExplicitExt(const QString& name) {
    const QString ext = extractFileExt(name);
    if (ext.size() <= 1) {
        return false;
    }
    for (int i = 1; i < ext.size(); ++i) {
        if (!ext[i].isDigit()) {
            return true;
        }
    }
    return false;
}

}  // namespace ren
