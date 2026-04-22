#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QLabel>
#include "RenameRule.h"
#include "FileOperation.h"

class PreviewPanel : public QWidget
{
    Q_OBJECT
public:
    explicit PreviewPanel(QWidget *parent = nullptr);

public slots:
    void refresh(QStringList files, RenameRule rule, OperationType opType, QString destPath);

private:
    QTableWidget *m_table;
    QLabel       *m_statusLabel;

    QString computeNewName(const QString &filePath, const RenameRule &rule,
                           OperationType opType, const QString &destPath,
                           int numberingIndex);
};
