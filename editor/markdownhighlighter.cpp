#include "markdownhighlighter.h"

#include <QApplication>
#include <QPalette>
#include <utility>

MarkdownHighlighter::MarkdownHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    setupRules();
}

void MarkdownHighlighter::refreshTheme()
{
    setupRules();
    rehighlight();
}

void MarkdownHighlighter::setupRules()
{
    HighlightingRule rule;
    rules.clear();

    const bool isDark = QApplication::palette().color(QPalette::Window).lightness() < 128;

    const QColor inlineCodeBg = isDark ? QColor("#2d333b") : QColor("#eef1f5");
    const QColor inlineCodeFg = isDark ? QColor("#e6edf3") : QColor("#24292f");
    const QColor codeBlockBg = isDark ? QColor("#1f242c") : QColor("#f5f7fa");
    const QColor codeBlockFg = isDark ? QColor("#e6edf3") : QColor("#1f2328");
    const QColor fenceFg = isDark ? QColor("#8b949e") : QColor("#6e7781");
    const QColor tableBg = isDark ? QColor("#252a33") : QColor("#f9f9f9");
    const QColor tableFg = isDark ? QColor("#e6edf3") : QColor("#1f2328");
    const QColor pipeFg = isDark ? QColor("#d2a8ff") : QColor("#6f42c1");
    const QColor quoteFg = isDark ? QColor("#8b949e") : QColor("#57606a");
    const QColor linkFg = isDark ? QColor("#58a6ff") : QColor("#0969da");
    const QColor imageFg = isDark ? QColor("#3fb950") : QColor("#1a7f37");
    const QColor checkFg = isDark ? QColor("#79c0ff") : QColor("#0550ae");

    // Formats pour les blocs de code multi-lignes (``` et ~~~)
    codeBlockFormat = QTextCharFormat();
    codeBlockFormat.setFontFixedPitch(true);
    codeBlockFormat.setFontFamilies({QStringLiteral("Menlo"), QStringLiteral("Courier New"), QStringLiteral("Monospace")});
    codeBlockFormat.setBackground(codeBlockBg);
    codeBlockFormat.setForeground(codeBlockFg);

    fenceFormat = QTextCharFormat();
    fenceFormat.setForeground(Qt::transparent);
    fenceFormat.setFontPointSize(1);
    fenceFormat.setFontStretch(1);

    // Format pour rendre les balises invisibles
    QTextCharFormat transparentFormat;
    transparentFormat.setForeground(Qt::transparent);
    transparentFormat.setFontPointSize(1);
    transparentFormat.setFontStretch(1);

    // Titres (#, ##, ###)
    QTextCharFormat titleFormat;
    titleFormat.setFontWeight(QFont::Bold);

    titleFormat.setFontPointSize(30);
    rule.pattern = QRegularExpression("^(#\\s?)([^#].*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, titleFormat);
    rules.append(rule);

    titleFormat.setFontPointSize(25);
    rule.pattern = QRegularExpression("^(##\\s?)([^#].*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, titleFormat);
    rules.append(rule);

    titleFormat.setFontPointSize(20);
    rule.pattern = QRegularExpression("^(###\\s?)([^#].*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, titleFormat);
    rules.append(rule);

    // Gras (**texte**)
    QTextCharFormat boldFormat;
    boldFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("(\\*\\*)(.*?)(\\*\\*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, boldFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Italique (_texte_)
    QTextCharFormat italicFormat;
    italicFormat.setFontItalic(true);
    rule.pattern = QRegularExpression("(_)([^_]+)(_)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, italicFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Souligné (++texte++)
    QTextCharFormat underlineFormat;
    underlineFormat.setFontUnderline(true);
    rule.pattern = QRegularExpression("(\\+\\+)(.*?)(\\+\\+)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, underlineFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Code inline (`code`)
    QTextCharFormat codeFormat;
    codeFormat.setFontFixedPitch(true);
    codeFormat.setFontFamilies({QStringLiteral("Menlo"), QStringLiteral("Courier New"), QStringLiteral("Monospace")});
    codeFormat.setBackground(inlineCodeBg);
    codeFormat.setForeground(inlineCodeFg);
    rule.pattern = QRegularExpression("(`)([^`]+)(`)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, codeFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Citations (> texte)
    QTextCharFormat quoteFormat;
    quoteFormat.setForeground(quoteFg);
    quoteFormat.setFontItalic(true);
    rule.pattern = QRegularExpression("^>\\s?.*");
    rule.format = quoteFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    // Liens [texte](url)
    QTextCharFormat linkFormat;
    linkFormat.setForeground(linkFg);
    linkFormat.setFontUnderline(true);
    QTextCharFormat urlMutedFormat;
    urlMutedFormat.setForeground(fenceFg);
    rule.pattern = QRegularExpression("(\\[)([^\\]]+)(\\]\\([^)]+\\))");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, urlMutedFormat);
    rule.capturingGroupFormats.insert(2, linkFormat);
    rule.capturingGroupFormats.insert(3, urlMutedFormat);
    rules.append(rule);

    // Images ![alt](url)
    QTextCharFormat imageFormat;
    imageFormat.setForeground(imageFg);
    imageFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("!\\[[^\\]]*\\]\\([^)]+\\)");
    rule.format = imageFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    // --- GESTION DES TABLEAUX ---
    QTextCharFormat tableBaseFormat;
    tableBaseFormat.setFontFixedPitch(true);
    tableBaseFormat.setFontFamilies({QStringLiteral("Menlo"), QStringLiteral("Courier New"), QStringLiteral("Monospace")});
    tableBaseFormat.setBackground(tableBg);
    tableBaseFormat.setForeground(tableFg);

    rule.pattern = QRegularExpression("^\\s*\\|.*\\|\\s*$");
    rule.format = tableBaseFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    QTextCharFormat pipeFormat = tableBaseFormat;
    pipeFormat.setForeground(pipeFg);
    pipeFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("\\|");
    rule.format = pipeFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    QTextCharFormat separatorFormat = tableBaseFormat;
    separatorFormat.setForeground(fenceFg);
    rule.pattern = QRegularExpression("^\\s*\\|[\\s\\-:\\|]+\\|\\s*$");
    rule.format = separatorFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    // Ligne horizontale (---)
    QTextCharFormat lineFormat;
    lineFormat.setForeground(Qt::transparent);
    lineFormat.setUnderlineStyle(QTextCharFormat::SingleUnderline);
    lineFormat.setUnderlineColor(Qt::gray);
    lineFormat.setFontWeight(QFont::Bold);
    lineFormat.setFontLetterSpacingType(QFont::AbsoluteSpacing);
    lineFormat.setFontLetterSpacing(10000);
    rule.pattern = QRegularExpression("^(\\s*(?:[-*_\\s]){2,})([-*_\\s])\\s*$");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, lineFormat);
    rules.append(rule);

    // Listes à puces, numérotées et cases à cocher
    QTextCharFormat bulletFormat;
    bulletFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("^\\s*(?:[-*+])\\s");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(0, bulletFormat);
    rules.append(rule);

    QTextCharFormat checkboxFormat;
    checkboxFormat.setForeground(checkFg);
    checkboxFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("^\\s*[-*+]\\s\\[[ xX]\\]");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(0, checkboxFormat);
    rules.append(rule);

    QTextCharFormat numberFormat;
    numberFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("^\\s*(\\d+\\.\\s)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(0, numberFormat);
    rules.append(rule);
}

void MarkdownHighlighter::applyMergedFormat(int start, int length, const QTextCharFormat &newFormat)
{
    for (int pos = start; pos < start + length; ++pos) {
        QTextCharFormat merged = format(pos);
        merged.merge(newFormat);
        setFormat(pos, 1, merged);
    }
}

void MarkdownHighlighter::highlightBlock(const QString &text)
{
    static const QRegularExpression backtickFence("^\\s*```");
    static const QRegularExpression tildeFence("^\\s*~~~");

    const int prevState = previousBlockState() < 0 ? 0 : previousBlockState();

    // Gestion des blocs de code multi-lignes (``` ou ~~~)
    const bool isBacktick = backtickFence.match(text).hasMatch();
    const bool isTilde = tildeFence.match(text).hasMatch();

    if (prevState == 0) {
        if (isBacktick) {
            setCurrentBlockState(1);
            setFormat(0, text.length(), fenceFormat);
            return;
        }
        if (isTilde) {
            setCurrentBlockState(2);
            setFormat(0, text.length(), fenceFormat);
            return;
        }
        setCurrentBlockState(0);
    } else if (prevState == 1) {
        if (isBacktick) {
            setCurrentBlockState(0);
            setFormat(0, text.length(), fenceFormat);
        } else {
            setCurrentBlockState(1);
            setFormat(0, text.length(), codeBlockFormat);
        }
        return;
    } else if (prevState == 2) {
        if (isTilde) {
            setCurrentBlockState(0);
            setFormat(0, text.length(), fenceFormat);
        } else {
            setCurrentBlockState(2);
            setFormat(0, text.length(), codeBlockFormat);
        }
        return;
    }

    // Règles Markdown classiques (avec fusion pour cumuler H1 + gras + italique + souligné)
    for (const HighlightingRule &rule : std::as_const(rules)) {
        QRegularExpressionMatchIterator it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();

            if (rule.capturingGroupFormats.isEmpty()) {
                applyMergedFormat(match.capturedStart(), match.capturedLength(), rule.format);
            } else {
                QMapIterator<int, QTextCharFormat> i(rule.capturingGroupFormats);
                while (i.hasNext()) {
                    i.next();
                    int groupIndex = i.key();
                    if (match.capturedLength(groupIndex) > 0) {
                        applyMergedFormat(match.capturedStart(groupIndex),
                                          match.capturedLength(groupIndex),
                                          i.value());
                    }
                }
            }
        }
    }
}
