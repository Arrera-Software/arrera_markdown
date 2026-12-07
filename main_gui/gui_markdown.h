#ifndef GUI_MARKDOWN_H
#define GUI_MARKDOWN_H

#include <QMainWindow>
#include <QPixmap>
#include <QQmlContext>
#include <QDesktopServices>
#include <QUrl>
#include <QMessageBox>
#include <QMenu>
#include <QAction>
#include <QFileSystemModel>
#include <QPrinter>
#include <QTimer>
#include <QTextBrowser>
#include <QPrintDialog>
#include <QPdfWriter>
#include <QFileDialog>
#include <QSaveFile>
#include "main_gui/gui_create.h"
#include "main_gui/gui_add_table.h"
#include "main_gui/gui_export.h"
#include "main_gui/gui_check_orthographe.h"
#include "librairy/manage_template.h"
#include "librairy/csocketclient.h"
#include <arrera_qt/arrera_theme.h>
#include "updater/ctigerdemon.h"
#include <arrera_qt/aframe.h>
#include <arrera_qt/apushbutton.h>
#include <arrera_qt/alabel.h>

#define VERSION "dev"

/*
#include <iostream>
using namespace std;
 */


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

    Q_INVOKABLE void open_web_page(QString p);


    Q_INVOKABLE void change_page_editor(int n);
    Q_INVOKABLE void change_page_setting_space(int n);


    Q_INVOKABLE void insert_one_text(QString chars);
    Q_INVOKABLE void insert_table();

    Q_INVOKABLE void print_document();
    Q_INVOKABLE void export_document();

    Q_INVOKABLE void action_clicked_template(QString file);

    // Fontion des parametre

    // Methode pour la gestion de fichier
    void set_filename(QString f);
    bool create_markdown_document(QString templates=nullptr);

    // Methode de la correction
    Q_INVOKABLE void correction_text();
public slots:
    void on_btn_new_clicked();
    void on_btn_open_clicked();
    void on_btn_space_clicked();
    void on_btn_template_clicked();
    void on_btn_setting_clicked();
    void on_btn_back_wellcome_setting_clicked();
    void on_btn_setting_reset_template_clicked();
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
    void on_btn_hide_clicked();

    void on_btn_apply_title_clicked();
    void on_btn_bold_clicked();
    void on_btn_italique_clicked();
    void on_btn_underline_clicked();

    void on_btn_insert_tableau_clicked();
    void on_btn_insert_code_clicked();
    void on_btn_insert_ligne_clicked();

    void on_btn_export_md_clicked();
    void on_btn_export_print_clicked();


    void close();

private slots:
    void on_tf_btn_icon_clicked();



    void update_list_templates();

private:
    Ui::gui_markdown *ui;
    // Objet setting
    CSetting setting_conf;
    Arrera_Theme theme;
    // Interface
    gui_create create_ui;
    gui_add_table table_ui;
    gui_export export_ui;
    gui_check_orthographe orthographe_ui;
    // Mise a  jour
    CTigerDemon update_demon;
    // Objet de gestion
    QFileSystemModel *model;
    manage_template template_manager;
    // Socket
    CArreraClient link_assistant;
    // Attribut
    bool file_conf_just_created;
    int index_main,index_about,index_setting,index_editor;
    int index_setting_space_welcome,index_setting_add_space,index_setting_del_space;
    int index_welcome_add,index_welcome_space,index_welcome_template;
    QString filename;
    QTimer *auto_save_timer;
private :// Methode
    void update_label_view_space();
    void update_list_workspace_welcome();
    void update_tree_welcome();
    bool copy_template();
    QString get_template_folder();
    // Gestion de fichier
    bool save_document();
    void close_document();
    void open_document_with_path(QString file);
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
};
#endif // GUI_MARKDOWN_H
