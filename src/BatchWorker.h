#pragma once
#include <QThread>
#include <QList>
#include "FileOperation.h"

class BatchWorker : public QThread
{
    Q_OBJECT
public:
    explicit BatchWorker(QObject *parent = nullptr);
    void setup(QList<FileOperation> ops);

signals:
    void progress(int percent);
    void batchFinished(QList<FileOperation> completed);
    void error(QString message);

protected:
    void run() override;

private:
    QList<FileOperation> m_ops;
};
