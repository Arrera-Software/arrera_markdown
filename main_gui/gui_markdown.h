#ifndef GUI_MARKDOWN_H
#define GUI_MARKDOWN_H

#include <QList>
#include <QMainWindow>
#include <QString>
#include <QShortcut>
#include <QKeySequence>
#include <arrera_qt/arrera_theme.h>
#include "librairy/csetting.h"
#include "librairy/csocketclient.h"
#include "librairy/manage_template.h"
#include "main_gui/gui_create.h"
#include "updater/ctigerdemon.h"

class QAction;
class QDragEnterEvent;
class QDropEvent;
class QFileSystemModel;
class QLabel;
class QMenu;
class QModelIndex;
class QPoint;
class QTimer;

#define VERSION "dev"
#define DOC_SITE "https://arrera-software.fr/"
#define WEB_SITE "https://arrera-software.fr/"
#define CODE_SOURCE "https://github.com/Arrera-Software/arrera_markdown"

QT_BEGIN_NAMESPACE
namespace Ui {
class gui_markdown;
}
QT_END_NAMESPACE

class gui_markdown : public QMainWindow
{
    Q_OBJECT

public:
    gui_markdown(QWidget *parent = nullptr);
    ~gui_markdown();

    void open_web_page(QString p);

    void change_page_setting_space(int n);


    void insert_one_text(QString chars);

    void print_document();

    void action_clicked_template(QString file);

    // Methode pour la gestion de fichier
    void set_filename(QString f);
    bool create_markdown_document(QString templates = QString());

    void open_document_with_path(QString file);

private slots:
    void on_btn_new_clicked();
    void on_btn_open_clicked();
    void on_btn_space_clicked();
    void on_btn_template_clicked();
    void on_btn_setting_clicked();
    void on_btn_back_wellcome_setting_clicked();
    void on_btn_setting_reset_template_clicked();
    void on_btn_valide_setting_define_main_space_clicked();
    void on_btn_add_space_clicked();
    void on_btn_del_space_clicked();
    void on_btn_add_space_validate_clicked();
    void on_btn_cancel_add_space_clicked();
    void on_btn_del_space_validate_clicked();
    void on_btn_cancel_space_del_clicked();
    void on_btn_about_update_clicked();
    void on_btn_about_doc_clicked();
    void on_btn_about_source_clicked();
    void on_btn_about_back_clicked();

    void on_btn_editor_close_clicked();
    void on_btn_save_clicked();
    void on_btn_undo_clicked();
    void on_btn_redo_clicked();
    void on_btn_hide_top_clicked();
    void on_btn_hide_tab_clicked();

    void on_btn_apply_title_clicked();
    void on_btn_bold_clicked();
    void on_btn_italique_clicked();
    void on_btn_underline_clicked();

    void on_btn_insert_tableau_clicked();
    void on_btn_insert_code_clicked();
    void on_btn_insert_ligne_clicked();

    void on_btn_export_md_clicked();
    void on_btn_export_print_clicked();

    void on_btn_launch_correction_clicked();
    void on_btn_cancel_correction_clicked();

    void on_btn_insert_intenet_link_clicked();
    void on_btn_insert_liste_puce_clicked();
    void on_btn_insert_case_cocher_clicked();
    void on_btn_insert_liste_num_clicked();
    void on_btn_insert_citation_clicked();


    void close();

private slots:
    void on_tf_btn_icon_clicked();



    void update_list_templates();

protected:
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dropEvent(QDropEvent *event) override;

private:
    Ui::gui_markdown *ui;
    // Objet setting
    CSetting setting_conf;
    Arrera_Theme theme;
    bool status_top,status_tab;
    // Interface
    gui_create create_ui;
    // Mise a  jour
    CTigerDemon update_demon;
    // Objet de gestion
    QFileSystemModel *model;
    manage_template template_manager;
    // Socket
    CArreraClient link_assistant;
    // Attribut
    bool file_conf_just_created;
    QString filename;
    QTimer *auto_save_timer;
    QList<QLabel*> template_icon_labels;
private :// Methode
    void update_label_view_space();
    void update_list_workspace_welcome();
    void update_tree_welcome();
    // Gestion de fichier
    bool save_document();
    // Gestion du tree view
    void open_file_with_tree_view(const QModelIndex &index);
    void tree_view_context_menu(const QPoint &pos);
    // Insertion de carractere
    void on_insert_table(int l,int c);
    void on_export_document(QString type);
    // Socket
    void gestion_message_assistant(QString message);
    // Gestion texte
    void apply_inline_format(const QString &marker);
    void apply_title(const QString &prefix);
    void reset_editor_ui();
    QString current_icon_prefix() const;
    void update_theme_icons(Qt::ColorScheme scheme);
#ifdef Q_OS_MACOS
    QMenu *m_macEditMenu = nullptr;
    QMenu *m_macFormatMenu = nullptr;
    QMenu *m_macInsertMenu = nullptr;
    QMenu *m_macViewMenu = nullptr;
    QAction *m_actAbout = nullptr;
    QAction *m_actPrefs = nullptr;
    QAction *m_actNew = nullptr;
    QAction *m_actOpen = nullptr;
    QAction *m_actSave = nullptr;
    QAction *m_actExportMd = nullptr;
    QAction *m_actPrint = nullptr;
    QAction *m_actCloseDoc = nullptr;

    void setupMacMenuBar();
    void updateMacMenuBar();
#endif
#ifndef Q_OS_MACOS
    QShortcut *m_scNew = nullptr;
    QShortcut *m_scOpen = nullptr;
    QShortcut *m_scPrefs = nullptr;
    QShortcut *m_scSave = nullptr;
    QShortcut *m_scExportMd = nullptr;
    QShortcut *m_scPrint = nullptr;
    QShortcut *m_scCloseDoc = nullptr;
    QShortcut *m_scBold = nullptr;
    QShortcut *m_scItalic = nullptr;
    QShortcut *m_scUnderline = nullptr;

    void setupShortcuts();
    void updateShortcuts();
#endif

};
#endif // GUI_MARKDOWN_H
