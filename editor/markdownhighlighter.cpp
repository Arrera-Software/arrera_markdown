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
    transparentFormat = QTextCharFormat();
    transparentFormat.setForeground(Qt::transparent);
    transparentFormat.setFontPointSize(1);
    transparentFormat.setFontStretch(1);

    // Code inline (`code` ou ``code``) - géré en priorité pour protéger son contenu
    inlineCodeFormat = QTextCharFormat();
    inlineCodeFormat.setFontFixedPitch(true);
    inlineCodeFormat.setFontFamilies({QStringLiteral("Menlo"), QStringLiteral("Courier New"), QStringLiteral("Monospace")});
    inlineCodeFormat.setBackground(inlineCodeBg);
    inlineCodeFormat.setForeground(inlineCodeFg);
    inlineCodePattern = QRegularExpression("(?<!\\\\)(?<!`)(`+)(?!`)(.+?)(?<!`)(\\1)(?!`)");

    // Formats pour les tableaux (appliqués uniquement sur les lignes de tableau)
    tableBaseFormat = QTextCharFormat();
    tableBaseFormat.setFontFixedPitch(true);
    tableBaseFormat.setFontFamilies({QStringLiteral("Menlo"), QStringLiteral("Courier New"), QStringLiteral("Monospace")});
    tableBaseFormat.setBackground(tableBg);
    tableBaseFormat.setForeground(tableFg);

    pipeFormat = tableBaseFormat;
    pipeFormat.setForeground(pipeFg);
    pipeFormat.setFontWeight(QFont::Bold);

    tableSeparatorFormat = tableBaseFormat;
    tableSeparatorFormat.setForeground(fenceFg);

    // Titres ATX H1 à H6 (# Titre ... ###### Titre, espace obligatoire selon CommonMark)
    const int titleSizes[] = {30, 25, 20, 17, 15, 13};
    for (int level = 1; level <= 6; ++level) {
        QTextCharFormat titleFormat;
        titleFormat.setFontWeight(QFont::Bold);
        titleFormat.setFontPointSize(titleSizes[level - 1]);

        const QString hashes = QString(level, QLatin1Char('#'));
        rule.pattern = QRegularExpression(QStringLiteral("^\\s{0,3}(%1\\s+)(.+)$").arg(hashes));
        rule.capturingGroupFormats.clear();
        rule.capturingGroupFormats.insert(1, transparentFormat);
        rule.capturingGroupFormats.insert(2, titleFormat);
        rules.append(rule);
    }

    // Gras + Italique (***texte*** et ___texte___)
    QTextCharFormat boldItalicFormat;
    boldItalicFormat.setFontWeight(QFont::Bold);
    boldItalicFormat.setFontItalic(true);

    rule.pattern = QRegularExpression("(?<!\\\\)(\\*\\*\\*)(.+?)(?<!\\\\)(\\*\\*\\*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, boldItalicFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    rule.pattern = QRegularExpression("(?<![\\\\\\w])(___)(.+?)(?<!\\\\)(___)(?!\\w)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, boldItalicFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Gras (**texte** et __texte__)
    QTextCharFormat boldFormat;
    boldFormat.setFontWeight(QFont::Bold);

    rule.pattern = QRegularExpression("(?<![\\\\*])(\\*\\*)(?!\\*)(.+?)(?<![\\\\*])(\\*\\*)(?!\\*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, boldFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    rule.pattern = QRegularExpression("(?<![\\\\\\w_])(__)(?!_)(.+?)(?<![\\\\_])(__)(?![\\w_])");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, boldFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Italique (*texte* et _texte_, sans capturer l'intérieur des mots snake_case)
    QTextCharFormat italicFormat;
    italicFormat.setFontItalic(true);

    rule.pattern = QRegularExpression("(?<![\\\\*])(\\*)([^\\*\\n]+?)(?<![\\\\*])(\\*)(?!\\*)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, italicFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    rule.pattern = QRegularExpression("(?<![\\\\\\w_])(_)([^_\\n]+?)(?<![\\\\_])(_)(?![\\w_])");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, italicFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Barré (~~texte~~, GFM)
    QTextCharFormat strikeFormat;
    strikeFormat.setFontStrikeOut(true);
    rule.pattern = QRegularExpression("(?<!\\\\)(~~)(.+?)(?<!\\\\)(~~)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, strikeFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Souligné (++texte++, extension éditeur)
    QTextCharFormat underlineFormat;
    underlineFormat.setFontUnderline(true);
    rule.pattern = QRegularExpression("(?<!\\\\)(\\+\\+)(.+?)(?<!\\\\)(\\+\\+)");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, underlineFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Citations (> texte)
    QTextCharFormat quoteFormat;
    quoteFormat.setForeground(quoteFg);
    quoteFormat.setFontItalic(true);
    rule.pattern = QRegularExpression("^\\s{0,3}>.*");
    rule.format = quoteFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    // Liens [texte](url) - ignore les images ![alt](url)
    QTextCharFormat linkFormat;
    linkFormat.setForeground(linkFg);
    linkFormat.setFontUnderline(true);
    rule.pattern = QRegularExpression("(?<![!\\\\])(\\[)([^\\]\\n]+)(\\]\\([^)\\n]+\\))");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, linkFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rules.append(rule);

    // Images ![alt](url)
    QTextCharFormat imageFormat;
    imageFormat.setForeground(imageFg);
    imageFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("(?<!\\\\)!\\[[^\\]\\n]*\\]\\([^)\\n]+\\)");
    rule.format = imageFormat;
    rule.capturingGroupFormats.clear();
    rules.append(rule);

    // Ligne horizontale (---, ***, ___ : au moins 3 caractères identiques selon CommonMark)
    QTextCharFormat lineFormat;
    lineFormat.setForeground(Qt::transparent);
    lineFormat.setUnderlineStyle(QTextCharFormat::SingleUnderline);
    lineFormat.setUnderlineColor(Qt::gray);
    lineFormat.setFontWeight(QFont::Bold);
    lineFormat.setFontLetterSpacingType(QFont::AbsoluteSpacing);
    lineFormat.setFontLetterSpacing(10000);
    rule.pattern = QRegularExpression(
        "^\\s{0,3}(?:((?:\\*[ \\t]*){2,})(\\*)|((?:-[ \\t]*){2,})(-)|((?:_[ \\t]*){2,})(_))[ \\t]*$");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(1, transparentFormat);
    rule.capturingGroupFormats.insert(2, lineFormat);
    rule.capturingGroupFormats.insert(3, transparentFormat);
    rule.capturingGroupFormats.insert(4, lineFormat);
    rule.capturingGroupFormats.insert(5, transparentFormat);
    rule.capturingGroupFormats.insert(6, lineFormat);
    rules.append(rule);

    // Listes à puces, numérotées et cases à cocher
    QTextCharFormat bulletFormat;
    bulletFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("^\\s*[-*+]\\s+");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(0, bulletFormat);
    rules.append(rule);

    QTextCharFormat checkboxFormat;
    checkboxFormat.setForeground(Qt::transparent);
    rule.pattern = QRegularExpression("^\\s*[-*+]\\s+\\[[ xX]\\]");
    rule.capturingGroupFormats.clear();
    rule.capturingGroupFormats.insert(0, checkboxFormat);
    rules.append(rule);

    QTextCharFormat numberFormat;
    numberFormat.setFontWeight(QFont::Bold);
    rule.pattern = QRegularExpression("^\\s*\\d{1,9}[.)]\\s+");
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
    static const QRegularExpression openBacktickFence("^\\s{0,3}```");
    static const QRegularExpression closeBacktickFence("^\\s{0,3}```\\s*$");
    static const QRegularExpression openTildeFence("^\\s{0,3}~~~");
    static const QRegularExpression closeTildeFence("^\\s{0,3}~~~\\s*$");
    static const QRegularExpression tableRowPattern("^\\s*\\|.*\\|\\s*$");
    static const QRegularExpression tableSepPattern("^\\s*\\|[\\s\\-:\\|]+\\|\\s*$");

    const int prevState = previousBlockState() < 0 ? 0 : previousBlockState();

    // Gestion des blocs de code multi-lignes (``` ou ~~~)
    if (prevState == 0) {
        if (openBacktickFence.match(text).hasMatch()) {
            setCurrentBlockState(1);
            setFormat(0, text.length(), fenceFormat);
            return;
        }
        if (openTildeFence.match(text).hasMatch()) {
            setCurrentBlockState(2);
            setFormat(0, text.length(), fenceFormat);
            return;
        }
        setCurrentBlockState(0);
    } else if (prevState == 1) {
        if (closeBacktickFence.match(text).hasMatch()) {
            setCurrentBlockState(0);
            setFormat(0, text.length(), fenceFormat);
        } else {
            setCurrentBlockState(1);
            setFormat(0, text.length(), codeBlockFormat);
        }
        return;
    } else if (prevState == 2) {
        if (closeTildeFence.match(text).hasMatch()) {
            setCurrentBlockState(0);
            setFormat(0, text.length(), fenceFormat);
        } else {
            setCurrentBlockState(2);
            setFormat(0, text.length(), codeBlockFormat);
        }
        return;
    }

    // Repérage des spans de code inline pour protéger leur contenu des autres règles
    QVector<bool> protectedChars(text.length(), false);
    QRegularExpressionMatchIterator codeIt = inlineCodePattern.globalMatch(text);
    while (codeIt.hasNext()) {
        const QRegularExpressionMatch m = codeIt.next();
        const int start = m.capturedStart();
        const int end = m.capturedEnd();
        for (int p = start; p < end && p < text.length(); ++p) {
            protectedChars[p] = true;
        }
        applyMergedFormat(m.capturedStart(1), m.capturedLength(1), transparentFormat);
        applyMergedFormat(m.capturedStart(2), m.capturedLength(2), inlineCodeFormat);
        applyMergedFormat(m.capturedStart(3), m.capturedLength(3), transparentFormat);
    }

    auto overlapsProtected = [&protectedChars](int start, int length) {
        for (int p = start; p < start + length && p < protectedChars.size(); ++p) {
            if (protectedChars[p]) {
                return true;
            }
        }
        return false;
    };

    // Tableaux Markdown (uniquement sur les lignes de tableau)
    if (tableRowPattern.match(text).hasMatch()) {
        const bool isSep = tableSepPattern.match(text).hasMatch();
        applyMergedFormat(0, text.length(), isSep ? tableSeparatorFormat : tableBaseFormat);
        for (int p = 0; p < text.length(); ++p) {
            if (text[p] == QLatin1Char('|') && !protectedChars[p]) {
                applyMergedFormat(p, 1, pipeFormat);
            }
        }
    }

    // Règles Markdown classiques (avec fusion pour cumuler H1 + gras + italique + souligné)
    for (const HighlightingRule &rule : std::as_const(rules)) {
        QRegularExpressionMatchIterator it = rule.pattern.globalMatch(text);
        while (it.hasNext()) {
            const QRegularExpressionMatch match = it.next();
            if (overlapsProtected(match.capturedStart(), match.capturedLength())) {
                continue;
            }

            if (rule.capturingGroupFormats.isEmpty()) {
                applyMergedFormat(match.capturedStart(), match.capturedLength(), rule.format);
            } else {
                QMapIterator<int, QTextCharFormat> i(rule.capturingGroupFormats);
                while (i.hasNext()) {
                    i.next();
                    const int groupIndex = i.key();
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
