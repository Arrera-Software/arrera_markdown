#ifndef MARKDOWNHIGHLIGHTER_H
#define MARKDOWNHIGHLIGHTER_H

#include <QMap>
#include <QRegularExpression>
#include <QSyntaxHighlighter>
#include <QVector>

class MarkdownHighlighter : public QSyntaxHighlighter
{
public:
    explicit MarkdownHighlighter(QTextDocument *parent = nullptr);
    void refreshTheme();

private:
    struct HighlightingRule {
        QRegularExpression pattern;
        QTextCharFormat format;
        QMap<int, QTextCharFormat> capturingGroupFormats;
    };

    QVector<HighlightingRule> rules;
    QRegularExpression inlineCodePattern;
    QTextCharFormat inlineCodeFormat;
    QTextCharFormat transparentFormat;
    QTextCharFormat codeBlockFormat;
    QTextCharFormat fenceFormat;
    QTextCharFormat tableBaseFormat;
    QTextCharFormat pipeFormat;
    QTextCharFormat tableSeparatorFormat;

    void setupRules();
    void applyMergedFormat(int start, int length, const QTextCharFormat &newFormat);

protected:
    void highlightBlock(const QString &text) override;
};

#endif // MARKDOWNHIGHLIGHTER_H
