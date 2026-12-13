#include "gui_markdown.h"
#include "ui_gui_markdown.h"

#include <QAction>
#include <QDesktopServices>
#include <QDialog>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QFileSystemModel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QMimeData>
#include <QPdfWriter>
#include <QPixmap>
#include <QPrintDialog>
#include <QPrinter>
#include <QSaveFile>
#include <QTextBrowser>
#include <QTimer>
#include <QUrl>


gui_markdown::gui_markdown(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::gui_markdown),setting_conf("arrera_markdown"),create_ui(setting_conf,this),
    template_manager(setting_conf),
    theme(this),update_demon("markdown",VERSION,this),
    link_assistant("arrera_markdown",this)
{
    ui->setupUi(this);

    setAcceptDrops(true);
    ui->view_document->setAcceptDrops(false);
    ui->view_correction->setReadOnly(true);
    reset_editor_ui();

    #ifndef Q_OS_MACOS
        setupShortcuts();
        connect(ui->arrera_hub, &QStackedWidget::currentChanged,
                this, &gui_markdown::updateShortcuts);
        updateShortcuts();
    #endif


    ui->horizontalLayout_11->setStretch(0, 3); // 75 % éditeur
    ui->horizontalLayout_11->setStretch(1, 1); // 25 % tabs_editor

    file_conf_just_created = setting_conf.getFileCreated();

    if (file_conf_just_created){
        ui->arrera_hub->setCurrentWidget(ui->setting);
        ui->save_space->setCurrentWidget(ui->welcome_space);
        ui->welcome_arrera_hub->setCurrentWidget(ui->template_welcome);
    } else {
        ui->arrera_hub->setCurrentWidget(ui->main);
    }

    update_list_templates();

    connect(&theme, &Arrera_Theme::colorSchemeChanged,
            this, &gui_markdown::update_theme_icons);
    update_theme_icons(theme.activeColorScheme());

    #ifdef Q_OS_MACOS
    QPixmap icon(":/icone/icon_mac.png");
    ui->tf_btn_icon->setIcon(icon.scaled(50, 50, Qt::KeepAspectRatio,
                                        Qt::SmoothTransformation));
    ui->about_label_icon->setPixmap(icon.scaled(
        QSize(200,200),
        Qt::KeepAspectRatio, Qt::SmoothTransformation));
    #endif
    #ifdef Q_OS_LINUX
    QPixmap icon(":/icone/icon_linux.png");
    ui->about_label_icon->setPixmap(icon.scaled(
        QSize(200,200),
        Qt::KeepAspectRatio, Qt::SmoothTransformation));
    #endif

    update_list_workspace_welcome();
    if (setting_conf.getSectionKeys("workspace").isEmpty()){
        ui->welcome_arrera_hub->setCurrentWidget(ui->template_welcome);
    } else {
        ui->welcome_arrera_hub->setCurrentWidget(ui->space_welcome);
    }

    model = new QFileSystemModel(this);

    update_tree_welcome();

    connect(ui->list_view_workspace_welcome,&QComboBox::currentIndexChanged,this,[this]{
        update_tree_welcome();
    });

    connect(&create_ui,&gui_create::s_create,this, [this](QString path,QString templates){
        set_filename(path);
        create_markdown_document(templates);
    });

    // Partie gestion du tree view

    ui->tree_view_file_space->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->tree_view_file_space, &QTreeView::doubleClicked,
            this, &gui_markdown::open_file_with_tree_view);
    connect(ui->tree_view_file_space, &QTreeView::customContextMenuRequested,
            this, &gui_markdown::tree_view_context_menu);

    // Connect de la partie update
    ui->about_label_version->setText(update_demon.get_version());

    connect(&update_demon, &CTigerDemon::updateResult, this, [=](bool hasUpdate, QString newVersion){
        if (hasUpdate) {
            ui->about_label_update->setVisible(true);
            ui->about_label_update->setText("La version " +newVersion+ " est disponible");
            QMessageBox::information(this,"Arrera Markdown","Une mise à jour d'Arrera Markdown est disponible");
        }else {
            ui->about_label_update->setVisible(false);
        }
    });

    connect(&update_demon, &CTigerDemon::updateError, this, [=](int errorCode){
        if (errorCode == -1){
            ui->about_label_update->setVisible(true);
            ui->about_label_update->setText("Impossible de vérifier les mises à jour, une erreur réseau s'est produite");
        }else if (errorCode == -2){
            ui->about_label_update->setVisible(true);
            ui->about_label_update->setText("Impossible de vérifier les mises à jour");
        }else{
            ui->about_label_update->setVisible(false);
        }
    });

    on_btn_about_update_clicked();

    link_assistant.connectToServeur("ws://localhost:6780");

    connect(&link_assistant, &CArreraClient::messageReceived, this,
            &gui_markdown::gestion_message_assistant);

    // Configuration de la sauvegarde automatique
    auto_save_timer = new QTimer(this);
    auto_save_timer->setSingleShot(true);
    connect(auto_save_timer, &QTimer::timeout, this, [this](){
        save_document();
    });
    connect(ui->view_document, &QTextEdit::textChanged, this, [this](){
        if (!filename.isEmpty()) {
            auto_save_timer->start(2000); // Sauvegarde 2 secondes après la dernière modification
        }
    });

    connect(&theme, &Arrera_Theme::colorSchemeChanged,
            this, &gui_markdown::update_theme_icons);
    update_theme_icons(theme.activeColorScheme());

    #ifdef Q_OS_MACOS
    setupMacMenuBar();
    connect(ui->arrera_hub, &QStackedWidget::currentChanged,
            this, &gui_markdown::updateMacMenuBar);
    updateMacMenuBar();
    #endif
}

gui_markdown::~gui_markdown()
{
    delete ui;
}

void gui_markdown::close(){
    save_document();
    QMainWindow::close();
}

void gui_markdown::on_btn_space_clicked(){
    QStringList w =  setting_conf.getSectionKeys("workspace");

    update_list_workspace_welcome();

    if (w.isEmpty()){
        ui->welcome_arrera_hub->setCurrentWidget(ui->template_welcome);
    }else{
        ui->welcome_arrera_hub->setCurrentWidget(ui->space_welcome);
    }
}

void gui_markdown::on_btn_template_clicked(){
    ui->welcome_arrera_hub->setCurrentWidget(ui->template_welcome);
}

void gui_markdown::on_btn_new_clicked(){
    create_ui.setListTemplate(template_manager.get_list_template());
    create_ui.view_normal(true);
}

void gui_markdown::on_btn_back_wellcome_setting_clicked(){
    update_list_workspace_welcome();
    ui->arrera_hub->setCurrentWidget(ui->main);
}

void gui_markdown::on_btn_about_back_clicked(){
    ui->arrera_hub->setCurrentWidget(ui->main);
}

void gui_markdown::on_btn_setting_clicked(){
    ui->arrera_hub->setCurrentWidget(ui->setting);
    ui->save_space->setCurrentWidget(ui->welcome_space);
    ui->entry_name_space->clear();
    update_label_view_space();
}

void gui_markdown::change_page_setting_space(int n){
    switch (n){
    case 1:
        ui->save_space->setCurrentWidget(ui->welcome_space);
        break;
    case 2:
        ui->save_space->setCurrentWidget(ui->add_space);
        break;
    case 3:{

        QStringList list_workspace = setting_conf.getSectionKeys("workspace");

        if (list_workspace.isEmpty()){
            QMessageBox::information(this, "Arrera Markdown",
                                     "Il n'y a pas d'espace de travail enregistré");
            ui->save_space->setCurrentWidget(ui->welcome_space);
            break;
        }

        ui->list_del_spac->clear();
        ui->list_del_spac->addItems(list_workspace);
        ui->save_space->setCurrentWidget(ui->suppr_space);
        break;
    }
    default:
        ui->save_space->setCurrentWidget(ui->welcome_space);
        break;
    }
}

void gui_markdown::on_btn_add_space_clicked() {
    ui->save_space->setCurrentWidget(ui->add_space);
}
void gui_markdown::on_btn_del_space_clicked() {
    QStringList list_workspace = setting_conf.getSectionKeys("workspace");

    if (list_workspace.isEmpty()){
        QMessageBox::information(this, "Arrera Markdown",
                                 "Il n'y a pas d'espace de travail enregistré");
        ui->save_space->setCurrentWidget(ui->welcome_space);
    }

    ui->list_del_spac->clear();
    ui->list_del_spac->addItems(list_workspace);
    ui->save_space->setCurrentWidget(ui->suppr_space);
}

void gui_markdown::on_btn_open_clicked(){
    QString file = QFileDialog::getOpenFileName(
        this,
        tr("Sélectionner un fichier Arrera Markdown"),
        QDir::homePath(),
        tr("Documents Markdown (*.amd *.md);;Fichiers AMD (*.amd);;Fichiers Markdown (*.md)")
        );

    if (file.isEmpty()){
        QMessageBox::information(this,"Arrera Markdown",
                                 "Aucun fichier sélectionné");
        return;
    }

    open_document_with_path(file);
}

void gui_markdown::insert_one_text(QString chars){
    if (!chars.isEmpty()&&chars!=""){
        QTextEdit *edit = ui->view_document;

        QTextCursor cursor = edit->textCursor();

        cursor.insertText(chars);
        edit->setTextCursor(cursor);
    }
}

void gui_markdown::print_document(){
    QString content = ui->view_document->getHtmlContent();

    QTextBrowser *browser = new QTextBrowser();
    browser->setHtml(content);
    QPrinter printer(QPrinter::HighResolution);
    QPrintDialog printDialog(&printer);

    if (printDialog.exec() == QDialog::Rejected) {
        delete browser;
        return;
    }

    browser->print(&printer);
    delete browser;
}

void gui_markdown::action_clicked_template(QString file){
    create_ui.view_with_template(true,file);
}

void gui_markdown::on_btn_setting_reset_template_clicked(){
    if (template_manager.reset_template()){
        update_list_templates();
        QMessageBox::information(this,
                                 "Arrera Markdown",
                                 "Les templates ont bien été remis à zéro");
    }
    else QMessageBox::critical(this,
                              "Arrera Markdown",
                              "Une erreur s'est produite lors du reset des templates");
}

void gui_markdown::on_btn_valide_setting_define_main_space_clicked() {
    QString space = ui->list_space_setting->currentText();

    QStringList spaces = setting_conf.getSectionKeys("workspace");

    if (spaces.contains(space)) {
        if (setting_conf.setValeur("main_workspace","workspace",space)) {
            QMessageBox::information(this,"Espace de travail",""
                                                              "Espace de travail principal enregistré");
        }
    }

}

void gui_markdown::on_btn_about_update_clicked(){
    update_demon.checkUpdate();
}

void gui_markdown::on_btn_about_doc_clicked() {
    open_web_page(DOC_SITE);
}
void gui_markdown::on_btn_about_source_clicked() {
    open_web_page(CODE_SOURCE);
}


void gui_markdown::on_tf_btn_icon_clicked()
{
    ui->arrera_hub->setCurrentWidget(ui->about);
}

void gui_markdown::open_web_page(QString p){
    QUrl url(p);
    QDesktopServices::openUrl(url);
}


void gui_markdown::on_btn_editor_close_clicked()
{
    auto_save_timer->stop();
    save_document();
    filename = "";
    ui->view_document->clear();
    reset_editor_ui();
    update_list_workspace_welcome();
    ui->arrera_hub->setCurrentWidget(ui->main);
}

void gui_markdown::on_btn_save_clicked() {
    if (save_document()) {
        QMessageBox::information(this,
            "Sauvegarde",
            "Sauvegardé avec succès");
    }else {
        QMessageBox::information(this,
            "Sauvegarde",
            "Problème durant la sauvegarde");
    }
}

void gui_markdown::on_btn_undo_clicked()
{
    ui->view_document->undo();
    ui->view_document->setFocus();
}

void gui_markdown::on_btn_redo_clicked()
{
    ui->view_document->redo();
    ui->view_document->setFocus();
}

void gui_markdown::on_btn_hide_top_clicked() {
    if (status_top) {
        ui->TOP_FRAME_EDITOR->hide();
        status_top = false;
    }else {
        ui->TOP_FRAME_EDITOR->show();
        status_top = true;
    }
    ui->btn_hide_top->setIcon(QIcon(current_icon_prefix() + (status_top ? "top.png" : "down.png")));
}

void gui_markdown::on_btn_hide_tab_clicked() {
    if (status_tab) {
        ui->tabs_editor->setVisible(false);
        status_tab = false;
        ui->btn_hide_tab->setIcon(QIcon(current_icon_prefix() + "right.png"));
    }else {
        ui->tabs_editor->setVisible(true);
        ui->btn_hide_tab->setIcon(QIcon(current_icon_prefix() + "left.png"));
        status_tab = true;
    }
}

void  gui_markdown::on_btn_apply_title_clicked() {
    switch (ui->l_type_title->currentIndex()) {
        case 0: // "Titre H1"
            apply_title("# ");
            break;
        case 1: // "Titre H2"
            apply_title("## ");
            break;
        case 2: // "Titre H3"
            apply_title("### ");
            break;
        case 3: // "Titre H4"
            apply_title("#### ");
            break;
        case 4: // "Titre H5"
            apply_title("##### ");
            break;
        case 5: // "Titre H6"
            apply_title("###### ");
            break;
        default:
            break;
    }

    ui->l_type_title->setCurrentIndex(0);
}

void  gui_markdown::on_btn_bold_clicked() {
    apply_inline_format("**");
}
void  gui_markdown::on_btn_italique_clicked() {
    apply_inline_format("_");
}
void  gui_markdown::on_btn_underline_clicked() {
    apply_inline_format("++");
}

void gui_markdown::on_btn_insert_tableau_clicked() {
    int ligne = ui->spin_nb_ligne->value();
    int colone = ui->spin_nb_colone->value();

    on_insert_table(ligne,colone);

    ui->spin_nb_ligne->setValue(1);
    ui->spin_nb_colone->setValue(1);
}

void gui_markdown::on_btn_insert_intenet_link_clicked() {
    QString name = ui->e_internet_name->text();
    QString link = ui->e_internet_link->text();

    ui->e_internet_name->clear();
    ui->e_internet_link->clear();

    if (name.isEmpty() || link.isEmpty()) {
        return;
    }

    insert_one_text("["+name+"]("+link+")\n");
}

void gui_markdown::on_btn_insert_liste_puce_clicked() {
    insert_one_text("- Liste\n- Liste\n");
}

void gui_markdown::on_btn_insert_case_cocher_clicked() {
    insert_one_text("- [ ] Case\n- [ ] Case\n");
}

void gui_markdown::on_btn_insert_liste_num_clicked() {
    insert_one_text("1. Liste\n2. Liste\n");
}

void gui_markdown::on_btn_insert_citation_clicked() {
    insert_one_text("> Citation\n");
}

void gui_markdown::on_btn_insert_code_clicked() {
    if (ui->view_document->textCursor().atBlockStart()) {
        insert_one_text("```\n\n```\n");
    } else {
        insert_one_text("\n```\n\n```\n");
    }
}

void gui_markdown::on_btn_insert_ligne_clicked() {
    insert_one_text("\n\n---\n");
}

void gui_markdown::on_btn_export_md_clicked() {
    on_export_document("md");
}

void gui_markdown::on_btn_export_print_clicked() {
    print_document();
}

void gui_markdown::on_btn_add_space_validate_clicked(){
    QString name = ui->entry_name_space->text();
    ui->entry_name_space->clear();

    if (name.isEmpty()){
        QMessageBox::critical(this,"Arrera Markdown",
                              "Impossible d'ajouter un espace de travail sans nom");
        change_page_setting_space(1);
        return;
    }

    QString dir = QFileDialog::getExistingDirectory(
        this,
        tr("Espace de travail"),
        QDir::homePath(),
        QFileDialog::ShowDirsOnly
        );

    if (dir.isEmpty()){
        QMessageBox::critical(this,"Arrera Markdown",
                              "Aucun dossier sélectionné");
        change_page_setting_space(1);
        return;
    }

    if (setting_conf.setValeur("workspace",name,dir)){
        QMessageBox::information(this, "Arrera Markdown",
                                 "L'espace "+name+" a bien été ajouté");
        change_page_setting_space(1);
        update_label_view_space();
        return;
    }else{
        QMessageBox::critical(this,"Arrera Markdown",
                              "L'espace n'a pas pu être ajouté");
        change_page_setting_space(1);
        return;
    }
}

void gui_markdown::on_btn_cancel_add_space_clicked() {
    ui->save_space->setCurrentWidget(ui->welcome_space);
}

void gui_markdown::on_btn_cancel_space_del_clicked() {
    ui->save_space->setCurrentWidget(ui->welcome_space);
}

void gui_markdown::update_label_view_space(){
    QStringList space = setting_conf.getSectionKeys("workspace");

    if (space.isEmpty()){
        ui->label_setting_liste_space->setText("Pas d'espace de travail enregistré");
        ui->f_main_workspace->hide();
        return;
    }

    ui->f_main_workspace->show();
    ui->list_space_setting->clear();
    ui->list_space_setting->addItems(space);

    QString mainSpace = setting_conf.getValeur("main_workspace", "workspace");
    if (mainSpace != "error" && space.contains(mainSpace)) {
        ui->list_space_setting->setCurrentText(mainSpace);
    }


    QString name_space,directory_space,text_space;

    for (int i = 0; i < space.size(); ++i){
        name_space = space[i];
        directory_space = setting_conf.getValeur("workspace",name_space);
        text_space = text_space+"- "+name_space+" : "+directory_space+"\n";
    }



    ui->label_setting_liste_space->setText(text_space);
}

void gui_markdown::update_list_workspace_welcome(){
    QStringList list_workspace = setting_conf.getSectionKeys("workspace");

    if (list_workspace.isEmpty()){
        return;
    }

    ui->list_view_workspace_welcome->clear();
    ui->list_view_workspace_welcome->addItems(list_workspace);

    QString mainSpace = setting_conf.getValeur("main_workspace", "workspace");
    if (mainSpace != "error" && list_workspace.contains(mainSpace)) {
        ui->list_view_workspace_welcome->setCurrentText(mainSpace);
    }
}

void gui_markdown::update_tree_welcome(){
    QString directory = setting_conf.getValeur("workspace",
                                               ui->list_view_workspace_welcome->currentText());

    if (directory.isEmpty()){
        QMessageBox::critical(this,"Arrera Markdown","Erreur");
    }else {
        model->setRootPath(directory);
        model->setNameFilters(QStringList() << "*.amd" << "*.md");
        model->setNameFilterDisables(false);
        model->setFilter(QDir::Files | QDir::AllDirs | QDir::NoDotAndDotDot);

        ui->tree_view_file_space->setModel(model);
        ui->tree_view_file_space->setRootIndex(model->index(directory));
        ui->tree_view_file_space->hideColumn(1);
        ui->tree_view_file_space->hideColumn(2);
        ui->tree_view_file_space->hideColumn(3);
    }
}

void gui_markdown::on_btn_del_space_validate_clicked(){
    QString valeur = ui->list_del_spac->currentText();

    if (valeur.isEmpty()){
        QMessageBox::critical(this,"Arrera Markdown",
                              "Une erreur s'est produite");
        return;
    }

    if (setting_conf.supprValeur("workspace",valeur)){
        if (valeur == setting_conf.getValeur("main_workspace", "workspace")) {
            setting_conf.supprValeur("main_workspace", "workspace");
        }
        QMessageBox::information(this, "Arrera Markdown",
                                 "L'espace "+valeur+" a bien été supprimé");
    }else{
        QMessageBox::critical(this,"Arrera Markdown",
                              "Impossible de supprimer l'espace");
    }

    ui->save_space->setCurrentWidget(ui->welcome_space);

    update_label_view_space();
}


bool gui_markdown::save_document(){
    if (filename.isEmpty()) return false;

    QString view_content;

    QSaveFile file(filename);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);

        view_content = ui->view_document->toMarkdownContent();

        out << view_content ;

        file.commit();
        return true;
    }else return false;
}

void gui_markdown::set_filename(QString f){
    filename = f;
}

void gui_markdown::open_document_with_path(QString file){
    if (!file.endsWith(".amd", Qt::CaseInsensitive) &&
        !file.endsWith(".md", Qt::CaseInsensitive)) {
        QMessageBox::information(this, "Arrera Markdown",
                                 "Format de fichier non pris en charge (seuls .amd et .md sont supportés)");
        return;
    }

    QFile file_open(file);

    if (!file_open.exists()){
        QMessageBox::information(this,"Arrera Markdown",
                                 "Le fichier n'existe pas");
        return;
    }

    if (!filename.isEmpty() && filename != file) {
        save_document();
    }

    if (file_open.open(QIODevice::ReadOnly | QIODevice::Text)){
        set_filename(file);
        QTextStream in(&file_open);

        QString content = in.readAll();

        auto_save_timer->stop();
        ui->view_document->clear();

        ui->view_document->setMarkdownContent(content);

        reset_editor_ui();
        ui->arrera_hub->setCurrentWidget(ui->editor);

        file_open.close();

        return;
    }else {
        QMessageBox::information(this,"Arrera Markdown",
                                 "Une erreur s'est produite");
        file_open.close();
        return;
    }
}

void gui_markdown::dragEnterEvent(QDragEnterEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        for (const QUrl &url : event->mimeData()->urls()) {
            if (url.isLocalFile()) {
                const QString path = url.toLocalFile();
                if (path.endsWith(".amd", Qt::CaseInsensitive) ||
                    path.endsWith(".md", Qt::CaseInsensitive)) {
                    event->acceptProposedAction();
                    return;
                }
            }
        }
    }
    QMainWindow::dragEnterEvent(event);
}

void gui_markdown::dropEvent(QDropEvent *event)
{
    if (event->mimeData()->hasUrls()) {
        for (const QUrl &url : event->mimeData()->urls()) {
            if (url.isLocalFile()) {
                const QString path = url.toLocalFile();
                if (path.endsWith(".amd", Qt::CaseInsensitive) ||
                    path.endsWith(".md", Qt::CaseInsensitive)) {
                    open_document_with_path(path);
                    event->acceptProposedAction();
                    return;
                }
            }
        }
    }
    QMainWindow::dropEvent(event);
}


bool gui_markdown::create_markdown_document(QString templates){
    QFile file(filename);

    if (file.exists()) {
        QMessageBox::information(this,"Arrera Markdown","Le fichier existe déjà");
        return false;
    }else{
        if (templates.isEmpty()){
            if (file.open(QIODevice::WriteOnly)) {
                file.close();
                auto_save_timer->stop();
                ui->view_document->clear();
                reset_editor_ui();
                ui->arrera_hub->setCurrentWidget(ui->editor);
                return true;
            }else{
                return false;
            }
        }else{
            QString template_path = template_manager.get_template_folder()+"/"+templates;

            QFile template_file(template_path);

            if (!template_file.exists()){
                QMessageBox::information(this,"Arrera Markdown","Le template n'existe pas");
                return false;
            }

            if (template_file.open(QIODevice::ReadOnly | QIODevice::Text)){
                QTextStream in(&template_file);

                QString content = in.readAll();

                auto_save_timer->stop();
                ui->view_document->clear();

                ui->view_document->setMarkdownContent(content);

                save_document();

                reset_editor_ui();
                ui->arrera_hub->setCurrentWidget(ui->editor);

                template_file.close();

                return true;

            }else{
                QMessageBox::information(this,"Arrera Markdown",
                                         "Une erreur s'est produite à l'ouverture du fichier de template");
                return false;
            }
        }
    }
}

void gui_markdown::open_file_with_tree_view(const QModelIndex &index)
{
    QFileSystemModel *model = qobject_cast<QFileSystemModel*>(ui->tree_view_file_space->model());

    QString path = model->filePath(index);
    QFileInfo info(path);

    if(info.isFile())
    {
        open_document_with_path(path);
    }
}

void gui_markdown::tree_view_context_menu(const QPoint &pos)
{
    QModelIndex index = ui->tree_view_file_space->indexAt(pos);

    if(!index.isValid())
        return;

    QMenu menu;

    //QAction *renameAction = menu.addAction("Renommer");
    QAction *deleteAction = menu.addAction("Supprimer");
    QAction *add_action = menu.addAction("Ajouter");

    QAction *selectedAction =
        menu.exec(ui->tree_view_file_space->viewport()->mapToGlobal(pos));

    model->setReadOnly(false);

    if(selectedAction == deleteAction)
    {
        QFileSystemModel *model =
            qobject_cast<QFileSystemModel*>(ui->tree_view_file_space->model());

        model->remove(index);
    }else if (selectedAction == add_action){
        on_btn_new_clicked();
    }

    model->setReadOnly(true);
}

void gui_markdown::on_insert_table(int l, int c){
    if (l != 0 && c != 0){
        ui->view_document->insertRealTable(l, c);
    } else {
        QMessageBox::critical(this, "Arrera Markdown", "Impossible de faire le tableau demandé.");
    }
}

void gui_markdown::on_export_document(QString type){
    // Type :
    // - pdf
    // - md (Markdown)

    if (type == "pdf"){
        QString content = ui->view_document->getHtmlContent();

        QString fileName = QFileDialog::getSaveFileName(
            this,
            "Enregistrer en PDF",
            QDir::homePath() + "/document.pdf", // nom par défaut
            "Fichiers PDF (*.pdf)"
            );

        if (fileName.isEmpty()) return;

        if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) {
            fileName += ".pdf";
        }

        QTextDocument doc;
        doc.setHtml(content);

        QPrinter printer(QPrinter::HighResolution);
        printer.setOutputFormat(QPrinter::PdfFormat);
        printer.setOutputFileName(fileName);

        doc.print(&printer);

    }else if (type =="md"){
        QString fileName = QFileDialog::getSaveFileName(
            this,
            "Enregistrer en Markdown",
            QDir::homePath() + "/document.md", // nom par défaut
            "Fichiers MD (*.md)"
            );

        if (fileName.isEmpty()) return;

        if (!fileName.endsWith(".md", Qt::CaseInsensitive)) {
            fileName += ".md";
        }

        QString content = ui->view_document->toMarkdownContent();

        QFile file(fileName);

        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qDebug() << "Erreur ouverture fichier";
            return;
        }

        QTextStream out(&file);
        out << content;

        file.close();
    }
}

void gui_markdown::gestion_message_assistant(QString message) {
    QString data = message.trimmed();
    if (data.isEmpty() || data == "Message Received") {
        return;
    }

    if (data.startsWith("openfile ")) {
        QString path = data.mid(QStringLiteral("openfile ").length()).trimmed();
        if (!path.isEmpty()) {
            open_document_with_path(path);
            raise();
            activateWindow();
        }
    } else if (data.startsWith("text ")) {
        QString new_text = data.mid(QStringLiteral("text ").length()).trimmed();
        if (!new_text.isEmpty()) {
            ui->view_correction->setPlainText(new_text);
            ui->btn_launch_correction->setText("Appliquer la correction");
            ui->btn_cancel_correction->setVisible(true);
        }
    }
}

void gui_markdown::on_btn_launch_correction_clicked() {
    

    if (ui->view_correction->toPlainText().isEmpty()) {
        QString text = ui->view_document->toMarkdownContent().trimmed();
        if (text.isEmpty()) {
            QMessageBox::information(this, "Arrera Markdown", "Le document est vide.");
            return;
        }
        if (link_assistant.sendMessage("corection " + text)) {
            QMessageBox::information(this, "Arrera Markdown", "Correction en cours");
        } else {
            QMessageBox::warning(this, "Arrera Markdown", "Assistant non connecté.");
        }
        return;
    }

    QString text = ui->view_correction->toPlainText();
    ui->view_document->setMarkdownContent(text);
    save_document();
    on_btn_cancel_correction_clicked();
    QMessageBox::information(this,"Arrera Markdown","Texte corrigé");
}

void gui_markdown::on_btn_cancel_correction_clicked() {
    ui->view_correction->setReadOnly(false);
    ui->view_correction->clear();
    ui->view_correction->setReadOnly(true);
    ui->btn_launch_correction->setText("Lancer la correction");
    ui->btn_cancel_correction->setVisible(false);
}

void gui_markdown::update_list_templates()
{
    template_icon_labels.clear();
    // 1. Vider la grille avant de la remplir (utile lors d'un reset)
    while (QLayoutItem *item = ui->grid_templates->takeAt(0)) {
        if (QWidget *w = item->widget()) {
            w->deleteLater();
        }
        delete item;
    }
    // 2. Générer une carte automatiquement pour chaque template trouvé
    const QStringList templates = template_manager.get_list_template();
    const int colonnes = 3;
    for (int i = 0; i < templates.size(); ++i) {
        QString cleanName = templates[i];
        cleanName.remove(".amd");
        auto *card = new AFrame(ui->scrollAreaWidgetContents);
        card->setCardStyle(AFrame::CardStyle::Filled);
        card->setMinimumSize(180, 170);
        auto *layout = new QVBoxLayout(card);
        layout->setAlignment(Qt::AlignCenter);
        layout->setSpacing(10);
        auto *iconLabel = new QLabel(card);
        iconLabel->setPixmap(QPixmap(current_icon_prefix() + "template.png")
                                 .scaled(42, 42, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        iconLabel->setAlignment(Qt::AlignCenter);
        template_icon_labels.append(iconLabel);
        auto *titleLabel = new ALabel(cleanName, card);
        titleLabel->setAlignment(Qt::AlignCenter);
        titleLabel->setWordWrap(true);
        auto *btnOpen = new APushButton("Utiliser", card);
        btnOpen->setVariant(APushButton::Variant::Primary);
        connect(btnOpen, &APushButton::clicked, this, [this, cleanName]() {
            action_clicked_template(cleanName);
        });
        layout->addWidget(iconLabel);
        layout->addWidget(titleLabel);
        layout->addWidget(btnOpen);
        ui->grid_templates->addWidget(card, i / colonnes, i % colonnes);
    }
}

void gui_markdown::apply_inline_format(const QString &marker)
{
    QTextEdit *edit = ui->view_document;
    QTextCursor cursor = edit->textCursor();
    cursor.beginEditBlock();

    if (cursor.hasSelection()) {
        QString selected = cursor.selectedText();
        const int mLen = marker.length();

        // Toggle : retire les balises si elles entourent déjà la sélection
        if (selected.length() >= mLen * 2 &&
            selected.startsWith(marker) &&
            selected.endsWith(marker)) {
            QString unwrapped = selected.mid(mLen, selected.length() - mLen * 2);
            int start = cursor.selectionStart();
            cursor.insertText(unwrapped);
            cursor.setPosition(start);
            cursor.setPosition(start + unwrapped.length(), QTextCursor::KeepAnchor);
            } else {
                int start = cursor.selectionStart();
                cursor.insertText(marker + selected + marker);
                // Garde le texte sélectionné avec ses balises
                cursor.setPosition(start);
                cursor.setPosition(start + selected.length() + mLen * 2, QTextCursor::KeepAnchor);
            }
    } else {
        cursor.insertText(marker + marker);
        cursor.movePosition(QTextCursor::Left, QTextCursor::MoveAnchor, marker.length());
    }

    cursor.endEditBlock();
    edit->setTextCursor(cursor);
    edit->setFocus();
}

void gui_markdown::apply_title(const QString &prefix)
{
    QTextEdit *edit = ui->view_document;
    QTextCursor cursor = edit->textCursor();
    QTextBlock block = cursor.block();
    QString line = block.text();

    // Détecte un titre existant en début de ligne (ex: "# ", "##", "### ")
    static const QRegularExpression titleRegex("^(#{1,6}\\s*)");
    QRegularExpressionMatch match = titleRegex.match(line);

    cursor.beginEditBlock();
    cursor.setPosition(block.position());

    if (match.hasMatch()) {
        QString existing = match.captured(1);
        cursor.movePosition(QTextCursor::Right, QTextCursor::KeepAnchor, existing.length());
        if (existing.trimmed() == prefix.trimmed()) {
            cursor.removeSelectedText(); // Toggle : enlève le titre
        } else {
            cursor.insertText(prefix);   // Remplace par le nouveau niveau
        }
    } else {
        cursor.insertText(prefix);
    }

    cursor.endEditBlock();
    edit->setFocus();
}

void gui_markdown::reset_editor_ui()
{
    on_btn_cancel_correction_clicked();
    ui->TOP_FRAME_EDITOR->setVisible(true);
    ui->tabs_editor->setVisible(true);
    status_top = true;
    status_tab = true;
    ui->btn_hide_top->setIcon(QIcon(current_icon_prefix() + "top.png"));
    ui->btn_hide_tab->setIcon(QIcon(current_icon_prefix() + "left.png"));
    ui->tabs_editor->setCurrentIndex(0);
    ui->l_type_title->setCurrentIndex(0);
    ui->spin_nb_colone->setValue(1);
    ui->spin_nb_ligne->setValue(1);
}

QString gui_markdown::current_icon_prefix() const
{
    return (theme.activeColorScheme() == Qt::ColorScheme::Dark)
        ? QStringLiteral(":/icone_light/")
        : QStringLiteral(":/icone_dark/");
}

void gui_markdown::update_theme_icons(Qt::ColorScheme scheme)
{
    const QString prefix = (scheme == Qt::ColorScheme::Dark)
        ? QStringLiteral(":/icone_light/")
        : QStringLiteral(":/icone_dark/");

    ui->btn_new->setIcon(QIcon(prefix + "add.png"));
    ui->btn_open->setIcon(QIcon(prefix + "open.png"));
    ui->btn_space->setIcon(QIcon(prefix + "space.png"));
    ui->btn_template->setIcon(QIcon(prefix + "template.png"));
    ui->btn_setting->setIcon(QIcon(prefix + "settings.png"));

    ui->btn_editor_close->setIcon(QIcon(prefix + "close.png"));
    ui->btn_save->setIcon(QIcon(prefix + "save.png"));
    ui->btn_undo->setIcon(QIcon(prefix + "undo.png"));
    ui->btn_redo->setIcon(QIcon(prefix + "redo.png"));
    ui->btn_hide_top->setIcon(QIcon(prefix + (status_top ? "top.png" : "down.png")));
    ui->btn_hide_tab->setIcon(QIcon(prefix + (status_tab ? "left.png" : "right.png")));

    ui->btn_bold->setIcon(QIcon(prefix + "gras.png"));
    ui->btn_italique->setIcon(QIcon(prefix + "italic.png"));
    ui->btn_underline->setIcon(QIcon(prefix + "souligner.png"));

    ui->btn_insert_code->setIcon(QIcon(prefix + "code.png"));
    ui->btn_insert_ligne->setIcon(QIcon(prefix + "ligne.png"));
    ui->btn_insert_tableau->setIcon(QIcon(prefix + "tableau.png"));
    ui->btn_insert_liste_puce->setIcon(QIcon(prefix + "list_puce.png"));
    ui->btn_insert_case_cocher->setIcon(QIcon(prefix + "case.png"));
    ui->btn_insert_liste_num->setIcon(QIcon(prefix + "list_num.png"));
    ui->btn_insert_citation->setIcon(QIcon(prefix + "citation.png"));
    ui->btn_insert_intenet_link->setIcon(QIcon(prefix + "link.png"));
    ui->btn_launch_correction->setIcon(QIcon(prefix + "correction.png"));
    ui->btn_export_md->setIcon(QIcon(prefix + "export_markdown.png"));
    ui->btn_export_print->setIcon(QIcon(prefix + "print.png"));

    const QPixmap templateIcon = QPixmap(prefix + "template.png")
        .scaled(42, 42, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    for (QLabel *label : template_icon_labels) {
        if (label) {
            label->setPixmap(templateIcon);
        }
    }
}

#ifndef Q_OS_MACOS
void gui_markdown::setupShortcuts()
{
    // Hors éditeur
    m_scNew   = new QShortcut(QKeySequence::New, this, this, &gui_markdown::on_btn_new_clicked);
    m_scOpen  = new QShortcut(QKeySequence::Open, this, this, &gui_markdown::on_btn_open_clicked);
    m_scPrefs = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_Comma), this, this, &gui_markdown::on_btn_setting_clicked);

    // Dans l'éditeur
    m_scSave      = new QShortcut(QKeySequence::Save, this, this, &gui_markdown::on_btn_save_clicked);
    m_scExportMd  = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_E), this, this, &gui_markdown::on_btn_export_md_clicked);
    m_scPrint     = new QShortcut(QKeySequence::Print, this, this, &gui_markdown::on_btn_export_print_clicked);
    m_scCloseDoc  = new QShortcut(QKeySequence(Qt::CTRL | Qt::Key_W), this, this, &gui_markdown::on_btn_editor_close_clicked);

    m_scBold      = new QShortcut(QKeySequence::Bold, this, this, &gui_markdown::on_btn_bold_clicked);
    m_scItalic    = new QShortcut(QKeySequence::Italic, this, this, &gui_markdown::on_btn_italique_clicked);
    m_scUnderline = new QShortcut(QKeySequence::Underline, this, this, &gui_markdown::on_btn_underline_clicked);
}

void gui_markdown::updateShortcuts()
{
    const bool inEditor = (ui->arrera_hub->currentWidget() == ui->editor);

    m_scNew->setEnabled(!inEditor);
    m_scOpen->setEnabled(!inEditor);
    m_scPrefs->setEnabled(!inEditor);

    m_scSave->setEnabled(inEditor);
    m_scExportMd->setEnabled(inEditor);
    m_scPrint->setEnabled(inEditor);
    m_scCloseDoc->setEnabled(inEditor);
    m_scBold->setEnabled(inEditor);
    m_scItalic->setEnabled(inEditor);
    m_scUnderline->setEnabled(inEditor);
}
#endif

#ifdef Q_OS_MACOS
void gui_markdown::setupMacMenuBar()
{
    QMenuBar *bar = menuBar();

    // Menu Application (déplacé automatiquement sous le menu Arrera Markdown par macOS)
    QMenu *appMenu = bar->addMenu(tr("Arrera Markdown"));
    m_actAbout = appMenu->addAction(tr("À propos d'Arrera Markdown"), this, [this]() {
        ui->arrera_hub->setCurrentWidget(ui->about);
    });
    m_actAbout->setMenuRole(QAction::AboutRole);

    m_actPrefs = appMenu->addAction(tr("Paramètres…"), QKeySequence::Preferences,
                                    this, &gui_markdown::on_btn_setting_clicked);
    m_actPrefs->setMenuRole(QAction::PreferencesRole);

    // Menu Fichier (Créer/Ouvrir hors éditeur ; Enregistrer/Exporter/Imprimer/Fermer dans l'éditeur)
    QMenu *fileMenu = bar->addMenu(tr("Fichier"));

    fileMenu->addAction(tr("Nouvelle fenêtre"),
                    QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_N),
                    this, []() {
    auto *newWin = new gui_markdown();
    newWin->setAttribute(Qt::WA_DeleteOnClose);
    newWin->show();
    });

    m_actNew = fileMenu->addAction(tr("Créer…"), QKeySequence::New,
                                   this, &gui_markdown::on_btn_new_clicked);
    m_actOpen = fileMenu->addAction(tr("Ouvrir…"), QKeySequence::Open,
                                    this, &gui_markdown::on_btn_open_clicked);
    m_actSave = fileMenu->addAction(tr("Enregistrer"), QKeySequence::Save,
                                    this, &gui_markdown::on_btn_save_clicked);
    m_actExportMd = fileMenu->addAction(tr("Exporter en Markdown…"),
                                    QKeySequence(Qt::CTRL | Qt::Key_E),
                                    this, &gui_markdown::on_btn_export_md_clicked);
    m_actPrint = fileMenu->addAction(tr("Imprimer / PDF…"), QKeySequence::Print,
                                     this, &gui_markdown::on_btn_export_print_clicked);
    m_actCloseDoc = fileMenu->addAction(tr("Fermer le document"), QKeySequence::Close,
                                        this, &gui_markdown::on_btn_editor_close_clicked);

    // Menus réservés à l'éditeur
    m_macEditMenu = bar->addMenu(tr("Édition"));
    m_macEditMenu->addAction(tr("Annuler"), QKeySequence::Undo,
                             this, &gui_markdown::on_btn_undo_clicked);
    m_macEditMenu->addAction(tr("Rétablir"), QKeySequence::Redo,
                             this, &gui_markdown::on_btn_redo_clicked);
    m_macEditMenu->addSeparator();
    m_macEditMenu->addAction(tr("Couper"), QKeySequence::Cut,
                             ui->view_document, &QTextEdit::cut);
    m_macEditMenu->addAction(tr("Copier"), QKeySequence::Copy,
                             ui->view_document, &QTextEdit::copy);
    m_macEditMenu->addAction(tr("Coller"), QKeySequence::Paste,
                             ui->view_document, &QTextEdit::paste);
    m_macEditMenu->addSeparator();
    m_macEditMenu->addAction(tr("Tout sélectionner"), QKeySequence::SelectAll,
                             ui->view_document, &QTextEdit::selectAll);

    m_macFormatMenu = bar->addMenu(tr("Format"));
    m_macFormatMenu->addAction(tr("Gras"), QKeySequence::Bold,
                               this, &gui_markdown::on_btn_bold_clicked);
    m_macFormatMenu->addAction(tr("Italique"), QKeySequence::Italic,
                               this, &gui_markdown::on_btn_italique_clicked);
    m_macFormatMenu->addAction(tr("Souligné"), QKeySequence::Underline,
                               this, &gui_markdown::on_btn_underline_clicked);

    m_macInsertMenu = bar->addMenu(tr("Insérer"));
    m_macInsertMenu->addAction(tr("Tableau…"), this, [this]() {
        ui->tabs_editor->setVisible(true);
        status_tab = true;
        ui->tabs_editor->setCurrentIndex(2);
    });
    m_macInsertMenu->addAction(tr("Lien internet…"), this, [this]() {
        ui->tabs_editor->setVisible(true);
        status_tab = true;
        ui->tabs_editor->setCurrentWidget(ui->insert_link);
        ui->e_internet_link->setFocus();
    });
    m_macInsertMenu->addSeparator();
    m_macInsertMenu->addAction(tr("Liste à puces"),
                               this, &gui_markdown::on_btn_insert_liste_puce_clicked);
    m_macInsertMenu->addAction(tr("Liste numérotée"),
                               this, &gui_markdown::on_btn_insert_liste_num_clicked);
    m_macInsertMenu->addAction(tr("Case à cocher"),
                               this, &gui_markdown::on_btn_insert_case_cocher_clicked);
    m_macInsertMenu->addAction(tr("Citation"),
                               this, &gui_markdown::on_btn_insert_citation_clicked);
    m_macInsertMenu->addAction(tr("Bloc de code"),
                               this, &gui_markdown::on_btn_insert_code_clicked);
    m_macInsertMenu->addAction(tr("Ligne horizontale"),
                               this, &gui_markdown::on_btn_insert_ligne_clicked);

    m_macViewMenu = bar->addMenu(tr("Affichage"));
    m_macViewMenu->addAction(tr("Afficher / Masquer la barre supérieure"),
                             this, &gui_markdown::on_btn_hide_top_clicked);
    m_macViewMenu->addAction(tr("Afficher / Masquer le panneau d'outils"),
                             this, &gui_markdown::on_btn_hide_tab_clicked);
}

void gui_markdown::updateMacMenuBar()
{
    const bool inEditor = (ui->arrera_hub->currentWidget() == ui->editor);

    m_actAbout->setVisible(!inEditor);
    m_actPrefs->setVisible(!inEditor);
    m_actNew->setVisible(!inEditor);
    m_actOpen->setVisible(!inEditor);

    m_actSave->setVisible(inEditor);
    m_actExportMd->setVisible(inEditor);
    m_actPrint->setVisible(inEditor);
    m_actCloseDoc->setVisible(inEditor);

    m_macEditMenu->menuAction()->setVisible(inEditor);
    m_macFormatMenu->menuAction()->setVisible(inEditor);
    m_macInsertMenu->menuAction()->setVisible(inEditor);
    m_macViewMenu->menuAction()->setVisible(inEditor);
}
#endif