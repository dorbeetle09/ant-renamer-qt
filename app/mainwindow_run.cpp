#include "mainwindow_internal.h"

#include <QEventLoop>
#include <QList>
#include <QLockFile>
#include <QProgressDialog>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QStringView>

#include <cstdio>
#include <utility>

// MainWindow: running the batch (worker thread, progress, undo), the log and the command line.

// --- running ---
// Hidden or system files are rarely meant to be renamed: ask first. False when the user backs out.
bool MainWindow::confirmHiddenFiles() {
    int hidden = 0;
    if (aShowHidden_->isChecked()) {
        for (size_t i = 0; i < files_.size(); ++i) {
            hidden += files_.at(i).hidden;
        }
    }
    if (hidden && silent_) {  // nobody to ask: nothing is renamed
        quitSilently(2);
        return false;
    }
    return !hidden || QMessageBox::warning(this, windowTitle(),
                                           tr_("%1 hidden or system file(s) are in the list and will be renamed. Renaming them "
                                               "can break programs or the system. Continue?")
                                               .arg(hidden),
                                           QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}

// Fast static pre-check: true only if some action in `plan` could drop or break a file's extension.
// Avoids probing large lists (and disk I/O like EXIF/MP3/EPUB/hashes) when the plan cannot lose extensions.
static bool planCanLoseExt(const ActionList& plan) {
    auto hasSeparator = [](const QString& text) { return text.contains(u'\\') || lastDelim(text) >= 0; };
    // A literal suffix can be quoted, escaped or consumed by an unknown tag. Only skip simple, known masks.
    auto maskPreservesExt = [](const QString& mask, ActionType type) {
        if (!mask.endsWith(u"%ext%"_s) || mask.contains(u'"') || mask.contains(u'$') || mask.contains(QChar(0))) {
            return false;
        }
        const auto prefix = QStringView(mask).chopped(5);
        bool hasBase = false;
        for (qsizetype i = 0; i < prefix.size(); ++i) {
            if (prefix[i] != u'%') {
                if (isDelim(prefix[i])) {
                    return false;
                }
                hasBase |= !prefix[i].isSpace();
                continue;
            }
            const auto end = prefix.indexOf(u'%', i + 1);
            if (end < 0) {
                return false;
            }
            const auto tag = prefix.mid(i + 1, end - i - 1);
            if (tag != u"name" && tag != u"ext" && !(type == ActionType::Enum && tag == u"num") &&
                !(type == ActionType::Random && tag == u"random") &&
                !((type == ActionType::MP3Tag || type == ActionType::Epub) && (tag == u"author" || tag == u"title"))) {
                return false;
            }
            // Metadata may be empty even when another field of the same file is present.
            hasBase |= tag != u"author" && tag != u"title";
            i = end;
        }
        return hasBase;
    };
    auto dateMaskEndsWithExt = [](const QString& mask) {
        if (!mask.endsWith(u'e')) {
            return false;
        }
        QChar quote;
        bool hasBase = false;
        for (const QChar c : QStringView(mask).chopped(1)) {
            if (c == u'"' || c == u'\'') {
                quote = quote == c ? QChar() : quote.isNull() ? c : quote;
            } else if (isDelim(c)) {
                hasBase = false;
            } else if (!c.isSpace()) {
                hasBase = true;
            }
        }
        return quote.isNull() && hasBase;
    };
    for (size_t i = 0; i < plan.size(); ++i) {
        const Action& a = plan.at(i);
        switch (a.type()) {
            case ActionType::MoveString:
            case ActionType::Case:
                break;
            case ActionType::ChangeExt: {
                const auto& ce = static_cast<const ActionChangeExt&>(a);
                const bool ok = ce.noReplace ? hasExplicitExt(u"a.x"_s + ce.newExtension)
                                             : hasExplicitExt(u"a"_s + ce.newExtension);
                if (!ok) {
                    return true;
                }
                break;
            }
            case ActionType::StringRepl: {
                const auto& sr = static_cast<const ActionStringRepl&>(a);
                if (sr.inclExt || sr.onlyExt || sr.replace.isEmpty() || hasSeparator(sr.search) || hasSeparator(sr.replace)) {
                    return true;
                }
                break;
            }
            case ActionType::MultstrRepl:
            case ActionType::CharDel:
                return true;  // deleting the whole base leaves only a leading dot
            case ActionType::StringInsert: {
                const auto& ins = static_cast<const ActionStringIns&>(a);
                if (ins.ext || hasSeparator(ins.newString)) {
                    return true;
                }
                break;
            }
            case ActionType::FromList: {
                const auto& fl = static_cast<const ActionFromList&>(a);
                if (!fl.appendExt || fl.onlyExt || hasSeparator(fl.listContents)) {
                    return true;
                }
                break;
            }
            case ActionType::Enum: {
                const auto& enumeration = static_cast<const ActionEnum&>(a);
                // Letter numbering yields an empty string at zero or below.
                if (enumeration.numStyle != 0 || !maskPreservesExt(enumeration.mask, a.type())) {
                    return true;
                }
                break;
            }
            case ActionType::Random:
                if (!maskPreservesExt(static_cast<const ActionRandom&>(a).mask, a.type())) {
                    return true;
                }
                break;
            case ActionType::DateTime:
                if (!dateMaskEndsWithExt(static_cast<const ActionDateTime&>(a).mask)) {
                    return true;
                }
                break;
            case ActionType::MP3Tag:
                if (!maskPreservesExt(static_cast<const ActionMP3&>(a).mask, a.type())) {
                    return true;
                }
                break;
            case ActionType::Exif:
                if (!maskPreservesExt(static_cast<const ActionExif&>(a).mask, a.type())) {
                    return true;
                }
                break;
            case ActionType::Epub:
                if (!maskPreservesExt(static_cast<const ActionEpub&>(a).mask, a.type())) {
                    return true;
                }
                break;
            default:  // Regexp, Unknown
                return true;
        }
    }
    return false;
}

// Removing file extensions accidentally (e.g. forgetting the 'e' token in Date & time) makes files unopenable: warn first.
// Skipped for silent CLI runs and when the batch is explicitly a single "Remove extension" action.
bool MainWindow::confirmExtensionLoss() {
    if (silent_) {
        return true;
    }
    auto isIntentionalRemoval = [](const Action& a) {
        if (a.type() != ActionType::ChangeExt) {
            return false;
        }
        const auto& ce = static_cast<const ActionChangeExt&>(a);
        return !ce.noReplace && ce.newExtension.isEmpty();
    };
    ActionList tempBatch;
    ActionList* plan = &batch_;
    if (batch_.size() == 0) {
        auto a = panel_->makeAction(false);
        if (!a || isIntentionalRemoval(*a)) {
            return true;
        }
        tempBatch.add(std::move(a));
        plan = &tempBatch;
    } else if (batch_.size() == 1 && isIntentionalRemoval(batch_.at(0))) {
        return true;
    }
    if (!planCanLoseExt(*plan)) {
        return true;
    }
    // Keep every row in order: folders consume list entries, and the core applies skipHidden.
    QList<std::pair<QString, bool>> paths;
    paths.reserve(qsizetype(files_.size()));
    for (size_t i = 0; i < files_.size(); ++i) {
        const File& f = files_.at(i);
        paths.emplaceBack(f.filePath(), f.hidden);
    }
    if (paths.isEmpty()) {
        return true;
    }
    probing_ = true;
    setBusy(true);
    aGo_->setEnabled(false);
    const auto restore = qScopeGuard([this] {
        probing_ = false;
        setBusy(false);
        aGo_->setEnabled(true);
    });
    FileList probe;
    const bool savedStop = stopFlag().exchange(false);
    bool canceled = false;
    {
        QEventLoop loop;
        const int total = int(paths.size() * plan->size());
        QProgressDialog prog(tr_("Checking file extensions..."), tr_("Cancel"), 0, qMax(1, total), this);
        prog.setWindowModality(Qt::WindowModal);
        prog.setMinimumDuration(100000000);  // shown only by showTimer below
        prog.setAutoClose(false);
        prog.setAutoReset(false);
        bool done = false;
        connect(&prog, &QProgressDialog::canceled, &loop, [&] {
            if (!done) {
                canceled = true;
                stopFlag() = true;
            }
        });
        QTimer showTimer;
        showTimer.setSingleShot(true);
        connect(&showTimer, &QTimer::timeout, &prog, &QDialog::open);
        QThread* th = QThread::create([&] {
            for (const auto& [path, hidden] : std::as_const(paths)) {
                if (stopFlag()) {
                    return;
                }
                probe.add(path).hidden = hidden;
            }
            plan->perform(probe, Op::Preview, [&](File&, int batchPos, int idx) {
                if ((idx & 63) == 0) {
                    const int step = batchPos * int(probe.size()) + idx;
                    QMetaObject::invokeMethod(&prog, [&prog, step] { prog.setValue(step); }, Qt::QueuedConnection);
                }
            });
        });
        connect(th, &QThread::finished, &loop, [&] {
            done = true;
            loop.quit();
        }, Qt::QueuedConnection);
        th->start();
        showTimer.start(300);
        loop.exec();
        showTimer.stop();
        prog.hide();
        th->wait();
        delete th;
    }
    stopFlag() = savedStop;
    if (canceled) {
        return false;
    }
    int lost = 0;
    QString sampleOld, sampleNew;
    for (size_t i = 0; i < probe.size(); ++i) {
        const File& f = probe.at(i);
        if (f.isFolder() || f.preview.isEmpty()) {
            continue;
        }
        const QString& oldName = f.fileName();
        if (!hasSourceExt(oldName)) {
            continue;
        }
        const QString target = extractFileName(f.preview);
        if (target.compare(changeFileExt(oldName, QString()), Qt::CaseInsensitive) == 0 ||
            (!hasExplicitExt(target) && (!hasSourceExt(target) || !target.endsWith(extractFileExt(oldName), Qt::CaseInsensitive)))) {
            if (lost == 0) {
                sampleOld = oldName;
                sampleNew = f.preview;
            }
            ++lost;
        }
    }
    return !lost || QMessageBox::warning(
                        this, windowTitle(),
                        tr_("%1 file(s) will lose their file extension (e.g. %2 -> %3). This may make them unopenable. Continue?")
                            .arg(lost)
                            .arg(sampleOld, sampleNew),
                        QMessageBox::Yes | QMessageBox::No, QMessageBox::No) == QMessageBox::Yes;
}

// A preview needs the Preview column: show it, and say so once.
void MainWindow::showPreviewHint() {
    if (!fileView_->isColumnHidden(ColPreview)) {
        return;
    }
    fileView_->setColumnHidden(ColPreview, false);
    QSettings s = appSettings();
    if (!s.value(u"hints/showPreview"_s, true).toBool()) {
        return;
    }
    QMessageBox box(QMessageBox::Information, windowTitle(),
                    tr_("Preview column is now visible. If you want to hide it, click with the right mouse button on "
                        "the column headers of the files list."),
                    QMessageBox::Ok, this);
    auto* again = new QCheckBox(tr_("Do not show this hint again"));
    box.setCheckBox(again);
    box.exec();
    if (again->isChecked()) {
        s.setValue(u"hints/showPreview"_s, false);
    }
}

void MainWindow::run(Op op, int undoCount, int undoSession) {
    if (quitting_) {
        return;
    }
    if (isBusy()) {
        QMessageBox::information(this, windowTitle(), tr_("Application is busy: Renaming operation in progress."));
        return;
    }
    if (op == Op::Undo) {
        refreshHistory();
    }
    if (op == Op::Undo ? journal_.size() == 0
                       : (files_.size() == 0 ||
                          (batch_.size() == 0 && panel_->currentIndex() < 0 && op != Op::SetDates))) {
        if (silent_) {
            quitSilently(2);
            return;
        }
        QMessageBox::warning(this, windowTitle(),
                             op == Op::Undo ? tr_("Nothing to undo: no renaming pass in the history.")
                                            : tr_("Nothing to do: please select at least one file and an action to perform."));
        if (op != Op::Undo) {
            showTab(1);
        }
        return;
    }
    if ((op == Op::Rename || dryRun_) && !confirmHiddenFiles()) {
        return;
    }
    renumberFiles();
    renumberActions();
    if (op == Op::Rename && !confirmExtensionLoss()) {
        return;
    }
    const AppOptions& o = appOptions();
    if (op != Op::Preview) {
        if (o.startSwitch >= 0) {
            showTab(o.startSwitch);
        }
        if (o.startClearLog) {
            logAction(0);
        }
    } else {
        if (!silent_) {
            showTab(0);
            showPreviewHint();
        }
    }
    runLogStart_ = logEntries_.size();
    runErrors_ = 0;
    runRenamed_ = 0;
    addLog(op == Op::Rename     ? tr_("Renaming process started")
           : op == Op::Preview  ? tr_("Refreshing preview")
           : op == Op::Undo     ? tr_("Undoing the last renaming passes")
                                : tr_("Setting the modification dates from the EXIF shooting dates"),
           State::Info);

    aStop_->setEnabled(true);
    aGo_->setEnabled(false);
    setStatus(0, tr_("Renaming files"));

    if (op != Op::Undo && op != Op::SetDates &&
        batch_.size() == 0) {  // empty batch: run the action configured on screen, then forget it
        auto a = panel_->makeAction(true);
        if (a) {
            Action* raw = a.get();
            batch_.add(std::move(a));
            addBatchItem(raw);
        }
        clearBatchAfter_ = true;
    } else {
        clearBatchAfter_ = op == Op::Rename && o.finishClearBatch;
    }
    if (op == Op::Rename) {
        for (size_t i = 0; i < batch_.size(); ++i) {
            addLog(u"%1. %2"_s.arg(i + 1).arg(batch_.at(i).description()), State::Info);
        }
    }

    stopFlag() = false;
    worker_ = new RenWorker(&batch_, &files_, op, undoCount, undoSession);
    connect(worker_, &RenWorker::progress, this, &MainWindow::onProgress, Qt::QueuedConnection);
    connect(worker_, &QThread::finished, this, &MainWindow::onFinished);
    setBusy(true);
    worker_->start();
}

void MainWindow::onProgress(const Snapshot& s) {
    const AppOptions& o = appOptions();
    runErrors_ += State(s.state) == State::Error;
    const bool dates = worker_ && worker_->op() == Op::SetDates;
    runRenamed_ += State(s.state) == State::Ok && (!s.from.isEmpty() || dates);  // from is set for a rename only
    if (!s.file) {
        addLog(s.description, State(s.state));
        return;
    }
    if (o.realtime) {
        if (QTreeWidgetItem* it =
                rows_.value(s.file)) {  // texts from the snapshot: the worker may already be editing this File again
            it->setText(ColFolder, s.folder);
            it->setText(ColFileName, s.name);
            it->setText(ColFullPath, s.folder + s.name);
            it->setText(ColExt, extractFileExt(s.name));
            it->setText(ColPreview, s.preview);
            markRefusedRow(it, s.preview.isEmpty() && (State(s.state) == State::Info || !s.description.isEmpty()), palette());
            markTooLongName(it, ColPreview, s.preview.isEmpty() ? QString() : s.folder + s.preview, palette());  // an absolute new name is read as a name in the folder here
            const bool hide = aChangedOnly_->isChecked() && !s.preview.isEmpty() && s.preview == s.name;
            it->setHidden(hide);
            if (hide) {
                it->setSelected(false);
            }
        }
    }
    if (o.genLog) {
        // CSV row: a renamed file shows its old and new names, any other one the reason (the end of the log text)
        QStringList row;
        if (State(s.state) == State::Ok && !s.from.isEmpty() && !dates) {
            const bool sameFolder = extractFilePath(s.from) == s.folder;
            row = {extractFilePath(s.from), extractFileName(s.from), sameFolder ? s.name : s.folder + s.name, QString()};
        } else {
            const int k = s.description.lastIndexOf(u": "_s);
            row = {s.folder, s.name, QString(),
                   State(s.state) == State::Ok && !dates ? tr_("Reverted") : s.description.mid(k < 0 ? 0 : k + 2)};
        }
        addLog(s.description, State(s.state), row);
    }
    if (o.realtime) {
        const int div = int(files_.size() * batch_.size());
        if (div > 0 && !(worker_ && worker_->op() == Op::Undo)) {
            setStatus(int(((qint64(s.batchPos) * int(files_.size())) + s.index + 1) * 100 / div), {});
        }
    }
}

// CSV of the log: Folder, Original name, New name, Reason (like the preview export, UTF-8 with BOM). Only file lines have a row.
static QByteArray logCsvLine(const QStringList& row) {
    QStringList q;
    for (const QString& v : row) {
        q << ren::csvField(v);
    }
    return (q.join(u';') + u"\r\n"_s).toUtf8();
}
static const QByteArray logCsvHeader = "\"Folder\";\"Original name\";\"New name\";\"Reason\"\r\n";

void MainWindow::onFinished() {
    // the queued progress signals were posted before finished(); drain them first
    QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);
    const Op op = worker_->op();
    worker_->deleteLater();
    worker_ = nullptr;
    setBusy(false);
    const AppOptions& o = appOptions();

    if (stopFlag()) {
        addLog(tr_("Operation stopped by user"), State::Info);
    }
    addLog(op == Op::Rename    ? tr_("Renaming process finished")
           : op == Op::Preview ? tr_("Preview process finished")
           : op == Op::SetDates ? tr_("Date setting process finished")
                               : tr_("Revert process finished"),
           State::Info);
    const QString summary = op == Op::Rename     ? tr_("Files renamed: %1, errors: %2").arg(runRenamed_).arg(runErrors_)
                            : op == Op::SetDates ? tr_("Dates changed: %1, errors: %2").arg(runRenamed_).arg(runErrors_)
                                                 : QString();
    if (!summary.isEmpty()) {
        addLog(summary, runErrors_ ? State::Error : State::Info);
    }
    if (op != Op::Preview && o.finishSwitch >= 0) {
        showTab(o.finishSwitch);
    }
    if (clearBatchAfter_) {
        clearBatch();
    }
    if (o.finishClearFiles && op != Op::Preview) {
        removeAllFiles();
    }
    if (o.saveLog && op != Op::Preview && !o.saveLogFile.isEmpty()) {
        QFile f(o.saveLogFile);
        if (f.open(QIODevice::WriteOnly | (o.saveLogAppend ? QIODevice::Append : QIODevice::Truncate))) {
            const bool csv = o.saveLogFile.endsWith(u".csv"_s, Qt::CaseInsensitive);
            if (f.size() == 0) {
                f.write("\xEF\xBB\xBF");  // BOM: Excel reads the accents
                if (csv) {
                    f.write(logCsvHeader);
                }
            }
            for (size_t i = qMin(runLogStart_, logEntries_.size()); i < logEntries_.size(); ++i) {  // this run only
                const LogEntry& e = logEntries_[i];
                if ((e.state == State::Ok && !logSaveOk_) || (e.state == State::Error && !logSaveError_) ||
                    (e.state == State::NotRenamed && !logSaveNot_)) {
                    continue;  // --log-keep
                }
                const char* mark = e.state == State::NotRenamed ? " "
                                   : e.state == State::Ok       ? "v"
                                   : e.state == State::Error    ? "x"
                                                                : nullptr;
                if (csv) {
                    if (!e.row.isEmpty()) {
                        f.write(logCsvLine(e.row));
                    }
                } else if (mark) {
                    f.write(QByteArray(mark) + '\t' + e.text.toUtf8() + "\r\n");
                }
            }
        } else {
            addLog(tr_("Could not write %1").arg(native(o.saveLogFile)),
                   State::Error);  // a log line, not a dialog: -g -x runs unattended
        }
    }
    aGo_->setEnabled(true);
    aStop_->setEnabled(false);
    if (op != Op::Preview) {
        saveHistory();
    }
    updateUndoState();
    setStatus();
    statusLabel_->setText(summary);  // stays until the next run: the user sees at once that it is done
    updateAllItems();
    updateSamplePreview();
    if (dryRun_ && op == Op::Preview) {
        // stdout: "old -> new" for each file that would change. stderr: what the real run would refuse (one line per file, with
        // the reason) and the totals. The exit code is the one the real run would give: a name already used, given twice,
        // empty or a missing file is an error (1), an action that leaves a file alone is not.
        auto out = [](FILE* f, const QString& text) {  // UTF-8 whatever the code page of the console
            const QByteArray b = (text + u'\n').toUtf8();
            fwrite(b.constData(), 1, size_t(b.size()), f);
        };
        int shown = 0, refused = 0, skipped = 0;
        for (const ren::DryRunLine& l : ren::dryRunPlan(files_)) {
            using K = ren::DryRunLine::Kind;
            if (l.kind == K::Rename) {
                const bool sameFolder = QFileInfo(l.from).absolutePath() == QFileInfo(l.to).absolutePath();
                out(stdout, native(l.from) + u" -> "_s + (sameFolder ? QFileInfo(l.to).fileName() : native(l.to)));
                ++shown;
            } else if (l.kind == K::Refused) {
                out(stderr, u"Refused: %1: %2"_s.arg(native(l.from), l.reason));
                ++refused;
                runErrors_ += l.error;
            } else if (l.kind == K::Skipped) {
                out(stderr, u"Skipped: %1: %2"_s.arg(native(l.from), l.reason));
                ++skipped;
            }
        }
        QString total = u"Dry run: %1 file(s) would be renamed"_s.arg(shown);
        total += refused ? u", %1 refused"_s.arg(refused) : QString();
        total += skipped ? u", %1 skipped"_s.arg(skipped) : QString();
        out(stderr, total + u", nothing was changed"_s);
        fflush(stdout);
    }
    if (exitAfterRun_ && silent_) {
        quitSilently(runErrors_ ? 1 : 0);
    } else if (exitAfterRun_) {
        close();
    }
}

// Posted from the event loop so it works before exec() has started. closeEvent() is avoided: the window was never shown
// and must not overwrite the saved geometry.
void MainWindow::quitSilently(int code) {
    if (quitting_) {  // the first reason is the one that counts
        return;
    }
    quitting_ = true;
    QTimer::singleShot(0, qApp, [code] { QCoreApplication::exit(code); });
}

// During a run the lists, the batch and the options belong to the worker thread. Handlers also test isBusy(); disabling
// the actions makes that visible and stops their shortcuts.
void MainWindow::setBusy(bool busy) {
    for (QAction* a :
         {aSetDates_, aOptions_, aAddFiles_, aAddFolders_, aRemoveSel_, aRemoveAll_, aRemoveDead_, aFilter_, aPreview_, aChangedOnly_, aShowHidden_,
          aBatchAdd_, aBatchRemoveSel_, aBatchClear_, aBatchOpen_, aBatchSave_, aUp_, aDown_, aTop_, aBottom_, aUnsort_}) {
        a->setEnabled(!busy);
    }
    if (editBar_) {
        editBar_->setEnabled(!busy);
    }
    if (findDialog_) {
        findDialog_->setEnabled(!busy);
    }
    aFind_->setEnabled(!busy);
    fileView_->setEnabled(!busy);
    batchView_->setEnabled(!busy);
    aBatchEdit_->setEnabled(!busy && newUi_ && batchView_->selectedItems().size() == 1);
    aUndo_->setEnabled(!busy && journal_.size() > 0);
    aHistory_->setEnabled(!busy && journal_.size() > 0);
    if (panel_) {
        panel_->setEnabled(!busy);
    }
}

void MainWindow::updateUndoState() {
    setBusy(isBusy());
}

// A `-q` run (no window, no instance lock) can write the history file while this window is open. Its passes are merged in
// before this window writes the file or undoes something, so neither run loses the passes of the other.
void MainWindow::refreshHistory() {
    if (QFile f(historyFile()); f.open(QIODevice::ReadOnly) && journal_.mergeFromJson(f.readAll()) > 0) {
        updateUndoState();
    }
}

// The history is written after every run, so it survives a crash. A failure is silent.
void MainWindow::saveHistory() {
    const QString path = historyFile();
    QLockFile lock(path + u".lock"_s);  // two runs writing at once: read, merge and write as one step
    lock.setStaleLockTime(15000);
    lock.tryLock(3000);
    if (QFile f(path); f.open(QIODevice::ReadOnly)) {
        journal_.mergeFromJson(f.readAll());
    }
    if (journal_.size() == 0) {
        QFile::remove(path);
    } else if (QSaveFile f(path); f.open(QIODevice::WriteOnly)) {
        f.write(journal_.toJson());
        f.commit();
    }
}

// The passes of the history, newest first. Undo goes back linearly: choosing a pass undoes it and every pass after it.
void MainWindow::showHistory() {
    refreshHistory();
    if (isBusy() || journal_.size() == 0) {
        return;
    }
    QDialog dlg(this);
    dlg.setWindowTitle(tr_("Renaming history"));
    auto* lay = new QVBoxLayout(&dlg);
    lay->addWidget(
        new QLabel(tr_("Passes, newest first, by session (kept when the program is closed). Inside a session, passes are "
                       "undone one after the other from the last one: choosing a pass undoes it and the passes made after it "
                       "in the same session. The other sessions are not touched.")));
    dynamic_cast<QLabel*>(lay->itemAt(0)->widget())->setWordWrap(true);
    auto* list = new QListWidget;
    const auto& passes = journal_.passes();
    int shownSession = -1;
    for (auto it = passes.rbegin(); it != passes.rend(); ++it) {
        if (it->session != shownSession) {  // a heading for each session, dated by its first pass
            shownSession = it->session;
            const auto first = std::find_if(passes.begin(), passes.end(), [&](const ren::Pass& p) { return p.session == shownSession; });
            auto* head = new QListWidgetItem(tr_("Session of %1").arg(QLocale().toString(first->when, QLocale::ShortFormat)), list);
            head->setFlags(Qt::NoItemFlags);
            QFont f = head->font();
            f.setBold(true);
            head->setFont(f);
        }
        auto* item = new QListWidgetItem(tr_("#%1  %2  -  %3 move(s)  -  %4")
                                             .arg(it->number)
                                             .arg(QLocale().toString(it->when, QLocale::ShortFormat))
                                             .arg(it->moves.size())
                                             .arg(it->summary),
                                         list);
        item->setData(Qt::UserRole, it->session);
        item->setData(Qt::UserRole + 1, it->number);
    }
    list->setCurrentRow(1);  // row 0 is the heading of the newest session
    lay->addWidget(list, 1);
    auto* box = new QDialogButtonBox(QDialogButtonBox::Close);
    auto* undoBtn = box->addButton(tr_("Undo up to this pass"), QDialogButtonBox::AcceptRole);
    // A pass that cannot be undone (file deleted or changed outside the program) blocks the ones before it: a way out.
    auto* clearBtn = box->addButton(tr_("Clear the history"), QDialogButtonBox::ResetRole);
    connect(clearBtn, &QPushButton::clicked, &dlg, [this, &dlg] {
        if (QMessageBox::question(&dlg, windowTitle(), tr_("Forget all the passes? They can no longer be undone.")) ==
            QMessageBox::Yes) {
            journal_.clear();
            saveHistory();
            updateUndoState();
            dlg.reject();
        }
    });
    connect(box, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(box, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    connect(list, &QListWidget::itemDoubleClicked, undoBtn, &QPushButton::click);
    lay->addWidget(box);
    dlg.resize(620, 360);
    if (dlg.exec() != QDialog::Accepted) {
        return;
    }
    const QListWidgetItem* chosen = list->currentItem();
    if (!chosen || !chosen->data(Qt::UserRole).isValid()) {
        return;
    }
    const int session = chosen->data(Qt::UserRole).toInt(), number = chosen->data(Qt::UserRole + 1).toInt();
    const int count = int(std::count_if(passes.begin(), passes.end(), [&](const ren::Pass& p) { return p.session == session && p.number >= number; }));
    if (count > 1 && QMessageBox::question(this, windowTitle(), tr_("Undo %1 passes?").arg(count)) != QMessageBox::Yes) {
        return;
    }
    run(Op::Undo, count, session);
}

// --- log ---
void MainWindow::addLog(const QString& text, State st, const QStringList& row) {
    if (text.isEmpty()) {
        return;
    }
    logEntries_.push_back({text, st, row});
    const bool shown = (st == State::Ok && logShowOk_) || (st == State::Error && logShowError_) ||
                       (st == State::NotRenamed && logShowNot_) || st == State::Info;
    if (!shown) {
        return;
    }
    auto* item = new QListWidgetItem(text, logView_);
    // dark red or navy on a dark background cannot be read: lighter shades there
    static const QColor light[] = {QColor(0, 0, 128), QColor(0, 128, 0), QColor(128, 0, 0), QColor(128, 128, 128)};
    static const QColor dark[] = {QColor(0x7a, 0xb4, 0xff), QColor(0x6f, 0xd0, 0x6f), QColor(0xff, 0x7b, 0x7b),
                                  QColor(0xaa, 0xaa, 0xaa)};
    const QColor* colors = isDarkPalette(logView_->palette()) ? dark : light;
    item->setForeground(colors[int(st)]);
    if (currentTab_ == 2 || singleScreen_) {
        if (!logScrollTimer_) {
            logScrollTimer_ = new QTimer(this);
            logScrollTimer_->setSingleShot(true);
            connect(logScrollTimer_, &QTimer::timeout, this, [this] {
                if (logView_) {
                    logView_->scrollToBottom();
                }
            });
        }
        if (!logScrollTimer_->isActive()) {
            logScrollTimer_->start(50);
        }
    }
}

void MainWindow::rebuildLog() {
    const auto all = logEntries_;
    logEntries_.clear();
    logView_->clear();
    for (const LogEntry& e : all) {
        addLog(e.text, e.state, e.row);
    }
}

void MainWindow::logAction(int which) {
    if (which == 0) {
        logEntries_.clear();
        logView_->clear();
        return;
    }
    QStringList lines;
    for (int i = 0; i < logView_->count(); ++i) {
        lines << logView_->item(i)->text();
    }
    if (which == 2) {
        QApplication::clipboard()->setText(lines.join(u'\n'));
    } else {
        const QString csvFilter = tr_("CSV file (*.csv)");
        QString filter;
        QString p = QFileDialog::getSaveFileName(this, tr_("Save log"), {}, csvFilter + u";;"_s + tr_("Text files (*.log *.txt)"),
                                                 &filter);
        if (p.isEmpty()) {
            return;
        }
        p = withLogExtension(p, filter == csvFilter);
        const bool csv = p.endsWith(u".csv"_s, Qt::CaseInsensitive);
        QFile f(p);
        if (f.open(QIODevice::WriteOnly)) {  // not Text: the lines already end with CRLF, Text would make it CR CR LF
            if (csv) {  // the entries shown, with their status
                QByteArray out = "\xEF\xBB\xBF" + logCsvHeader;
                for (const LogEntry& e : logEntries_) {
                    if (!e.row.isEmpty() && ((e.state == State::Ok && logShowOk_) || (e.state == State::Error && logShowError_) ||
                        (e.state == State::NotRenamed && logShowNot_))) {
                        out += logCsvLine(e.row);
                    }
                }
                f.write(out);
            } else {
                f.write(lines.join(u"\r\n"_s).toUtf8());
            }
        } else {
            QMessageBox::critical(this, windowTitle(), tr_("Could not write %1").arg(native(p)));
        }
    }
}

// --- command line ---
// --dry-run    silent preview: prints "old -> new" on stdout for files that change, renames nothing (exit codes like -q)
// -b file.arb  load a batch      -g  start renaming      -x  exit when finished
// -q           silent: no window, no dialog; same as -g -x, the exit code tells how it went
// --set-dates-from-exif  instead of renaming: the modification date of the files becomes their EXIF shooting date. With -g or
//              -q it runs at once (the option is the consent); alone, the window shows the table of the dates and asks.
// -a[fFr]      what the following paths add: f = files, F = folders, r = recursive; wildcards allowed
// Which files stay, once all the paths are added (every criterion that is given must hold):
// --filter-name MASKS  names that fit one of the masks (* and ?, separated by ;)   --filter-regex EXPR  a regular expression
// --filter-case        names are compared with the case          --filter-remove  take out the files that match, keep the others
// --filter-date modified|created|shot   the date the next four look at (default modified; shot = EXIF, else modified)
// --filter-from DATE  --filter-to DATE        yyyy-MM-dd or yyyy-MM-ddTHH:mm[:ss]   (a date alone as --filter-to: the whole day)
// --filter-time-from HH:mm[:ss]  --filter-time-to HH:mm[:ss]   time of the day, whatever the day (from after to: across midnight)
// --filter-min-size N  --filter-max-size N    bytes, or with K, M, G (1K = 1024 bytes)
// --log-keep ok,error,unchanged   what the log file (Options, "Save log to file") keeps for this run; the default is everything
// Exit code 4: an option of the line is not understood (nothing was renamed).
void MainWindow::processCommandLine(const QStringList& args) {
    dryRun_ = args.contains(u"--dry-run"_s);
    silent_ = args.contains(u"-q"_s) || dryRun_;
    bool go = silent_, exit = silent_;
    bool setDates = false;  // --set-dates-from-exif
    AddChoice add{false, false, false};
    bool haveAdd = false;
    ren::FileFilter flt;  // --filter-*
    bool filterRemove = false;
    QStringList argErrors;
    // value of the option at args[i]: the next argument, or an error
    auto value = [&](int& i) -> QString {
        if (i + 1 >= args.size()) {
            argErrors << tr_("%1 needs a value").arg(args[i]);
            return {};
        }
        return args[++i];
    };
    const QString start = QDir::currentPath();
    for (int i = 0; i < args.size(); ++i) {
        const QString& a = args[i];
        if (a == u"--shell") {  // Explorer context menu: everything after it is a path
            addShellPaths(args.mid(i + 1));
            break;
        }
        if (a.startsWith(u"--filter-") || a == u"--log-keep") {
            const QString& opt = a;  // value(i) moves i, not a: a still names this option
            if (opt == u"--filter-case") {
                flt.name.caseSensitive = true;
            } else if (opt == u"--filter-remove") {
                filterRemove = true;
            } else {
                const QString v = value(i);
                if (v.isNull()) {
                    continue;  // "needs a value" is already noted
                }
                bool ok = true;
                QDateTime d;
                QTime t;
                qint64 n = 0;
                if (opt == u"--filter-name" || opt == u"--filter-regex") {
                    flt.name.pattern = v;
                    flt.name.regex = opt == u"--filter-regex";
                    const QString err = flt.name.error();
                    if (!err.isEmpty()) {
                        argErrors << tr_("This regular expression is not valid: %1").arg(err);
                    }
                } else if (opt == u"--filter-date") {
                    const QString k = v.toLower();
                    ok = k == u"modified" || k == u"created" || k == u"shot";
                    flt.kind = k == u"created" ? ren::FileFilter::DateKind::Created
                               : k == u"shot"  ? ren::FileFilter::DateKind::Shot
                                               : ren::FileFilter::DateKind::Modified;
                } else if (opt == u"--filter-from" || opt == u"--filter-to") {
                    ok = ren::parseFilterDate(v, opt == u"--filter-to", d);
                    (opt == u"--filter-from" ? flt.from : flt.to) = d;
                } else if (opt == u"--filter-time-from" || opt == u"--filter-time-to") {
                    ok = ren::parseFilterTime(v, t);
                    if (opt == u"--filter-time-from") {
                        flt.timeFrom = t;
                    } else {
                        flt.timeTo = t.addMSecs(999);  // up to the end of the last second, like the dialog
                    }
                } else if (opt == u"--filter-min-size" || opt == u"--filter-max-size") {
                    ok = ren::parseFilterSize(v, n);
                    (opt == u"--filter-min-size" ? flt.minSize : flt.maxSize) = n;
                } else if (opt == u"--log-keep") {
                    logSaveOk_ = logSaveError_ = logSaveNot_ = false;
                    for (const QString& w : v.toLower().split(QRegularExpression(u"[,;]"_s), Qt::SkipEmptyParts)) {
                        if (w.trimmed() == u"ok") {
                            logSaveOk_ = true;
                        } else if (w.trimmed() == u"error") {
                            logSaveError_ = true;
                        } else if (w.trimmed() == u"unchanged") {
                            logSaveNot_ = true;
                        } else {
                            ok = false;
                        }
                    }
                } else {
                    argErrors << tr_("Unknown option %1").arg(opt);
                    continue;
                }
                if (!ok) {
                    argErrors << tr_("%1: the value \"%2\" is not understood").arg(opt, v);
                }
            }
            continue;
        }
        if (a == u"-b" && i + 1 < args.size()) {
            openBatchFile(QDir(start).absoluteFilePath(args[++i]));
        } else if (a == u"-q" || a == u"--dry-run") {  // read before the loop (silent_, dryRun_)
            continue;
        } else if (a == u"--set-dates-from-exif") {
            setDates = true;
            if (dryRun_) {
                argErrors << QStringLiteral("--dry-run and --set-dates-from-exif cannot be used together");
            }
        } else if (a == u"-g") {
            go = true;
        } else if (a == u"-x") {
            exit = true;
        } else if (a.startsWith(u"-a")) {
            haveAdd = true;
            add = {a.contains(u'f'), a.contains(u'F'), a.contains(u'r')};
        } else if (!haveAdd || !add.any()) {
            const QString p = QDir(start).absoluteFilePath(a);
            if (a.endsWith(u".arb", Qt::CaseInsensitive)) {
                openBatchFile(p);
            } else if (QFileInfo(p).isDir()) {
                const AddChoice legacy{true, false, true};
                addFiles({p}, &legacy);
            } else if (QFileInfo(p).isFile()) {
                addFile(native(p));
            }
        } else {
            const QFileInfo fi(
                QDir::cleanPath(QDir(start).absoluteFilePath(a)));  // cleanPath drops a trailing slash: "d:\Data\" is "d:\Data"
            const QString mask =
                fi.fileName() == u"*.*" ? u"*"_s : fi.fileName();  // "*.*" is "everything" for the user; for Qt it needs a dot
            const auto found =
                QDir(fi.absolutePath()).entryInfoList({mask}, QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden);
            for (const QFileInfo& m : found) {
                if (m.isDir()) {
                    if (add.folders) {
                        addFile(native(m.absoluteFilePath()));
                    }
                    if (add.recursive) {
                        addFolderContents(m.absoluteFilePath(), add);
                    }
                } else if (add.files) {
                    addFile(native(m.absoluteFilePath()));
                }
            }
        }
    }
    if (!argErrors.isEmpty()) {  // nothing is renamed with a line that is not understood
        if (silent_) {
            for (const QString& e : std::as_const(argErrors)) {
                fprintf(stderr, "%s\n", qPrintable(e));
            }
            quitSilently(4);
        } else {
            QMessageBox::warning(this, QStringLiteral("Ant Renamer Qt"), argErrors.join(u'\n'));
            if (exit) {
                QTimer::singleShot(0, this, [this] { close(); });
            }
        }
        return;
    }
    if (!flt.isEmpty()) {  // after every path is added: the filter works on the whole list
        const int gone = applyFileFilter(flt, !filterRemove);
        addLog(tr_("Filter: %1 file(s) taken out of the list").arg(gone), State::Info);
    }
    const QString message = statusLabel_->text();  // e.g. "No file found in ...": setStatus() would wipe it
    setStatus();
    statusLabel_->setText(message);
    updateSamplePreview();
    if (go && files_.size() > 0) {
        exitAfterRun_ = exit;
        run(dryRun_ ? Op::Preview : setDates ? Op::SetDates : Op::Rename);
    } else if (setDates && files_.size() > 0) {  // without -g or -q: the window asks first, with the table of the dates
        QTimer::singleShot(0, this, [this] { setDatesFromExif(); });
    } else if (silent_) {
        quitSilently(2);  // no file to rename
    } else if (exit) {
        QTimer::singleShot(0, this, [this] { close(); });  // from the event loop, so quitting always works
    }
}
