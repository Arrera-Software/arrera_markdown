#include "markdowneditor.h"

#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPalette>
#include <QPushButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QScrollBar>
#include <QSet>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextDocument>
#include <QTextTable>
#include <QTextTableCell>
#include <QTextTableFormat>
#include <QTimer>
#include <QToolTip>
#include <QUrl>

namespace {
bool isBlockLine(const QString &line)
{
    const QString trimmed = line.trimmed();
    if (trimmed.isEmpty()) {
        return true;
    }

    static const QRegularExpression blockPattern(
        "^(#{1,6}\\s|[-*+]\\s|\\d+\\.\\s|>\\s|```|~~~|\\||---+$|___+$|\\*\\*\\*+$)");

    return blockPattern.match(trimmed).hasMatch();
}

bool isTableRowLine(const QString &line)
{
    const QString t = line.trimmed();
    return t.startsWith('|') && t.endsWith('|') && t.length() >= 2;
}

bool isTableSeparatorLine(const QString &line)
{
    static const QRegularExpression sepRegex("^\\s*\\|[\\s\\-:\\|]+\\|\\s*$");
    return sepRegex.match(line).hasMatch();
}

QStringList splitTableCells(const QString &line)
{
    QString t = line.trimmed();
    if (t.startsWith('|')) t.remove(0, 1);
    if (t.endsWith('|')) t.chop(1);

    QStringList cells = t.split('|');
    for (QString &cell : cells) {
        cell = cell.trimmed();
    }
    return cells;
}
}

MarkdownEditor::MarkdownEditor(QWidget *parent)
    : QTextEdit(parent)
{
    setAcceptRichText(false);
    highlighter = new MarkdownHighlighter(this->document());
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    viewport()->setMouseTracking(true);

    connect(this, &QTextEdit::textChanged, this, &MarkdownEditor::updateCodeBlockSelections);
    connect(this, &QTextEdit::cursorPositionChanged, this, &MarkdownEditor::updateCodeBlockSelections);
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, &MarkdownEditor::updateCopyButtons);
    connect(verticalScrollBar(), &QScrollBar::valueChanged, this, &MarkdownEditor::updateTaskCheckboxes);
    updateCodeBlockSelections();
}

void MarkdownEditor::changeEvent(QEvent *event)
{
    QTextEdit::changeEvent(event);
    if (event->type() == QEvent::ApplicationPaletteChange || event->type() == QEvent::PaletteChange) {
        if (highlighter) {
            highlighter->refreshTheme();
        }
        updateCodeBlockSelections();
    }
}

void MarkdownEditor::resizeEvent(QResizeEvent *event)
{
    QTextEdit::resizeEvent(event);
    updateCopyButtons();
    updateTaskCheckboxes();
}

QString MarkdownEditor::linkAtPosition(const QPoint &pos) const
{
    const QTextCursor cursor = cursorForPosition(pos);
    const QTextBlock block = cursor.block();
    if (!block.isValid()) {
        return QString();
    }

    const QString text = block.text();
    static const QRegularExpression linkRegex("\\[([^\\]]+)\\]\\(([^)]+)\\)");
    QRegularExpressionMatchIterator it = linkRegex.globalMatch(text);
    const int blockPos = block.position();

    while (it.hasNext()) {
        const QRegularExpressionMatch match = it.next();
        QTextCursor startCur(document());
        startCur.setPosition(blockPos + match.capturedStart(1));
        QTextCursor endCur(document());
        endCur.setPosition(blockPos + match.capturedEnd(1));

        const QRect startRect = cursorRect(startCur);
        const QRect endRect = cursorRect(endCur);

        if (startRect.top() == endRect.top()) {
            const QRect linkRect(startRect.left(), startRect.top(),
                                 endRect.right() - startRect.left(), startRect.height());
            if (linkRect.contains(pos)) {
                return match.captured(2).trimmed();
            }
        } else if (pos.y() >= startRect.top() && pos.y() <= endRect.bottom()) {
            const int posInBlock = cursor.positionInBlock();
            if (posInBlock >= match.capturedStart(1) && posInBlock <= match.capturedEnd(1)) {
                return match.captured(2).trimmed();
            }
        }
    }

    return QString();
}

void MarkdownEditor::updateLinkCursor(const QPoint &pos, Qt::KeyboardModifiers modifiers)
{
    const QString url = linkAtPosition(pos);
    if (!url.isEmpty() && (modifiers & Qt::ControlModifier)) {
        viewport()->setCursor(Qt::PointingHandCursor);
    } else {
        viewport()->setCursor(Qt::IBeamCursor);
    }
}

void MarkdownEditor::mouseMoveEvent(QMouseEvent *event)
{
    const QString url = linkAtPosition(event->pos());
    if (!url.isEmpty()) {
#ifdef Q_OS_APPLE
        const QString hint = tr("Cmd + clic pour ouvrir");
#else
        const QString hint = tr("Ctrl + clic pour ouvrir");
#endif
        QToolTip::showText(event->globalPosition().toPoint(), url + "\n" + hint, viewport());
    } else {
        QToolTip::hideText();
    }

    updateLinkCursor(event->pos(), event->modifiers());
    QTextEdit::mouseMoveEvent(event);
}

void MarkdownEditor::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && (event->modifiers() & Qt::ControlModifier)) {
        const QString url = linkAtPosition(event->pos());
        if (!url.isEmpty()) {
            QDesktopServices::openUrl(QUrl::fromUserInput(url));
            event->accept();
            return;
        }
    }

    QTextEdit::mousePressEvent(event);
}

void MarkdownEditor::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Control) {
        updateLinkCursor(viewport()->mapFromGlobal(QCursor::pos()), event->modifiers());
    }
    QTextEdit::keyPressEvent(event);
}

void MarkdownEditor::keyReleaseEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Control) {
        updateLinkCursor(viewport()->mapFromGlobal(QCursor::pos()), event->modifiers());
    }
    QTextEdit::keyReleaseEvent(event);
}

void MarkdownEditor::updateCodeBlockSelections()
{
    const bool isDark = QApplication::palette().color(QPalette::Window).lightness() < 128;
    const QColor codeBlockBg = isDark ? QColor("#1f242c") : QColor("#f5f7fa");

    QList<QTextEdit::ExtraSelection> selections;
    QTextBlock block = document()->begin();

    while (block.isValid()) {
        const QString trimmed = block.text().trimmed();
        const bool isFence = trimmed.startsWith("```") || trimmed.startsWith("~~~");
        const int state = block.userState();

        if (state == 1 || state == 2 || isFence) {
            QTextEdit::ExtraSelection sel;
            sel.format.setBackground(codeBlockBg);
            sel.format.setProperty(QTextFormat::FullWidthSelection, true);
            sel.cursor = QTextCursor(block);
            sel.cursor.clearSelection();
            selections.append(sel);
        }

        block = block.next();
    }

    setExtraSelections(selections);
    updateCopyButtons();
    updateTaskCheckboxes();
}

void MarkdownEditor::updateCopyButtons()
{
    const bool isDark = QApplication::palette().color(QPalette::Window).lightness() < 128;
    const QString btnStyle = isDark
        ? QStringLiteral("QPushButton { background-color: #30363d; color: #e6edf3; border: 1px solid #444c56; border-radius: 6px; padding: 2px 8px; font-size: 11px; }"
                         "QPushButton:hover { background-color: #3b434d; }")
        : QStringLiteral("QPushButton { background-color: #ffffff; color: #24292f; border: 1px solid #d0d7de; border-radius: 6px; padding: 2px 8px; font-size: 11px; }"
                         "QPushButton:hover { background-color: #f3f4f6; }");

    int usedCount = 0;
    const int vpHeight = viewport()->height();
    const int vpWidth = viewport()->width();

    QTextBlock block = document()->begin();
    while (block.isValid()) {
        const int state = block.userState();
        const int prevState = block.previous().isValid() ? qMax(0, block.previous().userState()) : 0;

        if ((state == 1 || state == 2) && prevState == 0) {
            QTextCursor c(block);
            QRect rect = cursorRect(c);

            if (rect.bottom() >= 0 && rect.top() <= vpHeight) {
                QPushButton *btn = nullptr;
                if (usedCount < copyButtons.size()) {
                    btn = copyButtons[usedCount];
                } else {
                    btn = new QPushButton("Copier", viewport());
                    btn->setCursor(Qt::PointingHandCursor);
                    connect(btn, &QPushButton::clicked, this, [this, btn]() {
                        copyCodeBlockAt(btn->property("blockNumber").toInt(), btn);
                    });
                    copyButtons.append(btn);
                }

                btn->setProperty("blockNumber", block.blockNumber());
                btn->setStyleSheet(btnStyle);
                if (btn->text() != "Copié ✓") {
                    btn->setText("Copier");
                }
                btn->adjustSize();
                const int btnW = qMax(btn->sizeHint().width(), 56);
                const int btnH = 22;
                btn->setFixedSize(btnW, btnH);
                btn->move(qMax(4, vpWidth - btnW - 12), rect.top() + qMax(0, (rect.height() - btnH) / 2));
                btn->show();
                btn->raise();
                ++usedCount;
            }
        }

        block = block.next();
    }

    for (int i = usedCount; i < copyButtons.size(); ++i) {
        copyButtons[i]->hide();
    }
}

void MarkdownEditor::copyCodeBlockAt(int startBlockNumber, QPushButton *btn)
{
    QTextBlock block = document()->findBlockByNumber(startBlockNumber);
    if (!block.isValid()) return;

    const int state = block.userState();
    QStringList codeLines;
    QTextBlock current = block.next();
    while (current.isValid() && current.userState() == state) {
        codeLines.append(current.text());
        current = current.next();
    }

    QApplication::clipboard()->setText(codeLines.join('\n'));

    if (btn) {
        btn->setText("Copié ✓");
        btn->adjustSize();
        QTimer::singleShot(1500, btn, [this, btn]() {
            btn->setText("Copier");
            updateCopyButtons();
        });
    }
    setFocus();
}

void MarkdownEditor::applyTableStyling(QTextTable *table)
{
    if (!table) return;

    const bool isDark = QApplication::palette().color(QPalette::Window).lightness() < 128;
    const QColor borderCol = isDark ? QColor("#444c56") : QColor("#c8d1dc");
    const QColor headerBg = isDark ? QColor("#2d333b") : QColor("#eef2f7");

    QTextTableFormat fmt;
    fmt.setBorder(1.0);
    fmt.setBorderBrush(borderCol);
    fmt.setBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    fmt.setCellPadding(6.0);
    fmt.setCellSpacing(0.0);
    fmt.setWidth(QTextLength(QTextLength::PercentageLength, 98));
    fmt.setTopMargin(8.0);
    fmt.setBottomMargin(8.0);
    table->setFormat(fmt);

    // Style de la ligne d'en-tête (ligne 0)
    if (table->rows() > 0) {
        QTextCharFormat headerCellFmt;
        headerCellFmt.setBackground(headerBg);
        QTextCharFormat headerTextFmt;
        headerTextFmt.setFontWeight(QFont::Bold);

        for (int col = 0; col < table->columns(); ++col) {
            QTextTableCell cell = table->cellAt(0, col);
            cell.setFormat(headerCellFmt);
            QTextCursor c = cell.firstCursorPosition();
            c.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
            c.mergeCharFormat(headerTextFmt);
        }
    }
}

void MarkdownEditor::insertTableFromRows(QTextCursor &cursor, const QVector<QStringList> &rows)
{
    if (rows.isEmpty()) return;

    int cols = 0;
    for (const QStringList &r : rows) {
        cols = qMax(cols, r.size());
    }
    if (cols == 0) return;

    QTextTable *table = cursor.insertTable(rows.size(), cols);
    for (int r = 0; r < rows.size(); ++r) {
        for (int c = 0; c < cols; ++c) {
            QString val = (c < rows[r].size()) ? rows[r][c] : QString();
            QTextCursor cellCursor = table->cellAt(r, c).firstCursorPosition();
            cellCursor.insertText(val);
        }
    }

    applyTableStyling(table);

    // Placer le curseur juste après le tableau
    QTextCursor after = table->lastCursorPosition();
    after.movePosition(QTextCursor::NextBlock);
    cursor = after;
}

void MarkdownEditor::insertRealTable(int dataRows, int cols)
{
    if (dataRows <= 0 || cols <= 0) return;

    QVector<QStringList> rows;
    rows.reserve(dataRows + 1);

    QStringList header;
    for (int c = 1; c <= cols; ++c) {
        header << QString("Titre %1").arg(c);
    }
    rows.append(header);

    for (int r = 0; r < dataRows; ++r) {
        QStringList emptyRow;
        for (int c = 0; c < cols; ++c) {
            emptyRow << QString();
        }
        rows.append(emptyRow);
    }

    QTextCursor cursor = textCursor();
    cursor.beginEditBlock();

    if (!cursor.atBlockStart()) {
        cursor.insertBlock();
    }

    QTextTable *table = cursor.insertTable(rows.size(), cols);
    for (int c = 0; c < cols; ++c) {
        QTextCursor cellCursor = table->cellAt(0, c).firstCursorPosition();
        cellCursor.insertText(rows[0][c]);
    }
    applyTableStyling(table);

    cursor.endEditBlock();

    // Placer le curseur dans la première cellule de données (ligne 1, col 0)
    if (table->rows() > 1) {
        setTextCursor(table->cellAt(1, 0).firstCursorPosition());
    }
    setFocus();
}

void MarkdownEditor::setMarkdownContent(const QString &markdown)
{
    clear();

    const QStringList lines = markdown.split('\n');
    QTextCursor cursor(document());
    cursor.beginEditBlock();

    bool inCodeBlock = false;
    QString fenceMarker;
    bool firstBlock = true;

    for (int i = 0; i < lines.size(); ++i) {
        const QString &line = lines[i];
        const QString trimmed = line.trimmed();

        if (!inCodeBlock && (trimmed.startsWith("```") || trimmed.startsWith("~~~"))) {
            inCodeBlock = true;
            fenceMarker = trimmed.left(3);
        } else if (inCodeBlock && trimmed.startsWith(fenceMarker)) {
            inCodeBlock = false;
            fenceMarker.clear();
        }

        // Détection d'un tableau Markdown (hors bloc de code)
        if (!inCodeBlock &&
            i + 1 < lines.size() &&
            isTableRowLine(line) &&
            isTableSeparatorLine(lines[i + 1])) {
            QVector<QStringList> tableRows;
            tableRows.append(splitTableCells(line));
            int j = i + 2;
            while (j < lines.size() && isTableRowLine(lines[j])) {
                tableRows.append(splitTableCells(lines[j]));
                ++j;
            }

            if (!firstBlock) {
                cursor.insertBlock();
            }
            insertTableFromRows(cursor, tableRows);
            firstBlock = false;
            i = j - 1;
            continue;
        }

        if (!firstBlock) {
            cursor.insertBlock();
        }
        cursor.insertText(line);
        firstBlock = false;
    }

    cursor.endEditBlock();
    moveCursor(QTextCursor::Start);
}

QString MarkdownEditor::toMarkdownContent() const
{
    QStringList outLines;
    QSet<QTextTable *> visitedTables;

    QTextBlock block = document()->begin();
    while (block.isValid()) {
        QTextCursor c(block);
        QTextTable *table = c.currentTable();

        if (table) {
            if (!visitedTables.contains(table)) {
                visitedTables.insert(table);
                const int rows = table->rows();
                const int cols = table->columns();

                for (int r = 0; r < rows; ++r) {
                    QString rowStr = "|";
                    for (int col = 0; col < cols; ++col) {
                        QTextTableCell cell = table->cellAt(r, col);
                        QString cellText;
                        QTextBlock cellBlock = cell.firstCursorPosition().block();
                        const QTextBlock lastCellBlock = cell.lastCursorPosition().block();
                        while (cellBlock.isValid()) {
                            if (!cellText.isEmpty()) cellText += " ";
                            cellText += cellBlock.text();
                            if (cellBlock == lastCellBlock) break;
                            cellBlock = cellBlock.next();
                        }
                        cellText.replace('|', "\\|");
                        rowStr += " " + cellText.trimmed() + " |";
                    }
                    outLines.append(rowStr);

                    if (r == 0) {
                        QString sep = "|";
                        for (int col = 0; col < cols; ++col) {
                            sep += "---|";
                        }
                        outLines.append(sep);
                    }
                }
            }
        } else {
            outLines.append(block.text());
        }

        block = block.next();
    }

    return outLines.join('\n');
}

void MarkdownEditor::updateTaskCheckboxes()
{
    const bool isDark = QApplication::palette().color(QPalette::Window).lightness() < 128;
    const QString checkStyle = isDark
        ? QStringLiteral(
              "QPushButton { background-color: #1f242c; border: 2px solid #58a6ff; border-radius: 4px; color: #ffffff; font-weight: bold; font-size: 13px; padding: 0px; }"
              "QPushButton:hover { border-color: #79c0ff; }"
              "QPushButton:checked { background-color: #58a6ff; border-color: #58a6ff; color: #ffffff; }")
        : QStringLiteral(
              "QPushButton { background-color: #ffffff; border: 2px solid #0969da; border-radius: 4px; color: #ffffff; font-weight: bold; font-size: 13px; padding: 0px; }"
              "QPushButton:hover { border-color: #0550ae; }"
              "QPushButton:checked { background-color: #0969da; border-color: #0969da; color: #ffffff; }");

    static const QRegularExpression taskRegex("^(\\s*)([-*+]\\s\\[([ xX])\\])");
    int usedCount = 0;
    const int vpHeight = viewport()->height();

    QTextBlock block = document()->begin();
    while (block.isValid()) {
        const int state = block.userState();
        if (state != 1 && state != 2) {
            const QRegularExpressionMatch match = taskRegex.match(block.text());
            if (match.hasMatch()) {
                QTextCursor startCur(document());
                startCur.setPosition(block.position() + match.capturedStart(2));
                QTextCursor endCur(document());
                endCur.setPosition(block.position() + match.capturedEnd(2));

                const QRect startRect = cursorRect(startCur);
                const QRect endRect = cursorRect(endCur);

                if (startRect.bottom() >= 0 && startRect.top() <= vpHeight) {
                    QPushButton *cb = nullptr;
                    if (usedCount < taskCheckboxes.size()) {
                        cb = taskCheckboxes[usedCount];
                    } else {
                        cb = new QPushButton(viewport());
                        cb->setCheckable(true);
                        cb->setCursor(Qt::PointingHandCursor);
                        cb->setFocusPolicy(Qt::NoFocus);
                        connect(cb, &QPushButton::clicked, this, [this, cb](bool checked) {
                            toggleTaskCheckboxAt(cb->property("blockNumber").toInt(), checked);
                        });
                        taskCheckboxes.append(cb);
                    }

                    const bool isChecked = (match.captured(3).compare("x", Qt::CaseInsensitive) == 0);
                    const int boxSize = qBound(16, startRect.height() - 6, 22);
                    const int spanWidth = qMax(boxSize, endRect.right() - startRect.left());
                    const int x = startRect.left() + (spanWidth - boxSize) / 2;
                    const int y = startRect.top() + (startRect.height() - boxSize) / 2;

                    cb->setProperty("blockNumber", block.blockNumber());
                    cb->setChecked(isChecked);
                    cb->setText(isChecked ? QStringLiteral("✓") : QString());
                    cb->setStyleSheet(checkStyle);
                    cb->setGeometry(x, y, boxSize, boxSize);
                    cb->show();
                    ++usedCount;
                }
            }
        }
        block = block.next();
    }

    for (int i = usedCount; i < taskCheckboxes.size(); ++i) {
        taskCheckboxes[i]->hide();
    }
}

void MarkdownEditor::toggleTaskCheckboxAt(int blockNumber, bool checked)
{
    const QTextBlock block = document()->findBlockByNumber(blockNumber);
    if (!block.isValid()) {
        return;
    }

    static const QRegularExpression taskRegex("^(\\s*[-*+]\\s\\[)([ xX])(\\])");
    const QRegularExpressionMatch match = taskRegex.match(block.text());
    if (!match.hasMatch()) {
        return;
    }

    QTextCursor cursor(document());
    cursor.setPosition(block.position() + match.capturedStart(2));
    cursor.setPosition(block.position() + match.capturedEnd(2), QTextCursor::KeepAnchor);
    cursor.insertText(checked ? QStringLiteral("x") : QStringLiteral(" "));
}

QString MarkdownEditor::getHtmlContent() const
{
    QString normalizedMarkdown = toMarkdownContent();

    // Préserve les retours à la ligne simples dans les paragraphes (hors blocs de code).
    const QStringList lines = normalizedMarkdown.split('\n');
    QStringList adjustedLines;
    adjustedLines.reserve(lines.size());

    bool inCodeBlock = false;
    QString fenceMarker;
    static const QRegularExpression headingNoSpace("^(#{1,6})([^#\\s].*)$");
    static const QRegularExpression underlinePattern("\\+\\+([^\\n]+?)\\+\\+");

    for (int i = 0; i < lines.size(); ++i) {
        QString line = lines[i];
        const QString trimmed = line.trimmed();

        if (!inCodeBlock && (trimmed.startsWith("```") || trimmed.startsWith("~~~"))) {
            inCodeBlock = true;
            fenceMarker = trimmed.left(3);
            adjustedLines.append(line);
            continue;
        }
        if (inCodeBlock) {
            adjustedLines.append(line);
            if (trimmed.startsWith(fenceMarker)) {
                inCodeBlock = false;
                fenceMarker.clear();
            }
            continue;
        }

        // Accepte les titres "#Titre" comme le highlighter, en les normalisant en "# Titre".
        line.replace(headingNoSpace, "\\1 \\2");

        // Convertit la syntaxe custom ++texte++ en HTML souligné.
        line.replace(underlinePattern, "<u>\\1</u>");

        if (i + 1 < lines.size()) {
            const QString nextLine = lines[i + 1];
            if (!trimmed.isEmpty() &&
                !nextLine.trimmed().isEmpty() &&
                !isBlockLine(line) &&
                !isBlockLine(nextLine)) {
                line += "  ";
            }
        }

        adjustedLines.append(line);
    }

    normalizedMarkdown = adjustedLines.join('\n');

    QTextDocument doc;
    doc.setMarkdown(normalizedMarkdown);

    return doc.toHtml();
}
