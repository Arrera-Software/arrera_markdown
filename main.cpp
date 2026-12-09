#include "main_gui/gui_markdown.h"

#include <QApplication>
#include <QFileInfo>
#include <QFileOpenEvent>

namespace {
class FileOpenFilter : public QObject
{
public:
    explicit FileOpenFilter(gui_markdown *window, QObject *parent = nullptr)
        : QObject(parent), m_window(window)
    {}

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::FileOpen) {
            auto *openEvent = static_cast<QFileOpenEvent *>(event);
            if (m_window && !openEvent->file().isEmpty()) {
                m_window->open_document_with_path(openEvent->file());
                m_window->raise();
                m_window->activateWindow();
            }
            return true;
        }
        return QObject::eventFilter(watched, event);
    }

private:
    gui_markdown *m_window;
};
}

int main(int argc, char *argv[])
{
    #ifdef Q_OS_LINUX
        qunsetenv("QT_QPA_PLATFORMTHEME");

        qputenv("QT_QPA_PLATFORMTHEME", "xdgdesktopportal");
    #endif

    QApplication a(argc, argv);
    gui_markdown w;

    #ifdef Q_OS_LINUX
        a.setDesktopFileName("fr.arrera-software.arrera-markdown");
        w.setWindowIcon(QIcon(":/icone/icon_linux.png"));
    #endif

    #ifdef Q_OS_WIN
        w.setWindowIcon(QIcon(":/icone/icon_linux.png"));

    #endif

    #ifdef Q_OS_MACOS
        w.setWindowIcon(QIcon(":/icone/icon_mac.png"));
        a.setApplicationName("Arrera Markdown");
        a.setApplicationVersion("I2026-1.00");
        a.setOrganizationName("Arrera Software");
    #endif

    FileOpenFilter fileOpenFilter(&w);
    a.installEventFilter(&fileOpenFilter);

    w.show();

    for (const QString &arg : a.arguments().mid(1)) {
        if (arg.startsWith('-')) {
            continue;
        }
        const QFileInfo info(arg);
        if (info.isFile() &&
            (arg.endsWith(".amd", Qt::CaseInsensitive) ||
             arg.endsWith(".md", Qt::CaseInsensitive))) {
            w.open_document_with_path(info.absoluteFilePath());
            break;
        }
    }

    return a.exec();
}
