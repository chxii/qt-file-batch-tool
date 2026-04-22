#include "PreviewPanel.h"
#include "AppStyle.h"

#include <QVBoxLayout>
#include <QHeaderView>
#include <QFileInfo>
#include <QDir>
#include <QRegularExpression>
#include <QTableWidgetItem>
#include <QMap>

PreviewPanel::PreviewPanel(QWidget *parent)
    : QWidget(parent)
{
    // Card styling
    setStyleSheet(QString("PreviewPanel { background:%1; border-radius:8px; }").arg(Color::BgPanel));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(8);

    // Section label
    auto *sectionLabel = new QLabel("PREVIEW", this);
    QFont labelFont = sectionLabel->font();
    labelFont.setPointSize(8);
    sectionLabel->setFont(labelFont);
    sectionLabel->setStyleSheet(QString("color:%1;").arg(Color::TextSecondary));
    layout->addWidget(sectionLabel);

    // Table
    m_table = new QTableWidget(0, 2, this);
    m_table->setHorizontalHeaderLabels({"Original", "New Name"});
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(false);
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setShowGrid(false);
    m_table->setStyleSheet(QString(
        "QTableWidget { border:1px solid %1; border-radius:4px; }"
        "QHeaderView::section { background:%2; color:%3; font-size:8pt; padding:4px; border:none; border-bottom:1px solid %1; }"
    ).arg(Color::Border).arg(Color::BgTableHeader).arg(Color::TextSecondary));
    layout->addWidget(m_table);

    // Status label
    m_statusLabel = new QLabel("0 files affected", this);
    m_statusLabel->setStyleSheet(QString("color:%1; font-size:8pt;").arg(Color::TextSecondary));
    layout->addWidget(m_statusLabel);
}

QString PreviewPanel::computeNewName(const QString &filePath, const RenameRule &rule,
                                     OperationType opType, const QString &destPath,
                                     int numberingIndex)
{
    QFileInfo fi(filePath);
    QString fileName = fi.fileName();

    if (opType == OperationType::Move || opType == OperationType::Copy) {
        QString dest = destPath.isEmpty() ? fi.absolutePath() : destPath;
        return QDir::toNativeSeparators(dest + "/" + fileName);
    }

    // Rename mode
    QString baseName  = fi.completeBaseName();
    QString extension = fi.suffix();

    // Apply regex find/replace on baseName
    if (!rule.regexFind.isEmpty()) {
        QRegularExpression re(rule.regexFind);
        if (re.isValid()) {
            baseName = baseName.replace(re, rule.regexReplace);
        }
    }

    // Apply numbering to baseName
    if (rule.numberingStart != -1) {
        int num = rule.numberingStart + numberingIndex;
        baseName = baseName + QString("%1").arg(num, rule.numberingPadding, 10, QChar('0'));
    }

    // Build new base: prefix + baseName + suffix
    QString newBase = rule.prefix + baseName + rule.suffix;

    // Reassemble with extension
    QString newName = extension.isEmpty() ? newBase : newBase + "." + extension;
    return newName;
}

void PreviewPanel::refresh(QStringList files, RenameRule rule,
                           OperationType opType, QString destPath)
{
    m_table->setRowCount(0);

    // Build filter parts from semicolon-separated glob patterns
    QStringList filterParts;
    if (!rule.filter.isEmpty()) {
        filterParts = rule.filter.split(';', Qt::SkipEmptyParts);
    }

    // First pass: collect rows that pass the filter
    struct Row {
        QString original;   // display name (fileName for rename, path for move/copy)
        QString newName;
        QString filePath;
    };
    QList<Row> rows;
    int numberingIndex = 0;

    for (const QString &path : files) {
        QFileInfo fi(path);
        QString fileName = fi.fileName();

        // Apply filter
        if (!filterParts.isEmpty()) {
            bool matched = false;
            for (const QString &pattern : filterParts) {
                if (QDir::match(pattern.trimmed(), fileName)) {
                    matched = true;
                    break;
                }
            }
            if (!matched)
                continue;
        }

        QString original = (opType == OperationType::Rename) ? fileName : path;
        QString newName  = computeNewName(path, rule, opType, destPath, numberingIndex);
        rows.append({original, newName, path});
        ++numberingIndex;
    }

    // Detect conflicts: map newName -> list of row indices
    QMap<QString, QList<int>> nameToRows;
    for (int i = 0; i < rows.size(); ++i) {
        nameToRows[rows[i].newName].append(i);
    }

    // Populate table
    m_table->setRowCount(rows.size());
    int affectedCount = 0;

    for (int i = 0; i < rows.size(); ++i) {
        const Row &row = rows[i];
        bool changed   = (opType == OperationType::Rename)
                         ? (row.newName != row.original)
                         : !destPath.isEmpty();
        bool conflict  = (nameToRows.value(row.newName).size() > 1);

        if (changed) ++affectedCount;

        auto *itemOrig = new QTableWidgetItem(row.original);
        auto *itemNew  = new QTableWidgetItem(row.newName);

        if (conflict) {
            QColor bg(Color::BgRowAmber);
            QColor fg(Color::TextAmber);
            itemOrig->setBackground(bg);
            itemOrig->setForeground(fg);
            itemNew->setBackground(bg);
            itemNew->setForeground(fg);
        } else if (!changed) {
            QColor fg(Color::TextSecondary);
            itemOrig->setForeground(fg);
            itemNew->setForeground(fg);
        } else {
            QColor fg(Color::TextPrimary);
            itemOrig->setForeground(fg);
            itemNew->setForeground(fg);
        }

        m_table->setItem(i, 0, itemOrig);
        m_table->setItem(i, 1, itemNew);
    }

    m_statusLabel->setText(QString("%1 files affected").arg(affectedCount));
}
