#include "FileTreePanel.h"
#include "AppStyle.h"

#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QTreeView>
#include <QFileSystemModel>
#include <QFileDialog>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QDir>

FileTreePanel::FileTreePanel(QWidget *parent)
    : QWidget(parent)
{
    // --- widgets ---
    m_openBtn = new QPushButton(tr("Open Folder"), this);
    m_openBtn->setStyleSheet(QString(
        "QPushButton { background:%1; color:%2; border:none; padding:6px 12px; border-radius:4px; }"
        "QPushButton:hover { background:%3; }"
        "QPushButton:pressed { background:%4; }"
    ).arg(Color::Primary).arg(Color::TextSidebar)
     .arg(Color::PrimaryHover).arg(Color::PrimaryPress));

    m_pathLabel = new QLabel(tr("No folder selected"), this);
    m_pathLabel->setStyleSheet(QString("color:%1; font-size:9px; padding:4px;").arg(Color::TextSidebarDim));
    m_pathLabel->setWordWrap(true);

    m_model = new QFileSystemModel(this);
    m_model->setRootPath(QString());

    m_treeView = new QTreeView(this);
    m_treeView->setModel(m_model);
    m_treeView->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_treeView->setHeaderHidden(true);
    // hide size, type, date modified columns
    m_treeView->hideColumn(1);
    m_treeView->hideColumn(2);
    m_treeView->hideColumn(3);
    m_treeView->setStyleSheet(QString(
        "QTreeView { background:%1; color:%2; border:none; outline:none; }"
        "QTreeView::item:hover { background:%3; }"
        "QTreeView::item:selected { background:%4; color:%2; }"
        "QTreeView::branch { background:%1; color:%5; }"
        "QTreeView::branch:has-children:closed { color:%5; }"
        "QTreeView::branch:has-children:open   { color:%5; }"
    ).arg(Color::BgSidebar).arg(Color::TextSidebar)
     .arg(Color::SidebarHover).arg(Color::SidebarSelect)
     .arg(Color::TextSidebarDim));

    // --- layout ---
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(4);
    layout->addWidget(m_openBtn);
    layout->addWidget(m_pathLabel);
    layout->addWidget(m_treeView, 1);

    setStyleSheet(QString("background:%1;").arg(Color::BgSidebar));

    // --- connections ---
    connect(m_openBtn, &QPushButton::clicked, this, &FileTreePanel::onOpenFolder);
    connect(m_treeView->selectionModel(), &QItemSelectionModel::selectionChanged,
            this, [this](){ onSelectionChanged(); });
}

void FileTreePanel::onOpenFolder()
{
    QString dir = QFileDialog::getExistingDirectory(
        this, tr("Select Folder"), QString(),
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);

    if (dir.isEmpty())
        return;

    m_model->setRootPath(dir);
    QModelIndex rootIdx = m_model->index(dir);
    m_treeView->setRootIndex(rootIdx);
    m_pathLabel->setText(dir);

    // Auto-select all direct files in the folder
    // Wait for model to populate, then select files
    m_treeView->selectionModel()->clearSelection();

    // Collect direct file children
    QStringList autoPaths;
    int rows = m_model->rowCount(rootIdx);
    for (int i = 0; i < rows; ++i) {
        QModelIndex child = m_model->index(i, 0, rootIdx);
        if (!m_model->isDir(child)) {
            m_treeView->selectionModel()->select(child, QItemSelectionModel::Select);
            autoPaths << m_model->filePath(child);
        }
    }

    if (!autoPaths.isEmpty())
        emit filesSelected(autoPaths);
}

void FileTreePanel::onSelectionChanged()
{
    QStringList paths;
    const QModelIndexList indexes = m_treeView->selectionModel()->selectedIndexes();
    for (const QModelIndex &idx : indexes) {
        // selectedIndexes returns one entry per visible column; only process column 0
        if (idx.column() != 0)
            continue;
        const QString path = m_model->filePath(idx);
        if (!m_model->isDir(idx))
            paths << path;
    }
    emit filesSelected(paths);
}
