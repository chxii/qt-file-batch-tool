#pragma once
#include <QWidget>
#include <functional>
#include "RenameRule.h"
#include "FileOperation.h"

class QTabWidget;
class QLineEdit;
class QComboBox;
class QLabel;

class OperationPanel : public QWidget
{
    Q_OBJECT
public:
    explicit OperationPanel(QWidget *parent = nullptr);

    RenameRule    currentRule()      const;
    OperationType currentOperation() const;
    QString       destPath()         const;

signals:
    void ruleChanged();

private slots:
    void onRegexFindChanged(const QString &text);
    void onBrowseMove();
    void onBrowseCopy();

private:
    QWidget *buildRenameTab();
    QWidget *buildMoveTab();
    QWidget *buildCopyTab();
    QWidget *buildDestTab(QLineEdit *&pathEdit, std::function<void()> browseCallback);

    QTabWidget *m_tabs;

    // Rename tab
    QLineEdit *m_prefix;
    QLineEdit *m_suffix;
    QComboBox *m_numbering;
    QLineEdit *m_regexFind;
    QLineEdit *m_regexReplace;
    QLineEdit *m_filter;
    QLabel    *m_regexStatus;

    // Move / Copy tabs
    QLineEdit *m_moveDest;
    QLineEdit *m_copyDest;
};
