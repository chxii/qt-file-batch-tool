#include "BatchWorker.h"
#include <QFile>

BatchWorker::BatchWorker(QObject *parent)
    : QThread(parent)
{
}

void BatchWorker::setup(QList<FileOperation> ops)
{
    m_ops = ops;
}

void BatchWorker::run()
{
    QList<FileOperation> completed;
    int total = m_ops.size();

    for (int i = 0; i < total; ++i) {
        const FileOperation &op = m_ops[i];
        bool ok = false;

        switch (op.type) {
        case OperationType::Rename:
            ok = QFile::rename(op.sourcePath, op.destPath);
            break;
        case OperationType::Copy:
            ok = QFile::copy(op.sourcePath, op.destPath);
            break;
        case OperationType::Move:
            ok = QFile::rename(op.sourcePath, op.destPath);
            if (!ok) {
                // cross-device fallback: copy then remove
                if (QFile::copy(op.sourcePath, op.destPath)) {
                    QFile::remove(op.sourcePath);
                    ok = true;
                }
            }
            break;
        }

        if (ok) {
            completed.append(op);
        } else {
            emit error("Failed: " + op.sourcePath);
        }

        emit progress((i + 1) * 100 / total);
    }

    emit batchFinished(completed);
}
