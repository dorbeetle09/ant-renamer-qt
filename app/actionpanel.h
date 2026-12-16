#pragma once
// The "Actions" page: action types on the left, settings of the selected type on the right. It holds one action being
// configured; "Add to batch" snapshots it.
#include "ren_actions.h"

#include <QComboBox>
#include <QWidget>

#include <functional>
#include <memory>
#include <vector>

class QListWidget;
class QStackedWidget;
class QTableWidget;
class QVBoxLayout;
class QSpinBox;
class QCheckBox;
class QRadioButton;
class QPlainTextEdit;
class QLabel;

// Editable combo that remembers the values that were used.
class HistoryCombo : public QComboBox {
public:
    HistoryCombo();
    void remember();

protected:
    bool eventFilter(QObject* o, QEvent* e) override;
    void focusInEvent(QFocusEvent* e) override;

private:
    bool selectOnRelease_ = false;
};

class ActionPanel : public QWidget {
    Q_OBJECT
public:
    explicit ActionPanel(QWidget* parent = nullptr);
    ~ActionPanel() override;

    int currentIndex() const;
    void selectAction(int index);
    // A new action configured from the current controls; null if no type is selected.
    std::unique_ptr<ren::Action> makeAction(bool updateHistory);
    void setFromAction(const ren::Action& a);  // reverse of makeAction(): edit an action of the batch
    void loadState();
    void saveState() const;
    void applyOptions();  // history size / autocomplete

protected:
    bool eventFilter(QObject* o, QEvent* e) override;

signals:
    void changed();                            // any control changed: the sample preview must be refreshed
    void helpRequested(const QString& topic);  // help page to open ("format", "regexp")

private:
    struct Field {
        QString key;
        std::function<QVariant()> get;
        std::function<void(const QVariant&)> set;
    };
    struct Page {
        QWidget* w;
        QVBoxLayout* v;
        QString name;
    };

    Page newPage(const QString& name);
    HistoryCombo* combo(Page& p, const QString& key, const QString& label, const QString& def, bool place = true);
    QSpinBox* spin(Page& p, const QString& key, const QString& label, int def, int min, int max, const QString& suffix = {});
    QCheckBox* check(Page& p, const QString& key, const QString& label, bool def);
    void notes(Page& p, const QString& control, const QString& english);
    // Radio group; the result is the index of the checked one.
    std::vector<QRadioButton*> radios(Page& p, const QString& key, const QStringList& labels, int def, bool vertical = false,
                                      QWidget* firstExtra = nullptr);

    void buildPages();
    void buildSuffixRow(Page& p);
    void buildKeepExtRow(Page& p);
    void buildMultstr(Page& p);
    void buildFromList(Page& p);
    void multstrSets();
    void presetList();                       // fills the presets combo with those of the selected action
    void applyPreset(const QString& name);   // the saved settings of the selected action go back into its controls
    QString tableText() const;
    void setTableText(const QString& t);

    QListWidget* list_;
    QStackedWidget* pages_;
    std::vector<Field> fields_;
    std::vector<HistoryCombo*> combos_;
    std::vector<std::function<void()>> syncSuffix_;
    QTableWidget* table_ = nullptr;
    QComboBox* setName_ = nullptr;
    QWidget* presetBar_ = nullptr;
    QComboBox* presetName_ = nullptr;
    std::vector<QString> pageNames_;  // by page of pages_ (0 is the empty one)
    QPlainTextEdit* listEdit_ = nullptr;
    // Each control is tied once to a member of its action (bind / bindFn, called where the control is built):
    // makeAction() and setFromAction() just run the list of the selected type.
    struct Binding {
        std::function<void(ren::Action&, bool)> toAction;  // bool: remember the values in the history combos
        std::function<void(const ren::Action&)> fromAction;
    };
    template <class A, class Wd, class T>
    void bind(const Wd& control, T A::*member);
    template <class A, class To, class From>
    void bindFn(const To& to, const From& from);  // when the control does not map straight onto the member
    std::vector<std::vector<Binding>> binds_;  // by ren::ActionType
};
