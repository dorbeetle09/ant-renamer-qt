#pragma once
// Actions. Settings are plain public fields so a UI can bind to them directly.
#include "ren_files.h"
#include "ren_epub.h"
#include "ren_id3.h"

#include <QMap>
#include <QSet>
#include <QString>
#include <QXmlStreamWriter>

#include <functional>
#include <memory>
#include <utility>
#include <vector>

namespace ren {

// Numeric values are the ones stored by the Delphi version (and used by its UI).
enum class ActionType {
    Unknown = -1,
    ChangeExt = 0,
    StringRepl,
    MultstrRepl,
    StringInsert,
    MoveString,
    CharDel,
    Enum,
    MP3Tag,
    DateTime,
    Random,
    Case,
    FromList,
    Regexp,
    Exif,
    Epub
};

// Undo: passes of the session journal (FileList::undoPasses). SetDates: FileList::setDatesFromExif, not a batch of actions.
enum class Op { Rename, Preview, Revert, Undo, SetDates };

// (file just handled, position of the action in the batch, index of the file)
using Progress = std::function<void(File&, int batchPos, int filePos)>;

// What an action reads from / writes to the batch file: one element, attributes + child texts.
struct XmlElem {
    QString name;
    QMap<QString, QString> attrs;
    QMap<QString, QString> childText;
    QString str(const QString& k, const QString& def) const { return attrs.value(k, def); }
    int num(const QString& k, int def) const;
    bool flag(const QString& k, bool def) const;
};

class Action {
public:
    explicit Action(ActionType t = ActionType::Unknown) : type_(t) {}
    virtual ~Action() = default;

    ActionType type() const { return type_; }
    int position = 0;
    quint64 id() const { return id_; }

    void perform(FileList& list, Op op, const Progress& progress = {});
    virtual QString description() const;
    virtual void save(QXmlStreamWriter&) const {}
    virtual void load(const XmlElem&) {}

    // The new name this action would give to `fileName` (a full path). Public for tests.
    virtual QString makeNewName(const QString& fileName, bool isFolder);

protected:
    virtual bool getTag(const QString& tag, QString& value);
    virtual void init() {}
    virtual void finish() {}
    // True for the actions that name a file after a date: the files given the same name are numbered (numberDuplicates).
    virtual bool numbersDuplicates() const { return false; }

    bool plainFolder() const { return isFolder_ && !options().folderExt; }  // folder without extension
    QString sourcePath() const { return curFile_ ? curFile_->filePath() : fileName_; }
    void setInfo(const QString& what);  // "<file> was not renamed : <what>", status Info

    quint64 id_ = nextId();
    ActionType type_;
    QString fileName_;
    bool isFolder_ = false;
    Error lastError_;
    File* curFile_ = nullptr;
};

class ActionChangeExt : public Action {
public:
    ActionChangeExt() : Action(ActionType::ChangeExt) {}
    QString newExtension = QStringLiteral(".ext");
    bool noReplace = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

class ActionStringRepl : public Action {
public:
    ActionStringRepl() : Action(ActionType::StringRepl) {}
    QString search = QStringLiteral("old"), replace = QStringLiteral("new");
    bool all = true, caseSens = true, inclExt = false, onlyExt = false, wildcards = false;
    int where = 0;  // 0 anywhere in the name, 1 only at the beginning, 2 only at the end
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

private:
    bool wildcardReady_ = false;
    QString cachedWildcardSearch_;
    bool cachedWildcardCase_ = true;
    int cachedWildcardWhere_ = 0;
    QRegularExpression cachedWildcardRe_;
};

class ActionMultstrRepl : public Action {
public:
    ActionMultstrRepl() : Action(ActionType::MultstrRepl) {}
    QString setName, setChars;  // setChars: one "from<TAB>to" per line
    bool includeExt = false, caseSens = true;
    bool repairEncoding = false;  // UTF-8 read as ISO-8859-1 ("CafÃ©"), done before the replacement set
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

private:
    bool pairsReady_ = false;
    QString cachedSetChars_;
    std::vector<std::pair<QString, QString>> cachedPairs_;
};

class ActionStringIns : public Action {
public:
    ActionStringIns() : Action(ActionType::StringInsert) {}
    QString newString = QStringLiteral("new");
    int pos = 0;
    bool fromBegin = true, ext = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

class ActionMoveStr : public Action {
public:
    ActionMoveStr() : Action(ActionType::MoveString) {}
    int fromPos = 0, count = 1, toPos = 0;
    bool fromBegin = true, toBegin = true;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

class ActionCharDel : public Action {
public:
    ActionCharDel() : Action(ActionType::CharDel) {}
    int nbChar = 1;
    int afterString = 0;  // 0 = at position, 1 = after str, 2 = before str
    int pos = 0;
    bool fromBegin = true, ext = false;
    QString str = QStringLiteral("str");
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

// Tracks the current "same photo" group (JPG + RAW...) for the shared-number option: a file continues
// the group when folder and base name match (case-insensitive) and its extension is not yet in it.
struct PairGroup {
    QString key;
    QStringList exts;
    bool continues(const QString& fn);
    void clear() {
        key.clear();
        exts.clear();
    }
};

// State of the %num% counter shared by the Enumeration and EXIF actions: current value, restart in each folder,
// same value for the files of a pair.
struct Counter {
    int cur = 0;
    QString prevFolder;
    PairGroup group;
    void reset(int start) {
        cur = start;
        prevFolder.clear();
        group.clear();
    }
    void step(const QString& fn, int start, int incr, bool restart, bool sharePairs);  // before a name is built
};

class ActionEnum : public Action {
public:
    ActionEnum() : Action(ActionType::Enum) {}
    QString mask = QStringLiteral("File %num%%ext%");
    int startAt = 1, digits = 3, increment = 1;
    bool restart = false;
    bool sharePairs = false;  // same number for files with the same base name and different extensions
    int numStyle = 0;         // 0 = digits, 1 = capital letters (A, B... Z, AA, AB...), 2 = lower case letters
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    bool getTag(const QString&, QString&) override;
    void init() override { counter_.reset(startAt); }

private:
    Counter counter_;
};

class ActionMP3 : public Action {
public:
    ActionMP3() : Action(ActionType::MP3Tag) {}
    QString mask = QStringLiteral("%author% - %title%%ext%");
    bool twoDigit = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    bool getTag(const QString&, QString&) override;

private:
    Id3Info id3_;
};

class ActionDateTime : public Action {
public:
    ActionDateTime() : Action(ActionType::DateTime) {}
    QString mask = QStringLiteral("yyyy'-'mm'-'dde");  // Delphi FormatDateTime; f = name, e = extension
    int whichDate = 1;  // 0 = creation, 1 = modification
    int offset = 0;     // seconds
    bool numbersDuplicates() const override { return true; }
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

class ActionRandom : public Action {
public:
    ActionRandom() : Action(ActionType::Random) {}
    QString mask = QStringLiteral("%random%%ext%");
    int method = 0;  // 0 = numbers, 1 = tick counter, 2 = GUID, 3 = characters drawn from the sets below
    // method 3: the characters to draw from, how many, and text put around them
    bool useDigits = true, useLower = false, useUpper = false, noLookalike = false;
    QString custom;  // extra characters
    int length = 8;
    QString prefix, suffix;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    bool getTag(const QString&, QString&) override;
    void init() override { used_.clear(); }

private:
    QString pool() const;
    QSet<QString> used_;  // the names given in this run, whatever the folder: a random name is never given twice
};

class ActionCase : public Action {
public:
    ActionCase() : Action(ActionType::Case) {}
    int caseType = 0;  // 0 = words, 1 = first letter, 2 = upper, 3 = lower
    QString afterChars = QStringLiteral("- .+(");
    bool useLocale = true, includeExt = false, onlyExt = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;
};

class ActionFromList : public Action {
public:
    ActionFromList() : Action(ActionType::FromList) {}
    QString listContents;  // one new name per line
    bool appendExt = false, onlyExt = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    void init() override;

private:
    QStringList list_;
};

class ActionRegexp : public Action {
public:
    ActionRegexp() : Action(ActionType::Regexp) {}
    QString expr, repl;  // repl: $1 / ${1} / $& for groups, \n \t for control chars
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

private:
    bool reReady_ = false;
    QString cachedExpr_;
    QRegularExpression cachedRe_;
};

class ActionExif : public Action {
public:
    ActionExif() : Action(ActionType::Exif) {}
    bool numbersDuplicates() const override { return true; }
    QString mask;
    int offset = 0;  // seconds, applied to date-time tags
    // %num% counter, same meaning as in the Enumeration action
    int numStart = 1, numDigits = 3, numIncr = 1;
    bool numRestart = false;
    bool numSharePairs = false;
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    bool getTag(const QString&, QString&) override;
    void init() override { counter_.reset(numStart); }

private:
    QMap<QString, QString> tags_;
    Counter counter_;
};

class ActionEpub : public Action {
public:
    ActionEpub() : Action(ActionType::Epub) {}
    QString mask = QStringLiteral("%author% - %title%%ext%");
    bool twoDigit = false;  // series number
    QString description() const override;
    QString makeNewName(const QString&, bool) override;
    void save(QXmlStreamWriter&) const override;
    void load(const XmlElem&) override;

protected:
    bool getTag(const QString&, QString&) override;

private:
    EpubInfo epub_;
};

// A file about to be renamed: its folder (with the trailing separator), its new name and its current full path.
struct DupItem {
    QString folder, name, source;
};
// Files that got exactly the same new name (case and extension apart) are numbered _01, _02... before the extension,
// the first one included. The order is the one of the shooting: EXIF date and sub-seconds (else the file date), then
// the original name in natural order, whatever the order of `items`. A name already used by another file of the disk
// or of the batch is skipped. A picture and its RAW (same base name, different extensions) get the same numbers.
void numberDuplicates(std::vector<DupItem>& items);

class ActionList {
public:
    Action& add(ActionType t);
    Action& add(std::unique_ptr<Action> a);  // takes ownership, appended at the end
    size_t size() const { return items_.size(); }
    const Action& at(size_t i) const { return *items_[i]; }
    Action& at(size_t i) { return *items_[i]; }
    Action* byId(quint64 id) const {  // nullptr if that action is no longer in the batch
        for (const auto& a : items_) {
            if (a->id() == id) {
                return a.get();
            }
        }
        return nullptr;
    }
    void clear() { items_.clear(); }
    void replace(size_t i, std::unique_ptr<Action> a) {  // edit in place: same position in the batch
        a->position = int(i);
        items_[i] = std::move(a);
    }
    void remove(size_t i) {
        items_.erase(items_.begin() + i);
        for (size_t k = 0; k < items_.size(); ++k) {
            items_[k]->position = int(k);
        }
    }
    void sort();  // by position
    void perform(FileList& files, Op op, const Progress& progress = {});
    bool save(const QString& path) const;
    bool load(const QString& path);

    static std::unique_ptr<Action> create(ActionType t);

private:
    std::vector<std::unique_ptr<Action>> items_;
};

}  // namespace ren
