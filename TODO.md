# TODO — Arrera Markdown v2027

Roadmap structurée par chantier pour la version 2027.

---

## 1. Supprimer QML et migrer vers de vrais Widgets Qt

Il ne reste plus qu'un seul `QQuickWidget` (`qwidget_menu_editor` dans la barre d'outils de l'éditeur).

- [x] **Remplacer les `QQuickWidget` d'accueil et de navigation** dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) :
  - [x] `main_quick_widget` (`welcome_gui.qml`) → barre latérale avec `APushButton` (`btn_new`, `btn_open`, `btn_space`, `btn_template`, `btn_setting`)
  - [x] `qwidget_add_welcome` (`welcome_add.qml`) → supprimé / remplacé par les actions directes de l'accueil
  - [x] `qwidget_view_template` (`welcome_view_template.qml`) → `AScrollArea` (`templace_scroll_area`) + `QGridLayout` (`grid_templates`) alimenté par `update_list_templates()` et [`librairy/manage_template.h`](librairy/manage_template.h)
- [x] **Remplacer les `QQuickWidget` des paramètres et À propos** :
  - [x] `qwidget_setting` (`setting_center_page.qml`) → boutons natifs (`on_btn_setting_reset_template_clicked`, `on_btn_back_wellcome_setting_clicked`)
  - [x] `qwidget_space_welcome` (`welcome_space_setting.qml`), `qwidget_space_add` (`add_space_setting.qml`), `qwidget_space_del` (`del_space_setting.qml`) → boutons natifs
  - [x] `about_qwidget_setting` (`about_btn.qml`) → boutons natifs (`on_btn_about_update_clicked`, `on_btn_about_doc_clicked`, `on_btn_about_source_clicked`, `on_btn_about_back_clicked`)
- [ ] **Remplacer la barre d'outils de l'éditeur** (`qwidget_menu_editor` + `editor_menu_one/two/three.qml`) :
  - [ ] Remplacer le chargement dynamique via `change_page_editor(int n)` par un `QStackedWidget` (ou une `QToolBar` / ruban de `QWidget` paginé) avec boutons natifs
- [ ] **Nettoyer le code C++ et les fichiers de build** :
  - [ ] Supprimer `rootContext()->setContextProperty(...)`, `setClearColor(Qt::transparent)`, `WA_AlwaysStackOnTop` (y compris les lignes commentées) et les `Q_INVOKABLE` devenus inutiles dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp)
  - [ ] Retirer `QQmlApplicationEngine` et `QQuickStyle::setStyle("Material")` dans [`main.cpp`](main.cpp)
  - [ ] Retirer les modules `Qml`, `Quick`, `QuickControls2`, `QuickWidgets`, `qt_add_qml_module` et remplacer `qt_generate_deploy_qml_app_script` par `qt_generate_deploy_app_script` dans [`CMakeLists.txt`](CMakeLists.txt)
  - [ ] Supprimer le préfixe `/qml` dans [`asset/resource.qrc`](asset/resource.qrc) et le dossier `asset/widget/`

---

## 2. Revoir la taille de la fenêtre

Actuellement, [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) avait une taille initiale verticale de `800 x 901`.

- [x] **Définir une taille par défaut adaptée** (`950 x 620`, avec réduction des contraintes minimales comme `about_label_icon` à `200 x 200`)
- [ ] **Vérifier le redimensionnement responsive** des layouts (accueil, explorateur de fichiers, éditeur, paramètres) sans éléments tronqués ni espaces vides excessifs
- [ ] **Sauvegarder et restaurer la géométrie de la fenêtre** (`saveGeometry()` / `restoreGeometry()`, état maximisé) via [`librairy/csetting.h`](librairy/csetting.h) à l'ouverture et à la fermeture

---

## 3. Mettre en place un espace « main » (principal / par défaut)

Actuellement, [`librairy/csetting.cpp`](librairy/csetting.cpp) stocke les espaces sous `[workspace]` sans notion d'espace principal, et `update_tree_welcome()` affiche simplement le premier de la liste.

- [ ] **Ajouter la notion d'espace principal dans [`librairy/csetting.h`](librairy/csetting.h)** (ex. clé `main_workspace` ou méthodes `getMainWorkspace()` / `setMainWorkspace()`)
- [ ] **Créer / proposer un espace `main` par défaut au premier lancement** (lorsque `file_conf_just_created` est `true`, ou s'il n'existe aucun workspace configuré)
  - Note : corriger au passage l'ordre d'initialisation dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) où `index_setting`, `index_setting_space_welcome` et `index_welcome_add` sont utilisés avant d'être assignés
- [ ] **Interface de sélection / modification de l'espace principal** :
  - [ ] Permettre de définir quel espace est l'espace principal dans les paramètres (`setting`) et le mettre en évidence dans la liste des espaces
  - [ ] Gérer le cas de suppression de l'espace principal dans `del_workspace()` (réassigner ou réinitialiser proprement)
- [ ] **Pré-sélectionner automatiquement l'espace principal** au démarrage dans `update_list_workspace_welcome()` et comme destination par défaut dans [`main_gui/gui_create.cpp`](main_gui/gui_create.cpp)

---

## 4. Revoir l'affichage du Markdown (notamment les zones de code)

Actuellement, [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) ne gère que le code inline (`` `...` ``) et applique un `transparentFormat` avec `fontPointSize(1)` sur les balises, sans gestion des blocs multi-lignes.

- [ ] **Implémenter les blocs de code multi-lignes (` ``` ` et `~~~`)** dans `MarkdownHighlighter::highlightBlock` :
  - [ ] Utiliser `previousBlockState()` / `setCurrentBlockState()` pour colorer toutes les lignes entre les délimiteurs ouvrant et fermant
  - [ ] Appliquer une police monospace, une couleur de texte dédiée et un fond distinct (ex. via `QTextBlockFormat` ou `ExtraSelection` dans [`editor/markdowneditor.cpp`](editor/markdowneditor.cpp) pour que le fond s'étende sur toute la largeur du bloc)
  - [ ] Améliorer aussi le style du code inline (`` `...` ``) pour une meilleure lisibilité en thème clair et sombre
- [ ] **Compléter et corriger les autres règles Markdown** dans [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) :
  - [ ] Finaliser et activer `linkFormat` (`[texte](url)`) et `imageFormat` (`![alt](url)`) déjà déclarés mais non ajoutés à `rules`
  - [ ] Ajouter le rendu des citations (`> ...`) et des cases à cocher (`- [ ]` / `- [x]`)
  - [ ] Éviter que les règles Markdown classiques (titres `#`, gras `**`, italique `_`) ne s'appliquent à l'intérieur d'un bloc de code
  - [ ] Adapter les couleurs du highlighter au thème actif (`Arrera_Theme` via `Arrera_qt`) pour la compatibilité mode sombre / mode clair
- [ ] **Vérifier le rendu HTML/PDF** dans `MarkdownEditor::getHtmlContent()` pour s'assurer que les zones de code exportées/imprimées ont un style propre (`<pre><code>`)

---

## 5. Rendre les fichiers `.md` ouvrables et créables comme les `.amd`

Actuellement, l'extension `.amd` est codée en dur dans l'ouverture, l'arbre des workspaces et la création.

- [ ] **Ouverture de fichiers** dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) (`open_document_btn_welcome()`) :
  - [ ] Modifier le filtre de `QFileDialog::getOpenFileName` pour accepter `*.amd` et `*.md` (ex. `"Documents Markdown (*.amd *.md);;Fichiers AMD (*.amd);;Fichiers Markdown (*.md)"`)
- [ ] **Explorateur d'espace de travail** (`update_tree_welcome()`) :
  - [ ] Remplacer `model->setNameFilters(QStringList() << "*.amd")` par `QStringList() << "*.amd" << "*.md"`
- [ ] **Création de fichiers** dans [`main_gui/gui_create.ui`](main_gui/gui_create.ui) et [`main_gui/gui_create.cpp`](main_gui/gui_create.cpp) :
  - [ ] Ajouter un sélecteur de format (`.amd` / `.md`) dans la boîte de dialogue de création (mode normal et mode template), ou respecter l'extension si l'utilisateur saisit `.md` / `.amd`
  - [ ] Permettre l'utilisation des templates (`.amd`) lors de la création d'un fichier `.md`
- [ ] **Sauvegarde et export** :
  - [ ] S'assurer que l'auto-save et `save_document()` conservent l'extension d'origine (`.md` ou `.amd`)

---

## 6. Permettre à l'application d'ouvrir les fichiers directement

Permettre d'ouvrir un fichier `.amd` ou `.md` depuis le système (ligne de commande, double-clic dans Finder / Explorateur, glisser-déposer).

- [ ] **Ouverture via arguments de ligne de commande** :
  - [ ] Exposer `open_document_with_path(const QString &file)` en méthode publique dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h)
  - [ ] Lire les arguments passés à l'application dans [`main.cpp`](main.cpp) et ouvrir le fichier valide directement dans l'éditeur au démarrage
- [ ] **Support macOS (`QFileOpenEvent`)** :
  - [ ] Sur macOS, le double-clic dans le Finder ou le dépôt sur l'icône du Dock passe par `QEvent::FileOpen` (et non `argv`). Sous-classer `QApplication` (ou installer un `eventFilter`) pour intercepter `QFileOpenEvent` et ouvrir le fichier même si l'app est déjà lancée
- [ ] **Association de fichiers côté OS** :
  - [ ] **macOS** : ajouter un fichier `Info.plist` personnalisé (`MACOSX_BUNDLE_INFO_PLIST` dans [`CMakeLists.txt`](CMakeLists.txt)) déclarant `CFBundleDocumentTypes` (et `UTExportedTypeDeclarations` pour `.amd`) pour `.amd` et `.md`
  - [ ] **Windows / Linux** : prévoir la configuration `.desktop` (`MimeType`) / clés registre installeur pour `.amd` et `.md`
- [ ] **Glisser-déposer (Drag & Drop)** :
  - [ ] Activer `setAcceptDrops(true)` sur la fenêtre principale et implémenter `dragEnterEvent` / `dropEvent` pour ouvrir les fichiers `.amd` / `.md` déposés sur l'application
- [ ] **Gestion des conflits / document déjà ouvert** :
  - [ ] Sauvegarder proprement le document en cours (ou demander confirmation si besoin) avant d'ouvrir le nouveau fichier reçu

---

## 7. Passer à la bibliothèque ArreraQT

Remplacer les widgets et utilitaires Arrera copiés localement par le dépôt officiel [Arrera_qt](https://github.com/Arrera-Librairy/Arrera_qt).

- [x] **Intégrer `Arrera_qt` dans le projet** :
  - [x] Ajouter `Arrera_qt` via `add_subdirectory` (`../Arrera_qt` si présent) ou `FetchContent` (`v1.0.1`) dans [`CMakeLists.txt`](CMakeLists.txt)
  - [x] Lier la cible `Arrera::Qt` à `arrera_markdown`
- [ ] **Migrer les composants locaux vers `Arrera_qt`** :
  - [x] Widgets UI : `APushButton`, `RoundedFrame` → `AFrame`, `Arrera_Theme` (suppression de `custom_widget/`, déplacement de `MarkdownEditor` / `MarkdownHighlighter` dans `editor/`)
  - [ ] Modules utilitaires (si applicables dans `Arrera_qt`) : [`librairy/csetting.h`](librairy/csetting.h), [`librairy/csocketclient.h`](librairy/csocketclient.h)
  - [x] Mettre à jour les `<header>` dans les fichiers `.ui` ([`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui), [`main_gui/gui_create.ui`](main_gui/gui_create.ui), [`main_gui/gui_export.ui`](main_gui/gui_export.ui), [`main_gui/gui_add_table.ui`](main_gui/gui_add_table.ui), [`main_gui/gui_check_orthographe.ui`](main_gui/gui_check_orthographe.ui)) et les `#include` C++
- [ ] **Vérifier la compatibilité** :
  - [x] Adapter les appels et vérifier la compilation complète via CMake
  - [ ] Vérifier le rendu visuel des thèmes / boutons / frames après migration
- [ ] **Nouveaux widgets custom à créer dans `Arrera_qt`** :
  - [ ] Créer un widget custom pour `QTabWidget` (ex. `ATabWidget`) pour remplacer `tabs_editor` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui)
  - [ ] Créer un widget custom pour `QSpinBox` (ex. `ASpinBox`) pour remplacer `spin_nb_colone` / `spin_nb_ligne` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) (et [`main_gui/gui_add_table.ui`](main_gui/gui_add_table.ui))
