#pragma once
#include <QMainWindow>
#include <QStringList>
#include <QStack>
#include <QList>
#include "FileOperation.h"

class FileTreePanel;
class OperationPanel;
class PreviewPanel;
class BatchWorker;
class QPushButton;
class QProgressBar;
class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onFilesSelected(QStringList paths);
    void refreshPreview();
    void onApply();
    void onUndo();
    void onWorkerProgress(int percent);
    void onWorkerFinished(QList<FileOperation> completed);
    void onWorkerError(QString message);

private:
    // Panels
    FileTreePanel  *m_filePanel;
    OperationPanel *m_opPanel;
    PreviewPanel   *m_previewPanel;

    // Bottom bar
    QPushButton  *m_applyBtn;
    QPushButton  *m_undoBtn;
    QProgressBar *m_progressBar;
    QLabel       *m_statusLabel;

    // Worker & state
    BatchWorker              *m_worker;
    bool                      m_isUndoing = false;
    QStringList               m_currentFiles;
    QStack<QList<FileOperation>> m_undoStack;
};
