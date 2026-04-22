#include "MainWindow.h"
#include "AppStyle.h"

#include "FileTreePanel.h"
#include "OperationPanel.h"
#include "PreviewPanel.h"
#include "BatchWorker.h"
#include "RenameRule.h"

#include <QSplitter>
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QProgressBar>
#include <QLabel>
#include <QFileInfo>
#include <QDir>
#include <QFile>
#include <QRegularExpression>

// ---------------------------------------------------------------------------
// helpers
// ---------------------------------------------------------------------------

static QString applyRenameRule(const QString &filePath, const RenameRule &rule, int numberingIndex)
{
    QFileInfo fi(filePath);
    QString baseName  = fi.completeBaseName();
    QString extension = fi.suffix();

    if (!rule.regexFind.isEmpty()) {
        QRegularExpression re(rule.regexFind);
        if (re.isValid())
            baseName = baseName.replace(re, rule.regexReplace);
    }

    if (rule.numberingStart != -1) {
        int num = rule.numberingStart + numberingIndex;
        baseName = baseName + QString("%1").arg(num, rule.numberingPadding, 10, QChar('0'));
    }

    QString newBase = rule.prefix + baseName + rule.suffix;
    return extension.isEmpty() ? newBase : newBase + "." + extension;
}

// ---------------------------------------------------------------------------
// MainWindow
// ---------------------------------------------------------------------------

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt File Batch Tool");
    resize(1100, 680);

    // --- central splitter ---------------------------------------------------
    m_filePanel    = new FileTreePanel(this);
    m_opPanel      = new OperationPanel(this);
    m_previewPanel = new PreviewPanel(this);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    splitter->addWidget(m_filePanel);
    splitter->addWidget(m_opPanel);
    splitter->addWidget(m_previewPanel);
    splitter->setStretchFactor(0, 22);
    splitter->setStretchFactor(1, 35);
    splitter->setStretchFactor(2, 43);
    splitter->setHandleWidth(1);
    splitter->setStyleSheet(QString("QSplitter::handle { background:%1; }").arg(Color::Border));

    // --- bottom bar ---------------------------------------------------------
    m_applyBtn = new QPushButton("▶ Apply", this);
    m_applyBtn->setFixedHeight(32);
    m_applyBtn->setCursor(Qt::PointingHandCursor);
    m_applyBtn->setStyleSheet(QString(
        "QPushButton { background:%1; color:white; border:none; border-radius:4px; padding:0 16px; font-weight:600; }"
        "QPushButton:hover { background:%2; }"
        "QPushButton:disabled { background:%3; }"
    ).arg(Color::Primary).arg(Color::PrimaryHover).arg(Color::PrimaryLight));

    m_undoBtn = new QPushButton("↩ Undo", this);
    m_undoBtn->setFixedHeight(32);
    m_undoBtn->setEnabled(false);
    m_undoBtn->setCursor(Qt::PointingHandCursor);
    m_undoBtn->setStyleSheet(QString(
        "QPushButton { background:%1; color:%2; border:1px solid %3; border-radius:4px; padding:0 16px; }"
        "QPushButton:hover { background:%4; }"
        "QPushButton:disabled { color:%5; }"
    ).arg(Color::BgPanel).arg(Color::TextPrimary).arg(Color::Border)
     .arg(Color::BgTabInactive).arg(Color::TextSecondary));

    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setTextVisible(false);
    m_progressBar->setFixedHeight(8);
    m_progressBar->setMinimumWidth(120);
    m_progressBar->hide();
    m_progressBar->setStyleSheet(QString(
        "QProgressBar { border:none; border-radius:4px; background:%1; }"
        "QProgressBar::chunk { background:%2; border-radius:4px; }"
    ).arg(Color::Border).arg(Color::Primary));

    m_statusLabel = new QLabel("Ready", this);
    m_statusLabel->setStyleSheet(QString("color:%1; font-size:8pt;").arg(Color::TextSecondary));
    m_statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    auto *bottomBar    = new QWidget(this);
    auto *bottomLayout = new QHBoxLayout(bottomBar);
    bottomLayout->setContentsMargins(12, 0, 12, 0);
    bottomLayout->setSpacing(8);
    bottomLayout->addWidget(m_applyBtn);
    bottomLayout->addWidget(m_undoBtn);
    bottomLayout->addWidget(m_progressBar);
    bottomLayout->addStretch();
    bottomLayout->addWidget(m_statusLabel);

    bottomBar->setFixedHeight(48);
    bottomBar->setStyleSheet(QString(
        "QWidget { background:%1; border-top:1px solid %2; }"
    ).arg(Color::BgPanel).arg(Color::Border));

    // --- root layout --------------------------------------------------------
    auto *central = new QWidget(this);
    auto *vLayout = new QVBoxLayout(central);
    vLayout->setContentsMargins(0, 0, 0, 0);
    vLayout->setSpacing(0);
    vLayout->addWidget(splitter);
    vLayout->addWidget(bottomBar);
    setCentralWidget(central);

    // --- worker -------------------------------------------------------------
    m_worker = new BatchWorker(this);

    // --- signal wiring ------------------------------------------------------
    connect(m_filePanel, &FileTreePanel::filesSelected,
            this, &MainWindow::onFilesSelected);
    connect(m_opPanel, &OperationPanel::ruleChanged,
            this, &MainWindow::refreshPreview);
    connect(m_applyBtn, &QPushButton::clicked,
            this, &MainWindow::onApply);
    connect(m_undoBtn, &QPushButton::clicked,
            this, &MainWindow::onUndo);
    connect(m_worker, &BatchWorker::progress,
            this, &MainWindow::onWorkerProgress);
    connect(m_worker, &BatchWorker::batchFinished,
            this, &MainWindow::onWorkerFinished);
    connect(m_worker, &BatchWorker::error,
            this, &MainWindow::onWorkerError);
}

MainWindow::~MainWindow() {}

// ---------------------------------------------------------------------------
// slots
// ---------------------------------------------------------------------------

void MainWindow::onFilesSelected(QStringList paths)
{
    m_currentFiles = paths;
    refreshPreview();
}

void MainWindow::refreshPreview()
{
    m_previewPanel->refresh(
        m_currentFiles,
        m_opPanel->currentRule(),
        m_opPanel->currentOperation(),
        m_opPanel->destPath()
    );
}

void MainWindow::onApply()
{
    if (m_worker->isRunning())
        return;

    if (m_currentFiles.isEmpty()) {
        m_statusLabel->setText("Nothing to do");
        return;
    }

    RenameRule    rule   = m_opPanel->currentRule();
    OperationType opType = m_opPanel->currentOperation();
    QString       dest   = m_opPanel->destPath();

    // Build filter list
    QStringList filterParts;
    if (!rule.filter.isEmpty())
        filterParts = rule.filter.split(';', Qt::SkipEmptyParts);

    QList<FileOperation> ops;
    int numberingIndex = 0;

    for (const QString &path : m_currentFiles) {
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

        FileOperation op;
        op.type       = opType;
        op.sourcePath = path;

        if (opType == OperationType::Rename) {
            QString newName = applyRenameRule(path, rule, numberingIndex);
            op.destPath = fi.dir().absolutePath() + "/" + newName;
        } else {
            // Move or Copy
            op.destPath = dest + "/" + fileName;
        }

        ++numberingIndex;
        ops.append(op);
    }

    if (ops.isEmpty()) {
        m_statusLabel->setText("Nothing to do");
        return;
    }

    m_applyBtn->setEnabled(false);
    m_progressBar->setValue(0);
    m_progressBar->show();
    m_statusLabel->setText("Working…");

    m_worker->setup(ops);
    m_worker->start();
}

void MainWindow::onUndo()
{
    if (m_worker->isRunning() || m_undoStack.isEmpty())
        return;

    QList<FileOperation> last = m_undoStack.pop();

    if (m_undoStack.isEmpty())
        m_undoBtn->setEnabled(false);

    // Separate copy ops (need direct delete) from rename/move (use worker)
    QList<FileOperation> reverseOps;

    for (const FileOperation &op : last) {
        if (op.type == OperationType::Copy) {
            // Just remove the copy destination
            QFile::remove(op.destPath);
        } else {
            // Rename or Move: swap source <-> dest
            FileOperation rev;
            rev.type       = op.type;
            rev.sourcePath = op.destPath;
            rev.destPath   = op.sourcePath;
            reverseOps.append(rev);
        }
    }

    if (!reverseOps.isEmpty()) {
        m_isUndoing = true;
        m_applyBtn->setEnabled(false);
        m_progressBar->setValue(0);
        m_progressBar->show();
        m_statusLabel->setText("Undoing…");

        m_worker->setup(reverseOps);
        m_worker->start();
    } else {
        m_statusLabel->setText("Undo complete");
        refreshPreview();
    }
}

void MainWindow::onWorkerProgress(int percent)
{
    m_progressBar->setValue(percent);
}

void MainWindow::onWorkerFinished(QList<FileOperation> completed)
{
    // Only push to undo stack if this was a forward operation (not an undo run).
    if (!m_isUndoing) {
        m_undoStack.push(completed);
        m_undoBtn->setEnabled(true);
    }
    m_isUndoing = false;

    m_progressBar->hide();
    m_applyBtn->setEnabled(true);
    m_statusLabel->setText(QString("Done — %1 files processed").arg(completed.size()));

    refreshPreview();
}

void MainWindow::onWorkerError(QString message)
{
    m_statusLabel->setText(m_statusLabel->text() + " | " + message);
}
