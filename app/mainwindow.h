#pragma once
#include "actionpanel.h"
#include "dialogs.h"
#include "ren_actions.h"
#include "ren_files.h"

#include <QHash>
#include <QMainWindow>
#include <QPersistentModelIndex>
#include <QPointer>
#include <QThread>
#include <QTreeWidget>

#include <vector>

class QTimer;
class QAction;
class QFrame;
class QGroupBox;
class QLabel;
class QListWidget;
class QProgressBar;
class QSplitter;
class QStackedWidget;
class QToolBar;

// What the worker tells the GUI after each file (copied, so the GUI never reads a File being modified).
struct Snapshot {
    quint64 file = 0;  // ren::File::id(), 0 for a line of the log
    QString description;
    int state = 0;
    int batchPos = 0, index = 0;
    QString from;  // full path before a successful renaming (empty otherwise)
    QString folder, name, preview;  // the row as the worker left it: the GUI never reads a File that is being modified
};
Q_DECLARE_METATYPE(Snapshot)

// Flat list reordered by drag and drop; optionally accepts files dropped from the file manager.
class ItemTree : public QTreeWidget {
    Q_OBJECT
public:
    explicit ItemTree(bool acceptUrls);
signals:
    void urlsDropped(const QStringList& paths);
    void reordered();

protected:
    void dragEnterEvent(QDragEnterEvent*) override;
    void dragMoveEvent(QDragMoveEvent*) override;
    void dropEvent(QDropEvent*) override;

private:
    bool acceptUrls_;
};

// Runs the batch off the GUI thread.
class RenWorker : public QThread {
    Q_OBJECT
public:
    RenWorker(ren::ActionList* a, ren::FileList* f, ren::Op op, int undoCount = 1, int undoSession = -1)
        : actions_(a), files_(f), op_(op), undoCount_(undoCount), undoSession_(undoSession) {}
    ren::Op op() const { return op_; }
signals:
    void progress(const Snapshot& s);

protected:
    void run() override;

private:
    ren::ActionList* actions_;
    ren::FileList* files_;
    ren::Op op_;
    int undoCount_;
    int undoSession_;  // Undo: the session whose passes are undone (-1: that of the newest pass)
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow();
    void processCommandLine(const QStringList& args);
    void showTab(int tab);
    void addShellPaths(const QStringList& paths);  // from the Explorer context menu: asked once, like a drop

protected:
    void closeEvent(QCloseEvent*) override;
    void resizeEvent(QResizeEvent*) override;
    void dragEnterEvent(QDragEnterEvent*) override;
    void dropEvent(QDropEvent*) override;

private:
    enum Col { ColFolder, ColFileName, ColFullPath, ColExt, ColPreview, ColSize, ColCreated, ColModified, ColCount };

    // construction
    void buildUi();
    void rebuildUi();  // language or interface changed: the interface is made again, the work in progress is kept
    QAction* makeAction(const QString& text, const QString& hint, int icon, const QKeySequence& key = {});
    void createActions();
    void createToolbars();
    // Modern layout, "single screen": the three pages (bar + content) side by side in splitters instead of tabs.
    void buildSingleScreen();
    void arrangeSingle(int mode);  // 1 bands, 2 columns
    void saveSingleState();
    void setPaneVisible(int page, bool on);
    int pageLayout_ = 0;  // option: 0 tabs, 1 bands, 2 columns
    bool singleScreen_ = false;
    int singleMode_ = 1;  // arrangement shown now (columns give way to bands in a narrow window)
    QWidget* panes_[3] = {};
    bool paneVisible_[3] = {true, true, true};
    QWidget* singleHost_ = nullptr;
    QSplitter *outer_ = nullptr, *inner_ = nullptr;
    QByteArray stBands_, stColsOuter_, stColsInner_;
    void updateTabCounts();
    bool newUi_ = false;  // modern layout (option, read at start)
    void createPages();
    void createStatusBar();
    void loadSettings();
    void saveSettings();
    void applyOptionsLive();
    void startUpdateCheck();
    class UpdateChecker* updater_ = nullptr;
    int theme_ = -1;  // theme in use (see theme.h)

    // navigation / status
    void setStatus();
    void setStatus(int percent, const QString& text);

    // files
    // popup: tell the user in a message box when a folder brings no file (only where somebody is there to click: the Add
    // folders button and the drop, never the command line).
    void addFiles(const QStringList& paths, const AddChoice* choice, bool popup = false);
    void exportPreview();
    void addFolderContents(const QString& dir, const AddChoice& c);
    void addFile(const QString& path);
    QTreeWidgetItem* addFileRow(const ren::File& f);
    void filesDropped(const QStringList& paths);
    void importDropped(const QStringList& paths, bool fromShell = false);
    void importShellPaths();
    // Flatpak: the folder picker, asked of the FileChooser portal directly so that it opens on startHost (Qt drops a start
    // folder that does not exist in the sandbox). Falls back to QFileDialog. Empty when cancelled.
    QString pickFolder(const QString& startHost);
    Q_SLOT void portalFolderResponse(uint code, const QVariantMap& results);
    class QEventLoop* portalLoop_ = nullptr;
    QStringList portalUris_;
    bool portalDone_ = false;
    void updateItem(QTreeWidgetItem* item);
    void updateAllItems();
    ren::File* fileOf(QTreeWidgetItem* item) const;
    ren::Action* actionOf(QTreeWidgetItem* item);
    bool confirmHiddenFiles();
    friend struct ExtensionLossTest;
    bool confirmExtensionLoss();
    void showPreviewHint();
    void renumberFiles();
    void removeSelectedFiles();
    void removeAllFiles();
    void removeDeadFiles();
    void filterFiles();  // keep or remove the files of the list by name, date, time of the day and size (the Filter button)
    int applyFileFilter(const ren::FileFilter& flt, bool keep);  // the pass itself, also used by the command line; returns how many went
    void findFiles();  // Ctrl+F: the Find window (name, folder, dates), which selects what it finds
    QHash<quint64, QString> findDates_;
    QPointer<QDialog> findDialog_;  // non-modal, deleted when closed
    void fileHeaderMenu(const QPoint& pos);
    void sortFilesBy(int column);
    int sortColumn_ = -1;
    Qt::SortOrder sortOrder_ = Qt::AscendingOrder;
    void unsortFiles();

    // batch
    void addToBatch();
    void addBatchItem(ren::Action* a);
    void removeSelectedActions();
    void editBatchItem(QTreeWidgetItem* item);  // load an action of the plan into the editor
    void updateBatchItem();                     // replace the selected action with the editor settings
    void applyEditorTo(QTreeWidgetItem* item);
    void validateEdit();  // "Validate the modification" of the editor zone
    void endEdit();
    QFrame* editBar_ = nullptr;  // modern layout: shown under the editor while an action is edited
    QLabel* editLabel_ = nullptr;
    QPersistentModelIndex editIndex_;  // the plan row being edited (invalid once it is removed)
    void clearBatch();
    void renumberActions();
    void renumberBatchView();
    void openBatch();
    void openBatchFile(const QString& path);
    void saveBatch();
    void updateRecentMenu();
    void setBatchVisible(bool on);

    // generic list helpers
    void moveItems(int mode);
    QTreeWidget* currentList() const;

    // running
    void updateSamplePreview();
    void run(ren::Op op, int undoCount = 1, int undoSession = -1);
    void showHistory();
    void setDatesFromExif();  // asks first (a table of the old and the new dates), then runs Op::SetDates
    void updateUndoState();
    void saveHistory();
    void refreshHistory();  // takes in the passes a `-q` run wrote to the history file while this window was open
    void onProgress(const Snapshot& s);
    void onFinished();
    bool isBusy() const { return worker_ || probing_; }
    void setBusy(bool busy);  // disables what would modify the lists, the batch or the options while a run is in progress

    // log
    void addLog(const QString& text, ren::State st, const QStringList& row = {});
    void rebuildLog();
    void logAction(int which);

    ren::FileFilter lastFilter_;  // the criteria of the last filter, shown again to correct them
    bool lastKeep_ = true;
    // A file the last filter took out of the list, and the kept file just before it: it is put back after that one.
    struct FilterRemoved {
        QString path, anchor;
    };
    QList<FilterRemoved> filterRemoved_;  // put back from the dialog
    void showFilterState();  // the Filter button (pressed while files are hidden) and the file count
    ren::Journal journal_;  // the passes (kept between runs, see historyFile()), for Undo and the history window
    ren::FileList files_;
    ren::ActionList batch_;
    RenWorker* worker_ = nullptr;
    bool probing_ = false;  // confirmExtensionLoss() background probe in progress
    bool clearBatchAfter_ = false;
    bool exitAfterRun_ = false;
    QStringList shellPaths_;        // paths of the Explorer menu, waiting for the last one before the question
    QTimer* shellTimer_ = nullptr;
    QTimer* logScrollTimer_ = nullptr;
    bool dryRun_ = false;  // --dry-run: silent preview, the new names go to stdout, nothing is renamed
    bool silent_ = false;  // -q: no window, no dialog; the result is the exit code (0 done, 1 some file failed, 2 nothing done)
    int runErrors_ = 0;    // files that failed during the run in progress
    int runRenamed_ = 0;   // files renamed so far in the run in progress
    bool quitting_ = false;  // quitSilently() was called: nothing may start any more (the exit code is already decided)
    void quitSilently(int code);
    QHash<quint64, QTreeWidgetItem*> rows_;

    struct LogEntry {
        QString text;
        ren::State state;
        QStringList row;  // CSV row (folder, original name, new name, reason) of a file line; empty for other lines
    };
    std::vector<LogEntry> logEntries_;
    size_t runLogStart_ = 0;  // first log entry of the current run (the auto-saved log holds this run only)
    bool logShowOk_ = true, logShowError_ = true, logShowNot_ = true;
    // What the log file saved at the end of a run keeps (--log-keep on the command line); the window's own filter above is separate.
    bool logSaveOk_ = true, logSaveError_ = true, logSaveNot_ = true;

    // widgets
    QStackedWidget* stack_;
    ItemTree* fileView_;
    ItemTree* batchView_;
    ActionPanel* panel_;
    QGroupBox *previewGroup_, *batchGroup_;
    QLabel *previewOld_, *previewNew_;
    QSplitter* actionsSplit_;
    QListWidget* logView_;
    QProgressBar* progress_;
    QLabel *countLabel_, *statusLabel_;
    QToolBar *tbProgram_, *tbTabs_, *tbFiles_, *tbActions_, *tbLog_, *tbMove_;
    QMenu* recentMenu_;
    int currentTab_ = 0;

    QAction *aGo_, *aStop_, *aUndo_, *aHistory_, *aOnTop_, *aTheme_, *aOptions_, *aHelp_, *aAbout_, *aExit_;
    QAction* aTab_[3];
    QAction *aFind_, *aSetDates_, *aFilter_, *aAddFiles_, *aAddFolders_, *aRemoveSel_, *aRemoveAll_, *aRemoveDead_, *aPreview_, *aChangedOnly_, *aShowHidden_;
    QAction *aBatchAdd_, *aBatchEdit_, *aBatchRemoveSel_, *aBatchClear_, *aBatchOpen_, *aBatchSave_;
    QAction *aLogFilter_, *aLogOk_, *aLogError_, *aLogNot_, *aLogClear_, *aLogSave_, *aLogCopy_;
    QAction *aUp_, *aDown_, *aTop_, *aBottom_;
    QAction *aSelAll_, *aSelNone_, *aSelInvert_, *aUnsort_;
};
