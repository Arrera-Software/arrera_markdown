# TODO — Arrera Markdown v2027

Roadmap structurée par chantier pour la version 2027.

---

## 1. Supprimer QML et migrer vers de vrais Widgets Qt

Actuellement, l'interface mélange Qt Widgets et 9 `QQuickWidget` chargeant 11 fichiers dans `asset/widget/*.qml`.

- [ ] **Remplacer les `QQuickWidget` d'accueil et de navigation** dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) :
  - [ ] `main_quick_widget` (`welcome_gui.qml`) → barre latérale en `QWidget` + `APushButton` / `QPushButton`
  - [ ] `qwidget_add_welcome` (`welcome_add.qml`) → `QWidget` avec boutons Créer / Ouvrir
  - [ ] `qwidget_view_template` (`welcome_view_template.qml`, utilisant `FolderListModel` + `GridView`) → widget C++ (`QScrollArea` + `QGridLayout` ou `QListWidget` en mode `IconMode`) alimenté par [`librairy/manage_template.h`](librairy/manage_template.h)
- [ ] **Remplacer les `QQuickWidget` des paramètres et À propos** :
  - [ ] `qwidget_setting` (`setting_center_page.qml`) → `QWidget` natif
  - [ ] `qwidget_space_welcome` (`welcome_space_setting.qml`), `qwidget_space_add` (`add_space_setting.qml`), `qwidget_space_del` (`del_space_setting.qml`) → `QWidget` / boutons natifs
  - [ ] `about_qwidget_setting` (`about_btn.qml`) → boutons natifs connectés à `open_web_page` / `back_about`
- [ ] **Remplacer la barre d'outils de l'éditeur** (`qwidget_menu_editor` + `editor_menu_one/two/three.qml`) :
  - [ ] Remplacer le chargement dynamique via `change_page_editor(int n)` par un `QStackedWidget` (ou une `QToolBar` / ruban de `QWidget` paginé) avec boutons natifs
- [ ] **Nettoyer le code C++ et les fichiers de build** :
  - [ ] Supprimer `rootContext()->setContextProperty(...)`, `setClearColor(Qt::transparent)`, `WA_AlwaysStackOnTop` et les `Q_INVOKABLE` devenus inutiles dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp)
  - [ ] Retirer `QQmlApplicationEngine` et `QQuickStyle::setStyle("Material")` dans [`main.cpp`](main.cpp)
  - [ ] Retirer les modules `Qml`, `Quick`, `QuickControls2`, `QuickWidgets`, `qt_add_qml_module` et remplacer `qt_generate_deploy_qml_app_script` par `qt_generate_deploy_app_script` dans [`CMakeLists.txt`](CMakeLists.txt) (et mettre à jour [`arrera_markdown.pro`](arrera_markdown.pro) si conservé)
  - [ ] Supprimer le préfixe `/qml` dans [`asset/resource.qrc`](asset/resource.qrc) et le dossier `asset/widget/`

---

## 2. Revoir la taille de la fenêtre

Actuellement, [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) impose une taille initiale verticale de `800 x 901`.

- [ ] **Définir une taille par défaut adaptée** (format paysage confortable pour l'éditeur + panneaux, ex. `1100 x 700` ou `1200 x 750`) et une `minimumSize` raisonnable pour petits écrans (ex. `800 x 550`)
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

Actuellement, [`custom_widget/markdownhighlighter.cpp`](custom_widget/markdownhighlighter.cpp) ne gère que le code inline (`` `...` ``) et applique un `transparentFormat` avec `fontPointSize(1)` sur les balises, sans gestion des blocs multi-lignes.

- [ ] **Implémenter les blocs de code multi-lignes (` ``` ` et `~~~`)** dans `MarkdownHighlighter::highlightBlock` :
  - [ ] Utiliser `previousBlockState()` / `setCurrentBlockState()` pour colorer toutes les lignes entre les délimiteurs ouvrant et fermant
  - [ ] Appliquer une police monospace, une couleur de texte dédiée et un fond distinct (ex. via `QTextBlockFormat` ou `ExtraSelection` dans [`custom_widget/markdowneditor.cpp`](custom_widget/markdowneditor.cpp) pour que le fond s'étende sur toute la largeur du bloc)
  - [ ] Améliorer aussi le style du code inline (`` `...` ``) pour une meilleure lisibilité en thème clair et sombre
- [ ] **Compléter et corriger les autres règles Markdown** dans [`custom_widget/markdownhighlighter.cpp`](custom_widget/markdownhighlighter.cpp) :
  - [ ] Finaliser et activer `linkFormat` (`[texte](url)`) et `imageFormat` (`![alt](url)`) déjà déclarés mais non ajoutés à `rules`
  - [ ] Ajouter le rendu des citations (`> ...`) et des cases à cocher (`- [ ]` / `- [x]`)
  - [ ] Éviter que les règles Markdown classiques (titres `#`, gras `**`, italique `_`) ne s'appliquent à l'intérieur d'un bloc de code
  - [ ] Adapter les couleurs du highlighter au thème actif ([`custom_widget/arrera_theme.h`](custom_widget/arrera_theme.h)) pour la compatibilité mode sombre / mode clair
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

- [ ] **Intégrer `Arrera_qt` dans le projet** :
  - [ ] Ajouter `Arrera_qt` via Git submodule, `FetchContent` ou `add_subdirectory` dans [`CMakeLists.txt`](CMakeLists.txt) (et [`arrera_markdown.pro`](arrera_markdown.pro) si conservé)
  - [ ] Lier la cible / les headers `Arrera_qt` à `arrera_markdown`
- [ ] **Migrer les composants locaux vers `Arrera_qt`** (et supprimer les doublons locaux devenus inutiles dans `custom_widget/` et `librairy/` selon ce que fournit `Arrera_qt`) :
  - [ ] Widgets UI : [`custom_widget/apushbutton.h`](custom_widget/apushbutton.h), [`custom_widget/roundedframe.h`](custom_widget/roundedframe.h), [`custom_widget/arrera_theme.h`](custom_widget/arrera_theme.h)
  - [ ] Modules utilitaires : [`librairy/csetting.h`](librairy/csetting.h), [`librairy/csocketclient.h`](librairy/csocketclient.h)
  - [ ] Mettre à jour les `<header>` dans les fichiers `.ui` ([`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui), [`main_gui/gui_create.ui`](main_gui/gui_create.ui), [`main_gui/gui_export.ui`](main_gui/gui_export.ui), [`main_gui/gui_add_table.ui`](main_gui/gui_add_table.ui), [`main_gui/gui_check_orthographe.ui`](main_gui/gui_check_orthographe.ui)) et les `#include` C++
- [ ] **Vérifier la compatibilité** :
  - [ ] Adapter les appels si les signatures ou API d'`Arrera_qt` diffèrent des versions locales actuelles
  - [ ] Tester la compilation complète via CMake et le rendu des thèmes / boutons / communication assistant après migration

---

## 8. Finaliser l'intégration avec les assistants (ann-core) et l'écosystème

Actuellement, `ann-core` crée un fichier `<projet>.amd` et envoie `openfile <chemin>` par socket, mais `gui_markdown::gestion_message_assistant()` ne traite encore que `text` (correction orthographique).

- [ ] **Gérer l'ouverture de fichier demandée par un assistant (`openfile <chemin>`)** dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) (`gestion_message_assistant`) :
  - [ ] Parser les messages commençant par `openfile ` pour extraire le chemin du fichier `.amd` / `.md` envoyé par `ann-core`
  - [ ] Sauvegarder proprement le document éventuellement en cours avant d'appeler `open_document_with_path()`
- [ ] **Préparer les échanges avec `Arrera-Interface` (v2027)** :
  - [ ] Exposer la liste des derniers documents ouverts et l'ouverture de fichiers sur le bus Arrera
