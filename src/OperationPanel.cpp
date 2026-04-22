#include "OperationPanel.h"
#include "AppStyle.h"

#include <QTabWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFileDialog>
#include <QRegularExpression>

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------
static QLabel *makeFormLabel(const QString &text)
{
    auto *lbl = new QLabel(text);
    lbl->setStyleSheet(QString("color:%1; font-size:8pt; font-weight:600;").arg(Color::TextSecondary));
    return lbl;
}

static QString cardStyle()
{
    return QString("background:%1; border-radius:8px; padding:12px;").arg(Color::BgPanel);
}

static QString tabStyle()
{
    return QString(R"(
QTabWidget::pane { border: none; background: transparent; }
QTabBar::tab {
    background: %1; color: %2;
    padding: 6px 18px; border: none;
    border-radius: 4px; margin-right: 4px;
    font-size: 9pt; font-weight: 600;
}
QTabBar::tab:selected { background: %3; color: #FFFFFF; }
QTabBar::tab:hover:!selected { background: %4; }
)").arg(Color::BgTabInactive).arg(Color::TextSecondary)
   .arg(Color::Primary).arg(Color::BgTabHover);
}

static QString purpleButtonStyle()
{
    return QString(R"(
QPushButton {
    background: %1; color: #FFFFFF;
    border: none; border-radius: 4px;
    padding: 4px 12px; font-size: 9pt;
}
QPushButton:hover { background: %2; }
QPushButton:pressed { background: %3; }
)").arg(Color::Primary).arg(Color::PrimaryHover).arg(Color::PrimaryPress);
}

// ---------------------------------------------------------------------------
// OperationPanel
// ---------------------------------------------------------------------------
OperationPanel::OperationPanel(QWidget *parent)
    : QWidget(parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);

    m_tabs = new QTabWidget(this);
    m_tabs->setStyleSheet(tabStyle());

    m_tabs->addTab(buildRenameTab(), "Rename");
    m_tabs->addTab(buildMoveTab(),   "Move");
    m_tabs->addTab(buildCopyTab(),   "Copy");

    root->addWidget(m_tabs);

    connect(m_tabs, &QTabWidget::currentChanged, this, &OperationPanel::ruleChanged);
}

// ---------------------------------------------------------------------------
// Rename tab
// ---------------------------------------------------------------------------
QWidget *OperationPanel::buildRenameTab()
{
    auto *card = new QWidget;
    card->setStyleSheet(cardStyle());

    auto *form = new QFormLayout(card);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setSpacing(10);
    form->setContentsMargins(8, 8, 8, 8);

    // PREFIX
    m_prefix = new QLineEdit;
    form->addRow(makeFormLabel("PREFIX"), m_prefix);

    // SUFFIX
    m_suffix = new QLineEdit;
    form->addRow(makeFormLabel("SUFFIX"), m_suffix);

    // NUMBERING
    m_numbering = new QComboBox;
    m_numbering->addItem("Disabled",      -1);
    m_numbering->addItem("001, 002, ...",  1);
    m_numbering->addItem("01, 02, ...",    2);
    m_numbering->addItem("1, 2, ...",      3);
    form->addRow(makeFormLabel("NUMBERING"), m_numbering);

    // REGEX FIND + live validation label
    m_regexFind = new QLineEdit;
    m_regexFind->setPlaceholderText("e.g.  (\\d+)  or  IMG_");
    m_regexStatus = new QLabel("Matches text to find; use capture groups like (\\1) in Replace");
    m_regexStatus->setStyleSheet("font-size:8pt;");

    auto *regexFindContainer = new QWidget;
    auto *rfv = new QVBoxLayout(regexFindContainer);
    rfv->setContentsMargins(0, 0, 0, 0);
    rfv->setSpacing(2);
    rfv->addWidget(m_regexFind);
    rfv->addWidget(m_regexStatus);

    form->addRow(makeFormLabel("REGEX FIND"), regexFindContainer);

    // REGEX REPLACE
    m_regexReplace = new QLineEdit;
    m_regexReplace->setPlaceholderText("e.g.  photo_\\1  (\\1 = first capture group)");
    form->addRow(makeFormLabel("REGEX REPLACE"), m_regexReplace);

    // FILTER
    m_filter = new QLineEdit;
    m_filter->setPlaceholderText("*.jpg;*.png  (empty = all)");
    form->addRow(makeFormLabel("FILTER"), m_filter);

    // --- connections ---
    connect(m_prefix,       &QLineEdit::textChanged, this, &OperationPanel::ruleChanged);
    connect(m_suffix,       &QLineEdit::textChanged, this, &OperationPanel::ruleChanged);
    connect(m_numbering,    QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &OperationPanel::ruleChanged);
    connect(m_regexFind,    &QLineEdit::textChanged, this, &OperationPanel::onRegexFindChanged);
    connect(m_regexReplace, &QLineEdit::textChanged, this, &OperationPanel::ruleChanged);
    connect(m_filter,       &QLineEdit::textChanged, this, &OperationPanel::ruleChanged);

    // wrap in a scroll-friendly outer widget
    auto *outer = new QWidget;
    auto *ov = new QVBoxLayout(outer);
    ov->setContentsMargins(8, 8, 8, 8);
    ov->addWidget(card);
    ov->addStretch();
    return outer;
}

// ---------------------------------------------------------------------------
// Move / Copy tabs (shared layout builder)
// ---------------------------------------------------------------------------
QWidget *OperationPanel::buildDestTab(QLineEdit *&pathEdit, std::function<void()> browseCallback)
{
    auto *card = new QWidget;
    card->setStyleSheet(cardStyle());

    auto *vl = new QVBoxLayout(card);
    vl->setContentsMargins(8, 8, 8, 8);
    vl->setSpacing(6);

    vl->addWidget(makeFormLabel("DESTINATION"));

    auto *row = new QHBoxLayout;
    pathEdit = new QLineEdit;
    auto *browseBtn = new QPushButton("Browse...");
    browseBtn->setStyleSheet(purpleButtonStyle());
    browseBtn->setFixedHeight(28);
    row->addWidget(pathEdit);
    row->addWidget(browseBtn);
    vl->addLayout(row);
    vl->addStretch();

    connect(browseBtn, &QPushButton::clicked, this, [browseCallback](){ browseCallback(); });
    connect(pathEdit, &QLineEdit::textChanged, this, &OperationPanel::ruleChanged);

    auto *outer = new QWidget;
    auto *ov = new QVBoxLayout(outer);
    ov->setContentsMargins(8, 8, 8, 8);
    ov->addWidget(card);
    ov->addStretch();
    return outer;
}

QWidget *OperationPanel::buildMoveTab()
{
    return buildDestTab(m_moveDest, [this](){ onBrowseMove(); });
}

QWidget *OperationPanel::buildCopyTab()
{
    return buildDestTab(m_copyDest, [this](){ onBrowseCopy(); });
}

// ---------------------------------------------------------------------------
// Slots
// ---------------------------------------------------------------------------
void OperationPanel::onRegexFindChanged(const QString &text)
{
    if (text.isEmpty()) {
        m_regexStatus->clear();
        m_regexFind->setStyleSheet("");
    } else {
        QRegularExpression re(text);
        if (re.isValid()) {
            m_regexStatus->setStyleSheet(QString("color:%1; font-size:8pt;").arg(Color::TextSuccess));
            m_regexStatus->setText("\u2713 valid");
            m_regexFind->setStyleSheet("");
        } else {
            m_regexStatus->setStyleSheet(QString("color:%1; font-size:8pt;").arg(Color::TextError));
            m_regexStatus->setText("\u2717 " + re.errorString());
            m_regexFind->setStyleSheet(QString("border:1px solid %1;").arg(Color::BorderError));
        }
    }
    emit ruleChanged();
}

void OperationPanel::onBrowseMove()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Select Destination");
    if (!dir.isEmpty())
        m_moveDest->setText(dir);
}

void OperationPanel::onBrowseCopy()
{
    QString dir = QFileDialog::getExistingDirectory(this, "Select Destination");
    if (!dir.isEmpty())
        m_copyDest->setText(dir);
}

// ---------------------------------------------------------------------------
// Public accessors
// ---------------------------------------------------------------------------
RenameRule OperationPanel::currentRule() const
{
    RenameRule rule;
    rule.prefix       = m_prefix->text();
    rule.suffix       = m_suffix->text();
    rule.regexFind    = m_regexFind->text();
    rule.regexReplace = m_regexReplace->text();
    rule.filter       = m_filter->text();

    int numData = m_numbering->currentData().toInt();
    if (numData <= 0) {
        rule.numberingStart   = -1;
        rule.numberingPadding = 3;
    } else {
        rule.numberingStart = 1;
        // data value encodes padding: 1→3 digits, 2→2 digits, 3→1 digit
        switch (numData) {
        case 1: rule.numberingPadding = 3; break;
        case 2: rule.numberingPadding = 2; break;
        case 3: rule.numberingPadding = 1; break;
        default: rule.numberingPadding = 3; break;
        }
    }
    return rule;
}

OperationType OperationPanel::currentOperation() const
{
    switch (m_tabs->currentIndex()) {
    case 1:  return OperationType::Move;
    case 2:  return OperationType::Copy;
    default: return OperationType::Rename;
    }
}

QString OperationPanel::destPath() const
{
    switch (m_tabs->currentIndex()) {
    case 1:  return m_moveDest->text();
    case 2:  return m_copyDest->text();
    default: return {};
    }
}
