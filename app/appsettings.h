#pragma once
// Program options (Options dialog), persisted in an INI file: portable when "antrenamer-qt.portable" or "antrenamer-qt.ini"
// sits next to the program, otherwise in the user profile.
#include "icons.h"

#include <QSettings>
#include <QString>

QSettings appSettings();
bool isPortable();
// Undo history file, next to the settings.
QString historyFile();
// Moves the settings between the program folder and the user profile. False if the target is not writable.
bool setPortable(bool on);

struct AppOptions {
    // Display
    bool realtime = true;     // update the list while renaming
    bool resizeCols = false;  // files list columns share the width
    bool fileIcons = true;
    bool forceFont = false;  // use `fontName`/`fontSize` for the whole program
    QString fontName;
    int fontSize = 9;
    int iconSet = kDefaultIconSet;  // 0 Scrows, 1 Windows XP, 2 Windows XP Large, 3 Modern (default)
    int historyMax = 20;
    bool autoComplete = false;
    // Files & folders
    bool dragNoAsk = false;
    int pageLayout = 0;             // modern layout: 0 tabs, 1 single screen in bands, 2 single screen in columns
    bool newUi = false;             // modern layout (taken into account at the next start); true on a first start, see load()
    bool checkUpdates = false;      // look for a new release on GitHub at start (once a day)
    bool checkPrereleases = false;  // the new-version check also announces beta and rc (otherwise final versions only)
    QString lastUpdateCheck;        // yyyy-MM-dd of the last successful check
    int theme = 0;                  // 0 system, 1 light, 2 dark (see theme.h)
    int undoButton = 0;             // Undo button: 0 undoes the last pass, 1 opens the history
    bool naturalSort = true;        // files list sort: natural (2 < 10) instead of alphabetical
    bool addHidden = false;         // folder contents: include hidden and system files (desktop.ini, .git...)
    bool launchFile = false;        // double click opens the file
    bool addFiles = true, addFolders = false, recursive = true;  // last "add folders" choices
    // Processing
    bool forceDir = true, detectAbsDir = true, folderExt = false, copy = false, genLog = true;
    bool renameSidecar = true;  // a renamed picture takes its sidecars (.xmp, .dop) along
    bool numberDuplicates = true;               // Date and time / EXIF: add sequence suffix
    bool dupAlways = true;                      // true: add suffix to every file; false: only when names collide
    QString dupSeparator = QStringLiteral("_"); // separator before the sequence number
    int dupStart = 0;                           // starting sequence number
    int dupDigits = 3;                          // minimum number of digits
    bool keepExtIfOmitted = true;               // mask actions: keep original extension when omitted from mask
    bool shortenLongNames = false;              // a new name too long for the destination is cut (extension kept) instead of refused
    bool dstRelativeToFile = true;
    // Events: tab index (0 files, 1 actions, 2 log) or -1 for "do nothing"
    int startSwitch = -1, finishSwitch = -1;
    bool startClearLog = true, finishClearFiles = false, finishClearBatch = false;
    bool saveLog = false, saveLogAppend = true;
    QString saveLogFile;

    void load();
    void save() const;
    void applyToCore() const;  // pushes the processing flags to ren::options()
    void applyFont() const;
};

AppOptions& appOptions();

// Name from a "Save log" dialog: .csv or .log is added unless the user typed .csv, .log or .txt, following the selected filter.
inline QString withLogExtension(QString path, bool csvFilter) {
    const QString ext = path.section(u'.', -1).toLower();
    if (ext != u"csv" && ext != u"log" && ext != u"txt") {
        path += csvFilter ? u".csv" : u".log";
    }
    return path;
}
