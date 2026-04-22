#pragma once
#include <QWidget>
#include <QStringList>

class QFileSystemModel;
class QTreeView;
class QLabel;
class QPushButton;

class FileTreePanel : public QWidget
{
    Q_OBJECT
public:
    explicit FileTreePanel(QWidget *parent = nullptr);

signals:
    void filesSelected(QStringList paths);

private slots:
    void onOpenFolder();
    void onSelectionChanged();

private:
    QPushButton      *m_openBtn;
    QLabel           *m_pathLabel;
    QTreeView        *m_treeView;
    QFileSystemModel *m_model;
};
