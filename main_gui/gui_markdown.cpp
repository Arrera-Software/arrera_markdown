#include "gui_markdown.h"
#include "ui_gui_markdown.h"


gui_markdown::gui_markdown(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::gui_markdown),setting_conf("arrera_markdown"),create_ui(setting_conf,this),
    orthographe_ui(this),template_manager(setting_conf),table_ui(this),
    export_ui(this),theme(this),update_demon("markdown",VERSION,this),
    link_assistant("arrera_markdown",this)
{
    ui->setupUi(this);

    ui->horizontalLayout_11->setStretch(0, 3); // 75 % éditeur
    ui->horizontalLayout_11->setStretch(1, 1); // 25 % tabs_editor

    file_conf_just_created = setting_conf.getFileCreated();

    if (file_conf_just_created){
        ui->arrera_hub->setCurrentIndex(index_setting);
        ui->save_space->setCurrentIndex(index_setting_space_welcome);
        ui->welcome_arrera_hub->setCurrentIndex(index_welcome_add);
    }

    // Mise en place du theme
    theme.loadThemeFromJson(":/theme/theme/theme_bleu_blanc.json");

    index_main = ui->arrera_hub->indexOf(ui->main);
    index_about = ui->arrera_hub->indexOf(ui->about);
    index_setting = ui->arrera_hub->indexOf(ui->setting);
    index_editor = ui->arrera_hub->indexOf(ui->editor);

    index_setting_space_welcome = ui->save_space->indexOf(ui->welcome_space);
    index_setting_add_space = ui->save_space->indexOf(ui->add_space);
    index_setting_del_space = ui->save_space->indexOf(ui->suppr_space);

    //index_welcome_add = ui->welcome_arrera_hub->indexOf(ui->add_welcome);
    index_welcome_space = ui->welcome_arrera_hub->indexOf(ui->space_welcome);
    index_welcome_template = ui->welcome_arrera_hub->indexOf(ui->template_welcome);

    ui->arrera_hub->setCurrentIndex(index_main);


    //ui->main_quick_widget->rootContext()->setContextProperty("main", this);
    //ui->about_qwidget_setting->rootContext()->setContextProperty("main", this);

    //ui->qwidget_space_welcome->rootContext()->setContextProperty("main", this);
    //ui->qwidget_space_add->rootContext()->setContextProperty("main", this);
    //ui->qwidget_space_del->rootContext()->setContextProperty("main", this);
    //ui->qwidget_setting->rootContext()->setContextProperty("main", this);
    //ui->qwidget_add_welcome->rootContext()->setContextProperty("main", this);

    //ui->qwidget_menu_editor->rootContext()->setContextProperty("main", this);

    //ui->main_quick_widget->setClearColor(Qt::transparent);
    //ui->main_quick_widget->setAttribute(Qt::WA_AlwaysStackOnTop);

    //ui->about_qwidget_setting->setClearColor(Qt::transparent);
    //ui->about_qwidget_setting->setAttribute(Qt::WA_AlwaysStackOnTop);

    //ui->qwidget_space_welcome->setClearColor(Qt::transparent);
    //ui->qwidget_space_welcome->setAttribute(Qt::WA_AlwaysStackOnTop);

    //ui->qwidget_space_add->setClearColor(Qt::transparent);
    //ui->qwidget_space_add->setAttribute(Qt::WA_AlwaysStackOnTop);

    //ui->qwidget_space_del->setClearColor(Qt::transparent);
    //ui->qwidget_space_del->setAttribute(Qt::WA_AlwaysStackOnTop);

    //ui->qwidget_setting->setClearColor(Qt::transparent);
    //ui->qwidget_setting->setAttribute(Qt::WA_AlwaysStackOnTop);

    /*ui->qwidget_add_welcome->setClearColor(Qt::transparent);
    ui->qwidget_add_welcome->setAttribute(Qt::WA_AlwaysStackOnTop);*/

    //ui->qwidget_menu_editor->setClearColor(Qt::transparent);
    //ui->qwidget_menu_editor->setAttribute(Qt::WA_AlwaysStackOnTop);

    /*ui->qwidget_view_template->rootContext()->setContextProperty("osTemplatePath",
                                                                 QUrl::fromLocalFile(
                                                                     template_manager.get_template_folder()));

    ui->qwidget_view_template->setSource(QUrl(QStringLiteral("qrc:/qml/widget/welcome_view_template.qml")));
    ui->qwidget_view_template->setResizeMode(QQuickWidget::SizeRootObjectToView);
    ui->qwidget_view_template->rootContext()->setContextProperty("main", this);*/
    update_list_templates();

    #ifdef Q_OS_MAC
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
    ui->welcome_arrera_hub->setCurrentIndex(index_welcome_add);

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

    // Partie insert table
    connect(&table_ui, &gui_add_table::create_table,
            this, &gui_markdown::on_insert_table);

    // Partie export
    connect(&export_ui, &gui_export::export_document,
            this, &gui_markdown::on_export_document);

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

    // Partie orthographe
    connect(&orthographe_ui,&gui_check_orthographe::new_text,this,[=](QString text){
        ui->view_document->clear();
        ui->view_document->setPlainText(text);
        save_document();
        QMessageBox::information(this,"Arrera Markdown","Texte corrigé");
    });

    // Configuration de la sauvegarde automatique
    auto_save_timer = new QTimer(this);
    auto_save_timer->setSingleShot(true);
    connect(auto_save_timer, &QTimer::timeout, this, [this](){
        save_document();
    });
    connect(ui->view_document, &QPlainTextEdit::textChanged, this, [this](){
        if (!filename.isEmpty()) {
            auto_save_timer->start(2000); // Sauvegarde 2 secondes après la dernière modification
        }
    });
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
        ui->welcome_arrera_hub->setCurrentIndex(index_welcome_add);
    }else{
        ui->welcome_arrera_hub->setCurrentIndex(index_welcome_space);
    }
}

void gui_markdown::on_btn_template_clicked(){
    ui->welcome_arrera_hub->setCurrentIndex(index_welcome_template);
}

void gui_markdown::on_btn_new_clicked(){
    create_ui.setListTemplate(template_manager.get_list_template());
    create_ui.view_normal(true);
    change_page_editor(1);
}

void gui_markdown::on_btn_back_wellcome_setting_clicked(){
    update_list_workspace_welcome();
    ui->arrera_hub->setCurrentIndex(index_main);
}

void gui_markdown::on_btn_about_back_clicked(){
    ui->arrera_hub->setCurrentIndex(index_main);
}

void gui_markdown::on_btn_setting_clicked(){
    ui->arrera_hub->setCurrentIndex(index_setting);
    ui->save_space->setCurrentIndex(index_setting_space_welcome);
    ui->entry_name_space->clear();
    update_label_view_space();
}

void gui_markdown::change_page_editor(int n){
    QString file;

    switch (n){
    case 1:
        file = "qrc:/qml/widget/editor_menu_one.qml";
        break;
    case 2:
        file = "qrc:/qml/widget/editor_menu_two.qml";
        break;
    case 3:
        file = "qrc:/qml/widget/editor_menu_three.qml";
        break;
    default:
        file = "qrc:/qml/widget/editor_menu_one.qml";
        break;
    }

    /*QMetaObject::invokeMethod(ui->qwidget_menu_editor, [=](){
        ui->qwidget_menu_editor->setSource(QUrl(file));
    }, Qt::QueuedConnection);*/
}

void gui_markdown::change_page_setting_space(int n){
    switch (n){
    case 1:
        ui->save_space->setCurrentIndex(index_setting_space_welcome);
        break;
    case 2:
        ui->save_space->setCurrentIndex(index_setting_add_space);
        break;
    case 3:{

        QStringList list_workspace = setting_conf.getSectionKeys("workspace");

        if (list_workspace.isEmpty()){
            QMessageBox::information(this, "Arrera Markdown",
                                     "Il n'y a pas d'espace de travail enregistrer");
            ui->save_space->setCurrentIndex(index_setting_space_welcome);
            break;
        }

        ui->list_del_spac->clear();
        ui->list_del_spac->addItems(list_workspace);
        ui->save_space->setCurrentIndex(index_setting_del_space);
        break;
    }
    default:
        ui->save_space->setCurrentIndex(index_setting_space_welcome);
        break;
    }
}

void gui_markdown::on_btn_add_space_clicked() {
    ui->save_space->setCurrentIndex(index_setting_add_space);
}
void gui_markdown::on_btn_del_space_clicked() {
    QStringList list_workspace = setting_conf.getSectionKeys("workspace");

    if (list_workspace.isEmpty()){
        QMessageBox::information(this, "Arrera Markdown",
                                 "Il n'y a pas d'espace de travail enregistrer");
        ui->save_space->setCurrentIndex(index_setting_space_welcome);
    }

    ui->list_del_spac->clear();
    ui->list_del_spac->addItems(list_workspace);
    ui->save_space->setCurrentIndex(index_setting_del_space);
}

void gui_markdown::on_btn_open_clicked(){
    QString file = QFileDialog::getOpenFileName(
        this,
        tr("Sélectionner un fichier Arrera Markdown"),
        QDir::homePath(),
        tr("Fichiers AMD (*.amd)")
        );

    if (file.isEmpty()){
        QMessageBox::information(this,"Arrera Markdown",
                                 "Aucun fichier selectionner");
        return;
    }

    open_document_with_path(file);
}

void gui_markdown::insert_one_text(QString chars){
    if (!chars.isEmpty()&&chars!=""){
        QPlainTextEdit *edit = ui->view_document;

        QTextCursor cursor = edit->textCursor();

        cursor.insertText(chars);
        edit->setTextCursor(cursor);
    }
}

void gui_markdown::insert_table(){
    table_ui.show();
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

void gui_markdown::export_document(){
    export_ui.show();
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
    ui->arrera_hub->setCurrentIndex(index_about);
}

void gui_markdown::open_web_page(QString p){
    QUrl url(p);
    QDesktopServices::openUrl(url);
}


void gui_markdown::on_btn_editor_close_clicked()
{
    save_document();
    filename = "";
    ui->view_document->clear();
    update_list_workspace_welcome();
    ui->arrera_hub->setCurrentIndex(index_main);
}

void gui_markdown::on_btn_save_clicked() {
    if (save_document()) {
        QMessageBox::information(this,
            "Sauvegarde",
            "Sauvegarder avec succes");
    }else {
        QMessageBox::information(this,
            "Sauvegarde",
            "Probleme durant la sauvegarde");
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

void gui_markdown::on_btn_hide_clicked(){}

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

void gui_markdown::on_btn_insert_code_clicked() {
    insert_one_text("`");
}

void gui_markdown::on_btn_insert_ligne_clicked() {

    insert_one_text("\n---");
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
                              "Imposible d'ajouter un espace de travail sans nom");
        change_page_editor(1);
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
                              "Aucun dossier selectionner");
        change_page_setting_space(1);
        return;
    }

    if (setting_conf.setValeur("workspace",name,dir)){
        QMessageBox::information(this, "Arrera Markdown",
                                 "L'espace "+name+" a bien ete ajouter");
        change_page_setting_space(1);
        update_label_view_space();
        return;
    }else{
        QMessageBox::critical(this,"Arrera Markdown",
                              "L'espace n'a pas pu etre rajouter");
        change_page_setting_space(1);
        return;
    }
}

void gui_markdown::on_btn_cancel_add_space_clicked() {
    ui->save_space->setCurrentIndex(index_setting_space_welcome);
}

void gui_markdown::on_btn_cancel_space_del_clicked() {
    ui->save_space->setCurrentIndex(index_setting_space_welcome);
}

void gui_markdown::update_label_view_space(){
    QStringList space = setting_conf.getSectionKeys("workspace");

    if (space.isEmpty()){
        ui->label_setting_liste_space->setText("Pas d'espace de travail enregister");
        return;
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

}

void gui_markdown::update_tree_welcome(){
    QString directory = setting_conf.getValeur("workspace",
                                               ui->list_view_workspace_welcome->currentText());

    if (directory.isEmpty()){
        QMessageBox::critical(this,"Arrera Markdown","Erreur");
    }else {
        model->setRootPath(directory);
        model->setNameFilters(QStringList() << "*.amd");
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
                              "Une erreur c'est produite");
        return;
    }

    if (setting_conf.supprValeur("workspace",valeur)){
        QMessageBox::information(this, "Arrera Markdown",
                                 "L'espace "+valeur+" a bien ete supprimer");
    }else{
        QMessageBox::critical(this,"Arrera Markdown",
                              "Imposible de supprimer l'espace");
    }

    ui->save_space->setCurrentIndex(index_setting_space_welcome);

    update_label_view_space();
}


bool gui_markdown::save_document(){
    if (filename.isEmpty()) return false;

    QString view_content;

    QSaveFile file(filename);

    if (file.open(QIODevice::WriteOnly | QIODevice::Text)){
        QTextStream out(&file);

        view_content = ui->view_document->toPlainText();

        out << view_content ;

        file.commit();
        return true;
    }else return false;
}

void gui_markdown::set_filename(QString f){
    filename = f;
}

void gui_markdown::close_document(){
    save_document();
    filename = "";
    ui->view_document->clear();
}

void gui_markdown::open_document_with_path(QString file){
    QFile file_open(file);

    if (!file_open.exists()){
        QMessageBox::information(this,"Arrera Markdown",
                                 "Le fichier existe pas");
        return;
    }

    if (file_open.open(QIODevice::ReadOnly | QIODevice::Text)){
        set_filename(file);
        QTextStream in(&file_open);

        QString content = in.readAll();

        ui->view_document->clear();

        ui->view_document->setPlainText(content);

        ui->arrera_hub->setCurrentIndex(index_editor);

        file_open.close();

        return;
    }else {
        QMessageBox::information(this,"Arrera Markdown",
                                 "Une erreur c'est produite");
        file_open.close();
        return;
    }
}


bool gui_markdown::create_markdown_document(QString templates){
    QFile file(filename);

    if (file.exists()) {
        QMessageBox::information(this,"Arrera Markdown","Le fichier existe deja");
        return false;
    }else{
        if (templates.isEmpty()){
            if (file.open(QIODevice::WriteOnly)) {
                file.close();
                ui->view_document->clear();
                ui->arrera_hub->setCurrentIndex(index_editor);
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

                ui->view_document->clear();

                ui->view_document->setPlainText(content);

                save_document();

                ui->arrera_hub->setCurrentIndex(index_editor);

                template_file.close();

                return true;

            }else{
                QMessageBox::information(this,"Arrera Markdown",
                                         "Une erreur c'est produite a l'ouverture du fichier de template");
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
        QString tableMarkdown = "\n";

        tableMarkdown += "|";
        for (int col = 1; col <= c; ++col) {
            tableMarkdown += QString(" Titre %1 |").arg(col);
        }
        tableMarkdown += "\n";

        tableMarkdown += "|";
        for (int col = 0; col < c; ++col) {
            tableMarkdown += "---|";
        }
        tableMarkdown += "\n";

        for (int row = 0; row < l; ++row) {
            tableMarkdown += "|";
            for (int col = 0; col < c; ++col) {
                tableMarkdown += "       |";
            }
            tableMarkdown += "\n";
        }
        tableMarkdown += "\n";

        insert_one_text(tableMarkdown);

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

        QString content = ui->view_document->toPlainText();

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

void gui_markdown::gestion_message_assistant(QString message){
    QString data = message.trimmed();
    if (data.contains("text")){
        QString new_text = data.replace("text","").trimmed();
        if (orthographe_ui.insert_text(new_text)){
            orthographe_ui.show();
        }
    }
}

void gui_markdown::correction_text(){
    QString text = ui->view_document->toPlainText();
    QString text_to_assistant = "corection "+text;
    if (link_assistant.sendMessage(text_to_assistant)){
        QMessageBox::information(this,"Arrera Markdown","Correction en cours");
    }
}


void gui_markdown::update_list_templates()
{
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
        iconLabel->setPixmap(QPixmap(":/icone_gui/template_dark.png")
                                 .scaled(42, 42, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        iconLabel->setAlignment(Qt::AlignCenter);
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
    QPlainTextEdit *edit = ui->view_document;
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
    QPlainTextEdit *edit = ui->view_document;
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