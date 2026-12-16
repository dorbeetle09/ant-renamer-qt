#include "actionpanel.h"

#include "appsettings.h"
#include "lngtranslator.h"

#include <QApplication>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QCompleter>
#include <QFile>
#include <QFileDialog>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSettings>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QSplitter>
#include <QStackedWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QXmlStreamReader>

#include <cmath>

using namespace ren;
using namespace Qt::StringLiterals;

// --- HistoryCombo ---
HistoryCombo::HistoryCombo() {
    setEditable(true);
    setInsertPolicy(QComboBox::NoInsert);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    lineEdit()->installEventFilter(this);
}

// First click selects the whole text, a second places the cursor. QComboBox hands focus-in to its line edit directly (an
// event filter there never sees it): focusInEvent remembers a mouse focus and the release selects all, unless a selection was
// dragged.
void HistoryCombo::focusInEvent(QFocusEvent* e) {
    selectOnRelease_ = e->reason() == Qt::MouseFocusReason;
    QComboBox::focusInEvent(e);
}

bool HistoryCombo::eventFilter(QObject* o, QEvent* e) {
    if (o == lineEdit() && e->type() == QEvent::MouseButtonRelease && selectOnRelease_) {
        selectOnRelease_ = false;
        if (!lineEdit()->hasSelectedText()) {
            lineEdit()->selectAll();
        }
    }
    return QComboBox::eventFilter(o, e);
}

void HistoryCombo::remember() {
    const QString t = currentText();
    if (t.isEmpty()) {
        return;
    }
    const int i = findText(t, Qt::MatchExactly);
    if (i >= 0) {
        removeItem(i);
    }
    insertItem(0, t);
    setCurrentIndex(0);
    while (count() > qMax(1, appOptions().historyMax)) {
        removeItem(count() - 1);
    }
}

// --- control <-> action member ---
namespace {
using Radios = std::vector<QRadioButton*>;

int checkedIndex(const Radios& r) {
    for (size_t i = 0; i < r.size(); ++i) {
        if (r[i]->isChecked()) {
            return int(i);
        }
    }
    return 0;
}
void checkIndex(const Radios& r, int i) {
    if (i >= 0 && i < int(r.size())) {
        r[size_t(i)]->setChecked(true);
    }
}

void read(const QComboBox* c, QString& v) { v = c->currentText(); }
void write(QComboBox* c, const QString& v) { c->setCurrentText(v); }
void read(const QCheckBox* c, bool& v) { v = c->isChecked(); }
void write(QCheckBox* c, bool v) { c->setChecked(v); }
void read(const QSpinBox* s, int& v) { v = s->value(); }
void write(QSpinBox* s, int v) { s->setValue(v); }
void read(const QPlainTextEdit* e, QString& v) { v = e->toPlainText(); }
void write(QPlainTextEdit* e, const QString& v) { e->setPlainText(v); }
void read(const Radios& r, int& v) { v = checkedIndex(r); }
void write(const Radios& r, int v) { checkIndex(r, v); }
void read(const Radios& r, bool& v) { v = checkedIndex(r) == 0; }  // "From begin" / "From end"
void write(const Radios& r, bool v) { checkIndex(r, v ? 0 : 1); }

void remember(QComboBox* c) {
    if (auto* h = dynamic_cast<HistoryCombo*>(c)) {
        h->remember();
    }
}
void remember(void*) {}
void remember(const Radios&) {}
}  // namespace

template <class A, class Wd, class T>
void ActionPanel::bind(const Wd& control, T A::*member) {
    binds_[size_t(A().type())].push_back(
        {[control, member](Action& a, bool history) {
             read(control, static_cast<A&>(a).*member);
             if (history) {
                 remember(control);
             }
         },
         [control, member](const Action& a) { write(control, static_cast<const A&>(a).*member); }});
}

template <class A, class To, class From>
void ActionPanel::bindFn(const To& to, const From& from) {
    binds_[size_t(A().type())].push_back(
        {[to](Action& a, bool history) { to(static_cast<A&>(a), history); }, [from](const Action& a) { from(static_cast<const A&>(a)); }});
}

static const char* const kNames[] = {
    QT_TRANSLATE_NOOP("Ren", "Change extension"),
    QT_TRANSLATE_NOOP("Ren", "String replacement"),
    QT_TRANSLATE_NOOP("Ren", "Multiple string replacement"),
    QT_TRANSLATE_NOOP("Ren", "String insertion"),
    QT_TRANSLATE_NOOP("Ren", "Move string"),
    QT_TRANSLATE_NOOP("Ren", "Characters deletion"),
    QT_TRANSLATE_NOOP("Ren", "Enumeration"),
    QT_TRANSLATE_NOOP("Ren", "Use mp3 tag info"),
    QT_TRANSLATE_NOOP("Ren", "Use date & time"),
    QT_TRANSLATE_NOOP("Ren", "Random names"),
    QT_TRANSLATE_NOOP("Ren", "Change case"),
    QT_TRANSLATE_NOOP("Ren", "Take names from list"),
    QT_TRANSLATE_NOOP("Ren", "Regular expression"),
    QT_TRANSLATE_NOOP("Ren", "Use EXIF info"),
    QT_TRANSLATE_NOOP("Ren", "Use EPUB info"),
};

// A preset name as a settings key: "/" and "\" would open a sub-group.
static QString presetId(const QString& name) {
    return QString(name).trimmed().replace(u'/', u'-').replace(u'\\', u'-');
}

ActionPanel::ActionPanel(QWidget* parent) : QWidget(parent), binds_(std::size(kNames)) {
    auto* split = new QSplitter(Qt::Horizontal);
    split->setChildrenCollapsible(false);
    list_ = new QListWidget;
    list_->setToolTip(tr("Actions list"));
    for (const char* n : kNames) {
        auto* it = new QListWidgetItem(QCoreApplication::translate("Ren", n), list_);
        it->setSizeHint(QSize(0, 20));
    }
    pages_ = new QStackedWidget;
    split->addWidget(list_);
    auto* right = new QWidget;
    auto* rv = new QVBoxLayout(right);
    rv->setContentsMargins(0, 0, 0, 0);
    rv->addWidget(pages_, 1);
    presetBar_ = new QWidget;
    auto* pb = new QHBoxLayout(presetBar_);
    pb->setContentsMargins(8, 0, 8, 4);
    pb->addWidget(new QLabel(tr("Presets:")));
    presetName_ = new QComboBox;
    presetName_->setEditable(true);
    presetName_->setInsertPolicy(QComboBox::NoInsert);
    presetName_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    pb->addWidget(presetName_, 1);
    auto* save = new QPushButton(tr("Save"));
    auto* del = new QPushButton(tr("Delete"));
    presetName_->setObjectName(u"presetName"_s);  // the tests find them
    save->setObjectName(u"presetSave"_s);
    pb->addWidget(save);
    pb->addWidget(del);
    rv->addWidget(presetBar_);
    split->addWidget(right);
    split->setStretchFactor(1, 1);
    split->setSizes({200, 500});
    auto* l = new QVBoxLayout(this);
    l->setContentsMargins(0, 0, 0, 0);
    l->addWidget(split);

    buildPages();
    const auto presetKey = [this](const QString& name) {  // "/" would open a settings sub-group
        return u"presets/"_s + pageNames_[size_t(pages_->currentIndex())] + u'/' + presetId(name);
    };
    connect(save, &QPushButton::clicked, this, [this, presetKey] {
        const QString n = presetName_->currentText().trimmed();
        if (n.isEmpty() || pages_->currentIndex() < 1) {
            return;
        }
        QSettings s = appSettings();
        const QString prefix = pageNames_[size_t(pages_->currentIndex())] + u'/';
        for (const Field& f : fields_) {
            if (f.key.startsWith(prefix)) {
                s.setValue(presetKey(n) + u'/' + f.key.mid(prefix.size()), f.get());
            }
        }
        presetList();
        presetName_->setCurrentText(n);
    });
    connect(del, &QPushButton::clicked, this, [this, presetKey] {
        const QString n = presetName_->currentText().trimmed();
        if (n.isEmpty() || pages_->currentIndex() < 1) {
            return;  // an empty name would remove the key of every preset of the action
        }
        appSettings().remove(presetKey(n));
        presetList();
    });
    connect(presetName_, &QComboBox::activated, this, [this](int) { applyPreset(presetName_->currentText()); });
    connect(list_, &QListWidget::currentRowChanged, this, [this](int r) {
        pages_->setCurrentIndex(r + 1);  // page 0 is the empty one
        presetBar_->setVisible(r >= 0 && r != int(ren::ActionType::MultstrRepl));  // that one has its own sets
        presetList();
        emit changed();
    });
}

ActionPanel::~ActionPanel() = default;

// Presets shipped with the program, taken from the recipes of the user guide: by page, a name and the value of each control
// (the radio buttons by index). Every control that matters is given, so a preset does not depend on what was set before.
struct BuiltinPreset {
    QString name;
    QVariantMap values;
};
static QList<BuiltinPreset> builtinPresets(const QString& page) {
    using P = BuiltinPreset;
    const auto tr = [](const char* s) { return QCoreApplication::translate("ActionPanel", s); };
    if (page == u"StrRepl") {
        const auto plain = [](const QString& from, const QString& to) {
            return QVariantMap{{u"Search"_s, from}, {u"Repl"_s, to}, {u"All"_s, true}, {u"Case"_s, true}, {u"Ext"_s, false},
                               {u"OnlyExt"_s, false}, {u"Wildcards"_s, false}, {u"WhereAt"_s, 2}};
        };
        return {P{tr("Spaces to underscores"), plain(u" "_s, u"_"_s)}, P{tr("Underscores to spaces"), plain(u"_"_s, u" "_s)}};
    }
    if (page == u"StrIns") {
        return {P{tr("Suffix _web before the extension"), {{u"Str"_s, u"_web"_s}, {u"Pos"_s, 0}, {u"Dir"_s, 1}, {u"Ext"_s, false}}},
                P{tr("Prefix with the parent folder name"), {{u"Str"_s, u"%folder1%_"_s}, {u"Pos"_s, 0}, {u"Dir"_s, 0}, {u"Ext"_s, false}}}};
    }
    if (page == u"CharDel") {
        return {P{tr("Remove the first 5 characters"),
                  {{u"Nb"_s, 5}, {u"Where"_s, 0}, {u"Pos"_s, 0}, {u"Dir"_s, 0}, {u"Ext"_s, false}}}};
    }
    if (page == u"ChangeExt") {
        return {P{tr("Append .bak to the name"), {{u"NewExt"_s, u"bak"_s}, {u"NoReplace"_s, true}}}};
    }
    if (page == u"Enum") {
        const auto en = [](const QString& mask, int start, int digits, int incr, bool restart, int style) {
            return QVariantMap{{u"Mask"_s, mask}, {u"Start"_s, start}, {u"Digits"_s, digits}, {u"Incr"_s, incr},
                               {u"Restart"_s, restart}, {u"Style"_s, style}, {u"SharePairs"_s, false}};
        };
        return {P{tr("File 001, File 002..."), en(u"File %num%%ext%"_s, 1, 3, 1, false, 0)},
                P{tr("Keep the name, add _001"), en(u"%name%_%num%%ext%"_s, 1, 3, 1, false, 0)},
                P{tr("Restart at 1 in each folder"), en(u"%name%_%num%%ext%"_s, 1, 3, 1, true, 0)},
                P{tr("Count down from 100"), en(u"File %num%%ext%"_s, 100, 3, -1, false, 0)},
                P{tr("Letters: name_A, name_B..."), en(u"%name%_%num%%ext%"_s, 1, 1, 1, false, 1)}};
    }
    if (page == u"DateTime") {
        const auto dt = [](const QString& mask) { return QVariantMap{{u"Mask"_s, mask}, {u"Which"_s, 1}, {u"Offset"_s, 0}}; };
        return {P{tr("File date in front: 2026-10-15_name"), dt(u"yyyy'-'mm'-'dd'_'fe"_s)},
                P{tr("Date and time in front: 20261015_223515_name"), dt(u"yyyymmdd'_'hhnnss'_'fe"_s)},
                P{tr("Year/month folders: 2026/10/name"), dt(u"yyyy'/'mm'/'fe"_s)}};
    }
    if (page == u"Exif") {
        const auto ex = [](const QString& mask) {
            return QVariantMap{{u"Mask"_s, mask}, {u"Offset"_s, 0}, {u"NumStart"_s, 1}, {u"NumDigits"_s, 3}, {u"NumIncr"_s, 1},
                               {u"NumRestart"_s, false}, {u"NumSharePairs"_s, false}};
        };
        return {P{tr("Shooting date"), ex(u"%DateTimeOriginal%%ext%"_s)},
                P{tr("Camera and shooting date"), ex(u"%Make% %Model% - %DateTimeOriginal%%ext%"_s)},
                P{tr("Shooting date and counter"), ex(u"%DateTimeOriginal%_%num%%ext%"_s)}};
    }
    if (page == u"MP3") {
        return {P{tr("Artist - Title"), {{u"Mask"_s, u"%author% - %title%%ext%"_s}, {u"TwoDigit"_s, false}}},
                P{tr("Track - Title"), {{u"Mask"_s, u"%track% - %title%%ext%"_s}, {u"TwoDigit"_s, true}}}};
    }
    if (page == u"Random") {
        const auto rnd = [](int method, bool readable) {
            return QVariantMap{{u"Mask"_s, u"%random%%ext%"_s}, {u"Method"_s, method}, {u"Digits"_s, true}, {u"Lower"_s, readable},
                               {u"Upper"_s, readable}, {u"Custom"_s, QString()}, {u"NoLookalike"_s, readable}, {u"Length"_s, 8},
                               {u"Prefix"_s, QString()}, {u"Suffix"_s, QString()}};
        };
        return {P{tr("Anonymise with GUIDs"), rnd(2, false)}, P{tr("Anonymise with 8 readable characters"), rnd(3, true)}};
    }
    if (page == u"Case") {
        const auto cs = [](int type, bool onlyExt, bool inclExt = false) {
            return QVariantMap{{u"Type"_s, type}, {u"After"_s, u"- .+("_s}, {u"Locale"_s, true}, {u"IncludeExt"_s, inclExt},
                               {u"OnlyExt"_s, onlyExt}};
        };
        return {P{tr("Capital letter on every word"), cs(0, false)}, P{tr("All lower case, extension included"), cs(3, false, true)},
                P{tr("Lower case extension"), cs(3, true)}};
    }
    if (page == u"Regexp") {
        return {P{tr("Remove a numeric prefix (001 - )"), {{u"Expr"_s, uR"(^\d+ - )"_s}, {u"Repl"_s, QString()}}},
                P{tr("Collapse multiple spaces"), {{u"Expr"_s, u" {2,}"_s}, {u"Repl"_s, u" "_s}}},
                P{tr("Dots to spaces, except the extension's"), {{u"Expr"_s, uR"(\.(?=.*\.))"_s}, {u"Repl"_s, u" "_s}}},
                P{tr("Swap Artist - Title"), {{u"Expr"_s, uR"((.*) - (.*)(\.[^.]+))"_s}, {u"Repl"_s, u"$2 - $1$3"_s}}},
                P{tr("Year first: Film (1999)"), {{u"Expr"_s, uR"((.*) \((\d{4})\)(\.[^.]+))"_s}, {u"Repl"_s, u"$2 - $1$3"_s}}},
                P{tr("Keep only the number of IMG_0042_x"), {{u"Expr"_s, uR"(^IMG_(\d+).*(\.[^.]+)$)"_s}, {u"Repl"_s, u"$1$2"_s}}},
                P{tr("Remove text in brackets"), {{u"Expr"_s, uR"( *[\[(][^\])]*[\])])"_s}, {u"Repl"_s, QString()}}}};
    }
    return {};
}

// The mark of the presets that come with the program: a star in the highlight colour of the current theme.
static QIcon shippedIcon() {
    QPixmap pm(32, 32);
    pm.setDevicePixelRatio(2);
    pm.fill(Qt::transparent);
    QPainter g(&pm);
    g.setRenderHint(QPainter::Antialiasing);
    g.setPen(Qt::NoPen);
    g.setBrush(QApplication::palette().color(QPalette::Highlight));
    QPolygonF star;
    for (int i = 0; i < 10; ++i) {
        const double a = M_PI / 5 * i - M_PI / 2, r = i % 2 ? 3.2 : 7.5;
        star << QPointF(8 + r * std::cos(a), 8.3 + r * std::sin(a));
    }
    g.drawPolygon(star);
    g.end();
    return QIcon(pm);
}

// Presets of an action: its controls (the fields of its page) under presets/<page>/<name>/<field>; the ones shipped with
// the program come after, unless the user saved one under the same name.
void ActionPanel::presetList() {
    presetName_->clear();
    const int page = pages_->currentIndex();
    if (page < 1) {
        return;
    }
    QSettings s = appSettings();
    s.beginGroup(u"presets/"_s + pageNames_[size_t(page)]);
    presetName_->addItem(QString());  // an empty choice: to let go of the preset picked before (the settings stay as they are)
    const QStringList own = s.childGroups();
    presetName_->addItems(own);
    const QIcon star = shippedIcon();
    for (const auto& b : builtinPresets(pageNames_[size_t(page)])) {
        if (!own.contains(b.name)) {
            presetName_->addItem(star, b.name);
            presetName_->setItemData(presetName_->count() - 1, tr("Ready-made preset, supplied with the program"), Qt::ToolTipRole);
        }
    }
    presetName_->setCurrentIndex(-1);  // nothing chosen yet: no star in the empty field
    presetName_->setCurrentText(QString());
}
void ActionPanel::applyPreset(const QString& name) {
    const int page = pages_->currentIndex();
    if (page < 1 || name.trimmed().isEmpty()) {
        return;
    }
    QSettings s = appSettings();
    const QString prefix = pageNames_[size_t(page)] + u'/';
    s.beginGroup(u"presets/"_s + pageNames_[size_t(page)] + u'/' + presetId(name));
    QVariantMap builtin;
    if (s.childKeys().empty()) {  // not saved by the user: maybe one shipped with the program
        for (const auto& b : builtinPresets(pageNames_[size_t(page)])) {
            if (b.name == name.trimmed()) {
                builtin = b.values;
            }
        }
    }
    for (const Field& f : fields_) {
        const QString k = f.key.mid(prefix.size());
        if (!f.key.startsWith(prefix)) {
            continue;
        }
        if (s.contains(k)) {
            f.set(s.value(k));
        } else if (builtin.contains(k)) {
            f.set(builtin.value(k));
        }
    }
    emit changed();
}

int ActionPanel::currentIndex() const {
    return list_->currentRow();
}
void ActionPanel::selectAction(int i) {
    list_->setCurrentRow(i);
}

// --- page building helpers ---
ActionPanel::Page ActionPanel::newPage(const QString& name) {
    auto* w = new QWidget;
    auto* v = new QVBoxLayout(w);
    v->setContentsMargins(8, 8, 8, 8);
    auto* scroll = new QScrollArea;  // long pages (EXIF with its counter) stay reachable in a small window
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(w);
    pages_->addWidget(scroll);
    pageNames_.push_back(name);
    return {w, v, name};
}

HistoryCombo* ActionPanel::combo(Page& p, const QString& key, const QString& label, const QString& def, bool place) {
    auto* c = new HistoryCombo;
    c->setCurrentText(def);
    if (place) {
        p.v->addWidget(new QLabel(label));
        p.v->addWidget(c);
    }
    combos_.push_back(c);
    connect(c, &QComboBox::editTextChanged, this, &ActionPanel::changed);
    fields_.push_back(
        {p.name + u'/' + key, [c] { return c->currentText(); }, [c](const QVariant& v) { c->setCurrentText(v.toString()); }});
    return c;
}

QSpinBox* ActionPanel::spin(Page& p, const QString& key, const QString& label, int def, int min, int max, const QString& suffix) {
    auto* s = new QSpinBox;
    s->setRange(min, max);
    s->setValue(def);
    auto* row = new QHBoxLayout;
    row->addWidget(new QLabel(label));
    row->addWidget(s);
    if (!suffix.isEmpty()) {
        row->addWidget(new QLabel(suffix));
    }
    row->addStretch();
    p.v->addLayout(row);
    connect(s, &QSpinBox::valueChanged, this, &ActionPanel::changed);
    fields_.push_back({p.name + u'/' + key, [s] { return s->value(); }, [s](const QVariant& v) { s->setValue(v.toInt()); }});
    return s;
}

QCheckBox* ActionPanel::check(Page& p, const QString& key, const QString& label, bool def) {
    // A QCheckBox never wraps its text: use a bare box plus a wrapping label that toggles it when clicked.
    struct Toggle : QObject {
        QCheckBox* box;
        bool eventFilter(QObject* o, QEvent* e) override {
            if (e->type() != QEvent::MouseButtonRelease) {
                return false;
            }
            const auto* me = static_cast<QMouseEvent*>(e);  // the left button, released over the label
            if (me->button() != Qt::LeftButton || !static_cast<QWidget*>(o)->rect().contains(me->position().toPoint())) {
                return false;
            }
            box->toggle();
            return true;
        }
    };
    auto* c = new QCheckBox;
    c->setChecked(def);
    auto* text = new QLabel(label);
    text->setWordWrap(true);
    text->setMinimumWidth(1);  // a wrapping label must not force the page wider than the panel
    auto* toggle = new Toggle;
    toggle->setParent(text);
    toggle->box = c;
    text->installEventFilter(toggle);
    auto* row = new QHBoxLayout;
    row->setSpacing(2);
    row->addWidget(c, 0, Qt::AlignTop);
    row->addWidget(text, 1);
    p.v->addLayout(row);
    connect(c, &QCheckBox::toggled, this, &ActionPanel::changed);
    fields_.push_back(
        {p.name + u'/' + key, [c] { return c->isChecked(); }, [c](const QVariant& v) { c->setChecked(v.toBool()); }});
    return c;
}

std::vector<QRadioButton*> ActionPanel::radios(Page& p, const QString& key, const QStringList& labels, int def, bool vertical,
                                               QWidget* firstExtra) {
    std::vector<QRadioButton*> r;
    auto* group = new QButtonGroup(this);  // one exclusive group per call, not per page
    QBoxLayout* row = vertical ? static_cast<QBoxLayout*>(new QVBoxLayout) : static_cast<QBoxLayout*>(new QHBoxLayout);
    for (const QString& t : labels) {
        auto* b = new QRadioButton(t);
        group->addButton(b);
        r.push_back(b);
        if (r.size() == 1 && firstExtra) {
            auto* h = new QHBoxLayout;
            h->addWidget(b);
            h->addWidget(firstExtra, 1);
            row->addLayout(h);
        } else {
            row->addWidget(b);
        }
        connect(b, &QRadioButton::toggled, this, &ActionPanel::changed);
    }
    if (!vertical) {
        row->addStretch();
    }
    p.v->addLayout(row);
    r[size_t(def)]->setChecked(true);
    fields_.push_back({p.name + u'/' + key,
                       [r] {
                           for (size_t i = 0; i < r.size(); ++i) {
                               if (r[i]->isChecked()) {
                                   return QVariant(int(i));
                               }
                           }
                           return QVariant(0);
                       },
                       [r](const QVariant& v) { r[size_t(qBound(0, v.toInt(), int(r.size()) - 1))]->setChecked(true); }});
    return r;
}

void ActionPanel::notes(Page& p, const QString& control, const QString& english) {
    QString html = lngTranslator() ? lngTranslator()->control(control, english) : english;
    if (control == u"lblExifNotes") {
        QString number = u"Number"_s;
        if (lngTranslator()) {
            static const QRegularExpression re(u"%num% = ([^<]*)"_s);
            const auto m = re.match(lngTranslator()->control(u"lblEnumNotes"_s, QString()));
            if (m.hasMatch()) {
                number = m.captured(1).trimmed();
            }
        }
        html = html.trimmed();
        const QString extra = u"<BR>- %num% = "_s + number + u"<BR>- "_s +
                              tr("%IptcKeywords%, %XmpTitle%... = IPTC and XMP data (keywords, title, author, place...)");
        const qsizetype at = html.indexOf(u"<BR>- %% ="_s);  // keep the "see Help" line last
        if (at >= 0) {
            html.insert(at, extra);
        } else {
            html += extra;
        }
    }
    static const QRegularExpression link(u"<link>(.*?)</link>"_s, QRegularExpression::CaseInsensitiveOption);
    QString h = html;
    h.replace(link, u"<a href=\"\\1\">\\1</a>"_s);
    auto* l = new QLabel(h);
    l->setWordWrap(true);
    l->setMinimumWidth(1);  // a wrapping label must not force the page wider than the panel
    l->setTextFormat(Qt::RichText);
    l->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    connect(l, &QLabel::linkActivated, this, [this, control](const QString& href) {
        for (int i = 0; i < list_->count(); ++i) {
            if (list_->item(i)->text().compare(href, Qt::CaseInsensitive) == 0) {
                list_->setCurrentRow(i);
                return;
            }
        }
        emit helpRequested(control == u"lblRegexpNotes" ? u"regexp"_s
                           : control == u"lblExifNotes" ? u"metadata_tags"_s
                           : control == u"lblMP3Notes" ? u"mp3_tags"_s
                           : control == u"lblEpubNotes" ? u"epub_tags"_s
                                                        : u"format"_s);  // any other link is the \"Help\" link
    });
    p.v->addSpacing(8);
    p.v->addWidget(l);
}

// --- the 14 pages ---
void ActionPanel::buildPages() {
    newPage(QStringLiteral("empty"));
    const QString tagNotes = tr("- %name% = Original file name (without extension)<BR>"
                                "- %ext% = Original extension (including the dot)<BR>");
    const QString folderNote = tr("- %folderN% = Folder name, where N is the level (1 = current, 2 = parent, etc.)<BR>"
                                  "- %% = % character<BR>see <LINK>Help</LINK> for more information");
    const QString notesHead = tr("Notes:") + u"<BR>"_s;

    {  // 0 Change extension
        Page p = newPage(u"ChangeExt"_s);
        auto* extNew = combo(p, u"NewExt"_s, tr("Replace extension by:"), u"ext"_s);
        auto* extNoRepl = check(p, u"NoReplace"_s, tr("Do not replace extension, append it to current full name"), false);
        notes(p, u"lblChangeExtNotes"_s,
              notesHead + tr("- Do not include the dot, just enter the new extension<br>"
                             "- If you want to make an incremented extension, use the <LINK>Enumeration</LINK> action"));
        bindFn<ActionChangeExt>(
            [extNew](ActionChangeExt& a, bool history) {
                a.newExtension = extNew->currentText();
                if (!a.newExtension.isEmpty() && a.newExtension[0] != u'.') {
                    a.newExtension.prepend(u'.');
                }
                if (a.newExtension == u".") {
                    a.newExtension.clear();
                }
                if (history) {
                    extNew->remember();
                }
            },
            [extNew](const ActionChangeExt& a) {  // shown without the dot
                extNew->setCurrentText(a.newExtension.startsWith(u'.') ? a.newExtension.mid(1) : a.newExtension);
            });
        bind(extNoRepl, &ActionChangeExt::noReplace);
        p.v->addStretch();
    }
    {  // 1 String replacement
        Page p = newPage(u"StrRepl"_s);
        auto* srcSearch = combo(p, u"Search"_s, tr("Search for:"), u"old"_s);
        auto* srcRepl = combo(p, u"Repl"_s, tr("Replace by:"), u"new"_s);
        auto* srAll = check(p, u"All"_s, tr("Replace all occurences"), true);
        auto* srCase = check(p, u"Case"_s, tr("Case sensitive"), true);
        auto* srExt = check(p, u"Ext"_s, tr("Include extension in search"), false);
        auto* srOnlyExt = check(p, u"OnlyExt"_s, tr("Apply to extension instead of name"), false);
        auto* srWild = check(p, u"Wildcards"_s, tr("Use wildcards (* = any text, ? = any character)"), false);
        // shown as beginning, end, anywhere (the safest first); the action keeps 0 anywhere, 1 beginning, 2 end
        const auto srWhere = radios(p, u"WhereAt"_s, {tr("Only at the beginning"), tr("Only at the end"), tr("Anywhere in the name")}, 0);
        bind(srcSearch, &ActionStringRepl::search);
        bind(srcRepl, &ActionStringRepl::replace);
        bind(srAll, &ActionStringRepl::all);
        bind(srCase, &ActionStringRepl::caseSens);
        bind(srExt, &ActionStringRepl::inclExt);
        bind(srOnlyExt, &ActionStringRepl::onlyExt);
        bind(srWild, &ActionStringRepl::wildcards);
        bindFn<ActionStringRepl>([srWhere](ActionStringRepl& a, bool) { a.where = (checkedIndex(srWhere) + 1) % 3; },
                                 [srWhere](const ActionStringRepl& a) { checkIndex(srWhere, (a.where + 2) % 3); });
        p.v->addStretch();
    }
    {  // 2 Multiple string replacement
        Page p = newPage(u"MultstrRepl"_s);
        buildMultstr(p);
    }
    {  // 3 String insertion
        Page p = newPage(u"StrIns"_s);
        auto* insStr = combo(p, u"Str"_s, tr("String to insert:"), u"new"_s);
        auto* insPos = spin(p, u"Pos"_s, tr("At position:"), 0, 0, 1000);
        const auto insDir = radios(p, u"Dir"_s, {tr("From begin"), tr("From end")}, 0);
        auto* insExt = check(p, u"Ext"_s, tr("Apply to extension instead of name"), false);
        bind(insStr, &ActionStringIns::newString);
        bind(insPos, &ActionStringIns::pos);
        bind(insDir, &ActionStringIns::fromBegin);
        bind(insExt, &ActionStringIns::ext);
        notes(p, u"lblStrInsNotes"_s,
              notesHead +
                  tr("- If you want to insert a string after or before another one, use the <LINK>String replacement</LINK> "
                     "action<br>") +
                  tagNotes + folderNote);
        p.v->addStretch();
    }
    {  // 4 Move string
        Page p = newPage(u"MoveStr"_s);
        auto* mvFrom = spin(p, u"FromPos"_s, tr("From position:"), 0, 0, 1000);
        const auto mvFromDir = radios(p, u"FromDir"_s, {tr("From begin"), tr("From end")}, 0);
        auto* mvCount = spin(p, u"Count"_s, tr("Number of characters to move:"), 1, 1, 1000);
        auto* mvTo = spin(p, u"ToPos"_s, tr("To position:"), 0, 0, 1000);
        const auto mvToDir = radios(p, u"ToDir"_s, {tr("From begin"), tr("From end")}, 0);
        bind(mvFrom, &ActionMoveStr::fromPos);
        bind(mvFromDir, &ActionMoveStr::fromBegin);
        bind(mvCount, &ActionMoveStr::count);
        bind(mvTo, &ActionMoveStr::toPos);
        bind(mvToDir, &ActionMoveStr::toBegin);
        notes(p, u"lblMoveStrNotes"_s,
              notesHead + tr("- If you want to move a specified string but that is not always at the same position, use the "
                             "<link>String replacement</link> to delete it, and then the <link>String insertion</link> to insert "
                             "it at the new place<BR>"
                             "- The \"To position\" value does not include the moved characters (i.e. it is like of they have "
                             "already been deleted)"));
        p.v->addStretch();
    }
    {  // 5 Characters deletion
        Page p = newPage(u"CharDel"_s);
        auto* delNb = spin(p, u"Nb"_s, tr("Number of characters to delete:"), 1, 1, 1000);
        const auto delWhere = radios(p, u"Where"_s, {tr("From position:"), tr("After the string:"), tr("Before the string:")}, 0);
        auto* delPos = spin(p, u"Pos"_s, tr("Position:"), 0, 0, 1000);
        const auto delDir = radios(p, u"Dir"_s, {tr("From begin"), tr("From end")}, 0);
        auto* delStr = combo(p, u"Str"_s, tr("String:"), u"str"_s);
        auto* delExt = check(p, u"Ext"_s, tr("Apply to extension instead of name"), false);
        bind(delNb, &ActionCharDel::nbChar);
        bind(delWhere, &ActionCharDel::afterString);
        bind(delPos, &ActionCharDel::pos);
        bind(delDir, &ActionCharDel::fromBegin);
        bind(delStr, &ActionCharDel::str);
        bind(delExt, &ActionCharDel::ext);
        notes(p, u"lblCharDelNotes"_s,
              notesHead + tr("- To delete a specified string, use the <LINK>String replacement</LINK> action and replace the "
                             "string by an empty one"));
        p.v->addStretch();
    }
    {  // 6 Enumeration
        Page p = newPage(u"Enum"_s);
        auto* enumMask = combo(p, u"Mask"_s, tr("Mask:"), u"File %num%%ext%"_s);
        auto* enumStart = spin(p, u"Start"_s, tr("Start at:"), 1, -999999999, 999999999);
        auto* enumDigits = spin(p, u"Digits"_s, tr("Number of digits:"), 3, 1, 20);
        auto* enumIncr = spin(p, u"Incr"_s, tr("Increment by:"), 1, -999999, 999999);
        auto* enumRestart = check(p, u"Restart"_s, tr("Go back to start value when changing folder"), false);
        p.v->addWidget(new QLabel(tr("Number as:")));
        const auto enumStyle = radios(p, u"Style"_s, {tr("Digits"), tr("Capital letters (A, B... Z, AA, AB...)"), tr("Lower case letters (a, b... z, aa, ab...)")}, 0);
        auto* enumShare = check(p, u"SharePairs"_s,
                  tr("Same number for files with the same name and different extensions (e.g. JPG + RAW + XMP)"), false);
        bind(enumMask, &ActionEnum::mask);
        bind(enumStart, &ActionEnum::startAt);
        bind(enumDigits, &ActionEnum::digits);
        bind(enumIncr, &ActionEnum::increment);
        bind(enumRestart, &ActionEnum::restart);
        bind(enumShare, &ActionEnum::sharePairs);
        bind(enumStyle, &ActionEnum::numStyle);
        notes(p, u"lblEnumNotes"_s, notesHead + tagNotes + tr("- %num% = Number<BR>") + folderNote);
        p.v->addStretch();
    }
    {  // 7 MP3
        Page p = newPage(u"MP3"_s);
        auto* mp3Mask = combo(p, u"Mask"_s, tr("Mask:"), u"%author% - %title%%ext%"_s);
        auto* mp3Two = check(p, u"TwoDigit"_s, tr("Two-digit track number (insert a '0' in front of the number if required)"), false);
        bind(mp3Mask, &ActionMP3::mask);
        bind(mp3Two, &ActionMP3::twoDigit);
        notes(p, u"lblMP3Notes"_s,
              notesHead +
                  tr("- %author% = Author<BR>- %title% = Title<BR>- %album% = Album<BR>- %year% = Year<BR>"
                     "- %genre% = Genre<BR>- %comm% = Comment<BR>- %track% = Track number (ID3V1.1)<BR>") +
                  tr("- %name% = Original filename (without extension)<BR>- %ext% = Original extension (including dot)<BR>") +
                  tr("- %folderN% = Folder name, where N is the level (1 = current, 2 = parent, etc.)<BR>- %% = % character<BR>"
                     "- $if(condition,true-value,false-value)<BR>see <LINK>Help</LINK> for more information"));
        p.v->addStretch();
    }
    {  // 8 Date & time
        Page p = newPage(u"DateTime"_s);
        auto* dtMask = combo(p, u"Mask"_s, tr("Mask:"), u"yyyy'-'mm'-'dde"_s);
        p.v->addWidget(new QLabel(tr("Date to use:")));
        const auto dtWhich = radios(p, u"Which"_s, {tr("Creation"), tr("Last modification")}, 1);
        auto* dtOffset = spin(p, u"Offset"_s, tr("Offset:"), 0, -999999999, 999999999, tr("seconds"));
        buildKeepExtRow(p);
        buildSuffixRow(p);
        bind(dtMask, &ActionDateTime::mask);
        bind(dtWhich, &ActionDateTime::whichDate);
        bind(dtOffset, &ActionDateTime::offset);
        p.v->addWidget(new QLabel(tr("Notes:")));
        auto* memo = new QPlainTextEdit(
            tr("f\tOriginal filename (without extension)\ne\tOriginal extension (including dot)\n"
               "c\tDate and time using the standard format in Windows\nd\tDay without a leading zero (1-31)\n"
               "dd\tDay with a leading zero (01-31)\nddd\tDay, short name (Sun-Sat)\ndddd\tDay, full name (Sunday-Saturday)\n"
               "ddddd\tDate using Windows' short date format\ndddddd\tDate using Windows' long date format\n"
               "m\tMonth without a leading zero (1-12)\nmm\tMonth with a leading zero (01-12)\n"
               "mmm\tMonth, short name (Jan-Dec)\nmmmm\tMonth, full name (January-December)\n"
               "yy\tYear, 2-digit number (00-99)\nyyyy\tYear, 4-digit number (0000-9999)\n"
               "h\tHour without a leading zero (0-23)\nhh\tHour with a leading zero (00-23)\n"
               "n\tMinute without a leading zero (0-59)\nnn\tMinute with a leading zero (00-59)\n"
               "s\tSecond without a leading zero (0-59)\nss\tSecond with a leading zero (00-59)\n"
               "z\tMillisecond without a leading zero (0-999)\nzzz\tMillisecond with a leading zero (000-999)\n"
               "am/pm\tUses the 12-hour clock for the preceding h or hh\na/p\tUses the 12-hour clock for the preceding h or hh\n"
               "\"xx\"\tCharacters enclosed in quotes remain unchanged\n"
               "If m or mm immediately follows h or hh, minute rather than month is used"));
        // The tags c, ddddd and dddddd (date in the Windows format) of the original program do not exist here: their lines
        // are cut from the translated text (the English text stays as it is, it is the key of the .lng translations).
        QStringList lines = memo->toPlainText().split(u'\n');
        lines.removeIf([](const QString& l) { return l.startsWith(u"c\t") || l.startsWith(u"ddddd\t") || l.startsWith(u"dddddd\t"); });
        memo->setPlainText(lines.join(u'\n'));
        memo->setReadOnly(true);
        p.v->addWidget(memo, 1);
    }
    {  // 9 Random
        Page p = newPage(u"Random"_s);
        auto* rndMask = combo(p, u"Mask"_s, tr("Mask:"), u"%random%%ext%"_s);
        p.v->addWidget(new QLabel(tr("Method:")));
        const auto rndMethod = radios(p, u"Method"_s, {tr("Random number (8 digits)"), tr("Windows tick count"), tr("GUID"), tr("Characters drawn from a set (below)")}, 0);
        auto* rndDigits = check(p, u"Digits"_s, tr("Digits"), true);
        auto* rndLower = check(p, u"Lower"_s, tr("Lower case letters"), false);
        auto* rndUpper = check(p, u"Upper"_s, tr("Capital letters"), false);
        auto* rndCustom = combo(p, u"Custom"_s, tr("Other characters:"), QString());
        auto* rndNoLook = check(p, u"NoLookalike"_s, tr("Leave out look-alike characters (0 O o 1 l I)"), false);
        auto* rndLen = spin(p, u"Length"_s, tr("Number of characters:"), 8, 1, 64);
        auto* rndPre = combo(p, u"Prefix"_s, tr("Text before:"), QString());
        auto* rndSuf = combo(p, u"Suffix"_s, tr("Text after:"), QString());
        bind(rndMask, &ActionRandom::mask);
        bind(rndMethod, &ActionRandom::method);
        bind(rndDigits, &ActionRandom::useDigits);
        bind(rndLower, &ActionRandom::useLower);
        bind(rndUpper, &ActionRandom::useUpper);
        bind(rndCustom, &ActionRandom::custom);
        bind(rndNoLook, &ActionRandom::noLookalike);
        bind(rndLen, &ActionRandom::length);
        bind(rndPre, &ActionRandom::prefix);
        bind(rndSuf, &ActionRandom::suffix);
        notes(p, u"lblRandomNotes"_s,
              notesHead + tagNotes +
                  tr("- %random% = Random generated string (never the same twice in a run)<BR>- %% = % character<BR>see <LINK>Help</LINK> for more information"));
        p.v->addStretch();
    }
    {  // 10 Change case
        Page p = newPage(u"Case"_s);
        auto* caseAfter = combo(p, u"After"_s, QString(), u"- .+("_s, false);
        const auto caseType = radios(p, u"Type"_s,
                            {tr("Upper first letter following any of these characters:"),
                             tr("Upper the first letter of the filename"), tr("Upper"), tr("Lower")},
                            0, true, caseAfter);
        auto* caseLocale = check(p, u"Locale"_s, tr("Use Windows' locale settings to change accentuated characters"), true);
        auto* caseIncl = check(p, u"IncludeExt"_s, tr("Also apply to extension"), false);
        auto* caseOnly = check(p, u"OnlyExt"_s, tr("Apply to extension instead of name"), false);
        bind(caseType, &ActionCase::caseType);
        bind(caseAfter, &ActionCase::afterChars);
        bind(caseLocale, &ActionCase::useLocale);
        bind(caseIncl, &ActionCase::includeExt);
        bind(caseOnly, &ActionCase::onlyExt);
        p.v->addStretch();
    }
    {  // 11 From list
        Page p = newPage(u"FromList"_s);
        buildFromList(p);
    }
    {  // 12 Regexp
        Page p = newPage(u"Regexp"_s);
        auto* reExpr = combo(p, u"Expr"_s, tr("Expression:"), QString());
        auto* reRepl = combo(p, u"Repl"_s, tr("New name:"), QString());
        bind(reExpr, &ActionRegexp::expr);
        bind(reRepl, &ActionRegexp::repl);
        notes(p, u"lblRegexpNotes"_s,
              notesHead + tr("- \\ character can be used to escape special characters (like $ and others), use a \\\\ for a "
                             "simple \\ in new name "
                             "(if you want to target the new name to another folder)<BR>"
                             "- Use ^ to indicate the beginning of the name and $ for the end of name<BR>"
                             "- The new name must contain $1, $2, etc. to specify where found characters will come<BR>"
                             "see <LINK>Help</LINK> for more information on regular expressions"));
        p.v->addStretch();
    }
    {  // 13 EXIF
        Page p = newPage(u"Exif"_s);
        auto* exifMask = combo(p, u"Mask"_s, tr("Mask:"), u"%datetime%%ext%"_s);
        auto* exifOffset = spin(p, u"Offset"_s, tr("Offset:"), 0, -999999999, 999999999, tr("seconds"));
        buildKeepExtRow(p);
        buildSuffixRow(p);
        auto* exStart = spin(p, u"NumStart"_s, tr("Start at:"), 1, -999999999, 999999999);
        auto* exDigits = spin(p, u"NumDigits"_s, tr("Number of digits:"), 3, 1, 20);
        auto* exIncr = spin(p, u"NumIncr"_s, tr("Increment by:"), 1, -999999, 999999);
        auto* exRestart = check(p, u"NumRestart"_s, tr("Go back to start value when changing folder"), false);
        auto* exShare = check(p, u"NumSharePairs"_s,
                          tr("Same number for files with the same name and different extensions (e.g. JPG + RAW + XMP)"), false);
        bind(exifMask, &ActionExif::mask);
        bind(exifOffset, &ActionExif::offset);
        bind(exStart, &ActionExif::numStart);
        bind(exDigits, &ActionExif::numDigits);
        bind(exIncr, &ActionExif::numIncr);
        bind(exRestart, &ActionExif::numRestart);
        bind(exShare, &ActionExif::numSharePairs);
        notes(p, u"lblExifNotes"_s,
              notesHead + tagNotes +
                  tr("- %datetimeoriginal% or %datetime% = Original date and time of the picture<BR>"
                     "- %orientation% = Picture orientation<BR>- %flash% = Flash was on or off<BR>"
                     "- %% = % character<BR>see <LINK>Help</LINK> for more information and for the complete list of EXIF, IPTC "
                     "and XMP tags"));
        p.v->addStretch();
    }
    {  // 14 EPUB
        Page p = newPage(u"Epub"_s);
        auto* epubMask = combo(p, u"Mask"_s, tr("Mask:"), u"%author% - %title%%ext%"_s);
        auto* epubTwo = check(p, u"TwoDigit"_s, tr("Two-digit series number (insert a '0' in front of the number if required)"), false);
        bind(epubMask, &ActionEpub::mask);
        bind(epubTwo, &ActionEpub::twoDigit);
        notes(p, u"lblEpubNotes"_s,
              notesHead +
                  tr("- %author% = Author (several authors are joined with \" & \")<BR>- %title% = Title<BR>- %year% = Publication year<BR>"
                     "- %publisher% = Publisher<BR>- %lang% = Language<BR>- %isbn% = ISBN<BR>"
                     "- %series% = Series<BR>- %seriesnum% = Number in the series<BR>") +
                  tr("- %name% = Original filename (without extension)<BR>- %ext% = Original extension (including dot)<BR>") +
                  tr("- %folderN% = Folder name, where N is the level (1 = current, 2 = parent, etc.)<BR>- %% = % character<BR>"
                     "- $if(condition,true-value,false-value)<BR>Example, without a dangling hyphen when there is no series number: "
                     "%author% - %title%$if(%seriesnum%, - %seriesnum%,)%ext%<BR>see <LINK>Help</LINK> for more information"));
        p.v->addStretch();
    }
}

// --- multiple string replacement ---
void ActionPanel::buildMultstr(Page& p) {
    auto* top = new QHBoxLayout;
    top->addWidget(new QLabel(tr("Predefined sets:")));
    setName_ = new QComboBox;
    setName_->setEditable(true);
    setName_->setInsertPolicy(QComboBox::NoInsert);
    setName_->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    top->addWidget(setName_, 1);
    p.v->addLayout(top);

    table_ = new QTableWidget(1, 2);
    table_->setHorizontalHeaderLabels({tr("Search for:"), tr("Replace by:")});
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->verticalHeader()->setVisible(false);
    p.v->addWidget(table_, 1);
    connect(table_, &QTableWidget::itemChanged, this, [this](QTableWidgetItem*) {
        // always keep one empty row at the end
        const int last = table_->rowCount() - 1;
        const auto* a = table_->item(last, 0);
        const auto* b = table_->item(last, 1);
        if ((a && !a->text().isEmpty()) || (b && !b->text().isEmpty())) {
            table_->setRowCount(last + 2);
        }
        emit changed();
    });
    // Ctrl+Plus / Ctrl+Minus insert / delete a line
    table_->installEventFilter(this);

    auto* btns = new QHBoxLayout;
    auto add = [&](const QString& t, auto fn) {
        auto* b = new QPushButton(t);
        connect(b, &QPushButton::clicked, this, fn);
        btns->addWidget(b);
    };
    add(tr("Clear Table"), [this] {
        setTableText({});
        emit changed();
    });
    add(tr("Save"), [this] {
        const QString n =
            setName_->currentText().trimmed().replace(u'/', u'-').replace(u'\\', u'-');  // "/" would open a settings sub-group
        if (n.isEmpty()) {
            return;
        }
        appSettings().setValue(u"multstr/sets/"_s + n, tableText());
        multstrSets();
        setName_->setCurrentText(n);
    });
    add(tr("Delete"), [this] {
        const QString n = setName_->currentText().trimmed().replace(u'/', u'-').replace(u'\\', u'-');
        if (n.isEmpty()) {
            return;  // an empty name would remove "multstr/sets/" itself: every saved set
        }
        appSettings().remove(u"multstr/sets/"_s + n);
        multstrSets();
    });
    add(tr("Copy/Export"), [this] { QApplication::clipboard()->setText(tableText()); });
    add(tr("Paste/Import"), [this] {
        setTableText(QApplication::clipboard()->text());
        emit changed();
    });
    btns->addStretch();
    p.v->addLayout(btns);

    auto* msExt = check(p, u"IncludeExt"_s, tr("Include extension in search"), false);
    auto* msCase = check(p, u"Case"_s, tr("Case sensitive"), true);
    auto* msRepair = check(p, u"RepairEncoding"_s, tr("Repair names written in UTF-8 but read as ISO-8859-1 (CafÃ© becomes Café)"), false);
    bind(setName_, &ActionMultstrRepl::setName);
    bindFn<ActionMultstrRepl>([this](ActionMultstrRepl& a, bool) { a.setChars = tableText(); },
                              [this](const ActionMultstrRepl& a) { setTableText(a.setChars); });
    bind(msExt, &ActionMultstrRepl::includeExt);
    bind(msCase, &ActionMultstrRepl::caseSens);
    bind(msRepair, &ActionMultstrRepl::repairEncoding);
    notes(p, u"lblMultstrReplNotes"_s,
          tr("Notes:") + u"<BR>"_s + tr("- Use Ctrl+Plus (+) and Ctrl+Minus (-) to insert or delete a line at current position"));

    // first run: install the predefined set shipped with the original program
    QSettings s = appSettings();
    if (!s.value(u"multstr/initialized"_s).toBool()) {
        QFile f(u":/default.xml"_s);
        if (f.open(QIODevice::ReadOnly)) {
            QXmlStreamReader r(&f);
            QString name;
            while (!r.atEnd()) {
                r.readNext();
                if (r.isStartElement() && r.name() == u"Set") {
                    name = r.attributes().value(u"Name"_s).toString();
                } else if (r.isCDATA() && !name.isEmpty()) {
                    s.setValue(u"multstr/sets/"_s + name, r.text().toString().trimmed());
                }
            }
        }
        s.setValue(u"multstr/initialized"_s, true);
    }
    multstrSets();
    connect(setName_, &QComboBox::activated, this, [this](int) {
        const QString t = appSettings().value(u"multstr/sets/"_s + setName_->currentText()).toString();
        setTableText(t);
        emit changed();
    });
    fields_.push_back(
        {p.name + u"/Table"_s, [this] { return tableText(); }, [this](const QVariant& v) { setTableText(v.toString()); }});
    fields_.push_back({p.name + u"/SetName"_s, [this] { return setName_->currentText(); },
                       [this](const QVariant& v) { setName_->setCurrentText(v.toString()); }});
}

void ActionPanel::multstrSets() {
    QSettings s = appSettings();
    s.beginGroup(u"multstr/sets"_s);
    const QString cur = setName_->currentText();
    setName_->clear();
    setName_->addItems(s.childKeys());
    setName_->setCurrentText(cur);
    s.endGroup();
}

QString ActionPanel::tableText() const {
    QString t;
    for (int r = 0; r < table_->rowCount(); ++r) {
        const QString a = table_->item(r, 0) ? table_->item(r, 0)->text() : QString();
        const QString b = table_->item(r, 1) ? table_->item(r, 1)->text() : QString();
        if (!a.isEmpty()) {
            t += a + u'\t' + b + u'\n';
        }
    }
    return t;
}

void ActionPanel::setTableText(const QString& text) {
    QSignalBlocker block(table_);
    table_->clearContents();
    const QStringList lines = text.split(QRegularExpression(u"\r\n|\n|\r"_s), Qt::SkipEmptyParts);
    table_->setRowCount(int(lines.size()) + 1);
    for (int i = 0; i < lines.size(); ++i) {
        const int tab = int(lines[i].indexOf(u'\t'));
        table_->setItem(i, 0, new QTableWidgetItem(tab < 0 ? lines[i] : lines[i].left(tab)));
        table_->setItem(i, 1, new QTableWidgetItem(tab < 0 ? QString() : lines[i].mid(tab + 1)));
    }
}

// --- take names from list ---
void ActionPanel::buildFromList(Page& p) {
    listEdit_ = new QPlainTextEdit;
    p.v->addWidget(listEdit_, 1);
    connect(listEdit_, &QPlainTextEdit::textChanged, this, &ActionPanel::changed);
    auto* btns = new QHBoxLayout;
    auto add = [&](const QString& t, auto fn) {
        auto* b = new QPushButton(t);
        connect(b, &QPushButton::clicked, this, fn);
        btns->addWidget(b);
    };
    add(tr("Clear"), [this] { listEdit_->clear(); });
    add(tr("Open..."), [this] {
        const QString f = QFileDialog::getOpenFileName(this, tr("Open"), {}, tr("Text files (*.txt);;All files (*.*)"));
        QFile file(f);
        if (!f.isEmpty() && file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            listEdit_->setPlainText(QString::fromUtf8(file.readAll()));
        }
    });
    add(tr("Save..."), [this] {
        const QString f = QFileDialog::getSaveFileName(this, tr("Save"), {}, tr("Text files (*.txt);;All files (*.*)"));
        QFile file(f);
        if (!f.isEmpty() && file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            file.write(listEdit_->toPlainText().toUtf8());
        }
    });
    btns->addStretch();
    p.v->addLayout(btns);
    auto* flAppend = check(p, u"AppendExt"_s, tr("Append original extension of the file"), false);
    auto* flOnlyExt = check(p, u"OnlyExt"_s, tr("Use items as extensions instead of names"), false);
    bind(listEdit_, &ActionFromList::listContents);
    bind(flAppend, &ActionFromList::appendExt);
    bind(flOnlyExt, &ActionFromList::onlyExt);
    notes(p, u"lblFromListNotes"_s,
          tr("Notes:") + u"<BR>"_s +
              tr("- Each line from this list will be used as a name for a file. Items are used sequentially<BR>"
                 "- If lines are empty or if there are not enough lines, the corresponding files will not be renamed"));
    fields_.push_back({p.name + u"/List"_s, [this] { return listEdit_->toPlainText(); },
                       [this](const QVariant& v) { listEdit_->setPlainText(v.toString()); }});
}

// --- building the action ---
std::unique_ptr<Action> ActionPanel::makeAction(bool updateHistory) {
    const int idx = currentIndex();
    if (idx < 0) {
        return nullptr;
    }
    auto act = ActionList::create(ActionType(idx));
    for (const Binding& b : binds_[size_t(idx)]) {
        b.toAction(*act, updateHistory);
    }
    return act;
}

// Reverse of makeAction(): puts the settings of `act` back into the controls (to edit an action of the batch).
void ActionPanel::setFromAction(const Action& act) {
    selectAction(int(act.type()));
    for (const Binding& b : binds_[size_t(act.type())]) {
        b.fromAction(act);
    }
    emit changed();
}

// --- persistence ---
void ActionPanel::loadState() {
    QSettings s = appSettings();
    for (const Field& f : fields_) {
        const QString k = u"last/"_s + f.key;
        if (s.contains(k)) {
            f.set(s.value(k));
        }
    }
    for (size_t i = 0; i < combos_.size(); ++i) {
        const QStringList h = s.value(u"history/%1"_s.arg(i)).toStringList();
        const QString cur = combos_[i]->currentText();
        combos_[i]->clear();
        combos_[i]->addItems(h);
        combos_[i]->setCurrentText(cur);
    }
    list_->setCurrentRow(s.value(u"last/action"_s, 0).toInt());
}

void ActionPanel::saveState() const {
    QSettings s = appSettings();
    for (const Field& f : fields_) {
        s.setValue(u"last/"_s + f.key, f.get());
    }
    for (size_t i = 0; i < combos_.size(); ++i) {
        QStringList h;
        for (int k = 0; k < combos_[i]->count(); ++k) {
            h << combos_[i]->itemText(k);
        }
        s.setValue(u"history/%1"_s.arg(i), h);
    }
    s.setValue(u"last/action"_s, list_->currentRow());
}

void ActionPanel::buildSuffixRow(Page& p) {
    auto* row = new QHBoxLayout;
    row->setContentsMargins(0, 2, 0, 2);
    auto* en = new QCheckBox(tr("Sequence suffix:"));
    auto* always = new QCheckBox(tr("Always"));
    auto* sepLbl = new QLabel(tr("Separator:"));
    auto* sep = new QLineEdit;
    sep->setMaxLength(10);
    sep->setMaximumWidth(48);
    auto* startLbl = new QLabel(tr("Start at:"));
    auto* start = new QSpinBox;
    start->setRange(0, 999999);
    auto* digLbl = new QLabel(tr("Number of digits:"));
    auto* dig = new QSpinBox;
    dig->setRange(1, 10);
    row->addWidget(en);
    row->addWidget(always);
    row->addSpacing(6);
    row->addWidget(sepLbl);
    row->addWidget(sep);
    row->addSpacing(6);
    row->addWidget(startLbl);
    row->addWidget(start);
    row->addSpacing(6);
    row->addWidget(digLbl);
    row->addWidget(dig);
    row->addStretch();
    p.v->addLayout(row);

    auto sync = [en, always, sepLbl, sep, startLbl, start, digLbl, dig] {
        const AppOptions& o = appOptions();
        const QSignalBlocker b1(en), b2(always), b3(sep), b4(start), b5(dig);
        en->setChecked(o.numberDuplicates);
        always->setChecked(o.dupAlways);
        if (sep->text() != o.dupSeparator) {
            sep->setText(o.dupSeparator);
        }
        start->setValue(o.dupStart);
        dig->setValue(o.dupDigits);
        for (QWidget* w : std::initializer_list<QWidget*>{always, sepLbl, sep, startLbl, start, digLbl, dig}) {
            w->setEnabled(o.numberDuplicates);
        }
    };
    syncSuffix_.push_back(sync);
    sync();

    auto update = [this, en, always, sep, start, dig] {
        AppOptions& o = appOptions();
        o.numberDuplicates = en->isChecked();
        o.dupAlways = always->isChecked();
        o.dupSeparator = sep->text();
        o.dupStart = start->value();
        o.dupDigits = dig->value();
        o.applyToCore();
        o.save();
        for (const auto& fn : syncSuffix_) {
            fn();
        }
        emit changed();
    };
    connect(en, &QCheckBox::toggled, this, update);
    connect(always, &QCheckBox::toggled, this, update);
    connect(sep, &QLineEdit::textEdited, this, update);
    connect(start, qOverload<int>(&QSpinBox::valueChanged), this, update);
    connect(dig, qOverload<int>(&QSpinBox::valueChanged), this, update);
}

void ActionPanel::buildKeepExtRow(Page& p) {
    auto* keep = new QCheckBox(tr("Keep original extension if omitted"));
    p.v->addWidget(keep);
    auto sync = [keep] {
        const QSignalBlocker b(keep);
        keep->setChecked(appOptions().keepExtIfOmitted);
    };
    syncSuffix_.push_back(sync);
    sync();
    connect(keep, &QCheckBox::toggled, this, [this](bool on) {
        AppOptions& o = appOptions();
        o.keepExtIfOmitted = on;
        o.applyToCore();
        o.save();
        for (const auto& fn : syncSuffix_) {
            fn();
        }
        emit changed();
    });
}

void ActionPanel::applyOptions() {
    for (HistoryCombo* c : combos_) {
        if (appOptions().autoComplete) {
            if (!c->completer()) {
                auto* comp = new QCompleter(c->model(), c);
                comp->setCaseSensitivity(Qt::CaseInsensitive);
                c->setCompleter(comp);
            }
        } else {
            c->setCompleter(nullptr);
        }
        while (c->count() > qMax(1, appOptions().historyMax)) {
            c->removeItem(c->count() - 1);
        }
    }
    for (const auto& fn : syncSuffix_) {
        fn();
    }
}

bool ActionPanel::eventFilter(QObject* o, QEvent* e) {
    if (o == table_ && e->type() == QEvent::KeyPress) {
        auto* k = static_cast<QKeyEvent*>(e);
        if (k->modifiers() & Qt::ControlModifier) {
            const int row = qMax(0, table_->currentRow());
            if (k->key() == Qt::Key_Plus || k->key() == Qt::Key_Equal) {
                table_->insertRow(row);
                emit changed();
                return true;
            }
            if ((k->key() == Qt::Key_Minus) && table_->rowCount() > 1) {
                table_->removeRow(row);
                emit changed();
                return true;
            }
        }
    }
    return QWidget::eventFilter(o, e);
}
