#ifndef MARKDOWNEDITOR_H
#define MARKDOWNEDITOR_H

#include <QEvent>
#include <QPushButton>
#include <QResizeEvent>
#include <QStringList>
#include <QTextEdit>
#include <QVector>
#include "editor/markdownhighlighter.h"

class QTextTable;

class MarkdownEditor : public QTextEdit
{
public:
    explicit MarkdownEditor(QWidget *parent = nullptr);

    void setMarkdownContent(const QString &markdown);
    QString toMarkdownContent() const;
    QString getHtmlContent() const;

    void insertRealTable(int dataRows, int cols);

protected:
    void changeEvent(QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    MarkdownHighlighter *highlighter;
    QVector<QPushButton *> copyButtons;

    void updateCodeBlockSelections();
    void updateCopyButtons();
    void copyCodeBlockAt(int startBlockNumber, QPushButton *btn);
    void insertTableFromRows(QTextCursor &cursor, const QVector<QStringList> &rows);
    void applyTableStyling(QTextTable *table);
};

#endif // MARKDOWNEDITOR_H
