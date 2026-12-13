# TODO — Arrera Markdown v2027

Roadmap structurée par chantier pour la version 2027.

---

## 1. Supprimer QML et migrer vers de vrais Widgets Qt

- [x] **Remplacer les `QQuickWidget` d'accueil et de navigation** dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) :
  - [x] `main_quick_widget` (`welcome_gui.qml`) → barre latérale en `AFrame` + `APushButton`
  - [x] `qwidget_add_welcome` (`welcome_add.qml`) → `QWidget` avec boutons natifs
  - [x] `qwidget_view_template` (`welcome_view_template.qml`) → `AScrollArea` + grille de cartes générée en C++ via [`librairy/manage_template.h`](librairy/manage_template.h)
- [x] **Remplacer les `QQuickWidget` des paramètres et À propos** :
  - [x] `qwidget_setting`, `qwidget_space_welcome`, `qwidget_space_add`, `qwidget_space_del` → widgets Qt natifs (`Arrera_qt`)
  - [x] `about_qwidget_setting` (`about_btn.qml`) → boutons natifs connectés à `open_web_page` / retour
- [x] **Remplacer la barre d'outils de l'éditeur** (`qwidget_menu_editor` + `editor_menu_one/two/three.qml`) :
  - [x] Remplacé par `ATabWidget` (`tabs_editor`) et barre supérieure (`TOP_FRAME_EDITOR`) avec boutons natifs
- [x] **Nettoyer le code C++ et les fichiers de build** :
  - [x] Suppression de `rootContext()->setContextProperty(...)`, `setClearColor`, `WA_AlwaysStackOnTop` et des `Q_INVOKABLE` dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp)
  - [x] Retrait de `QQmlApplicationEngine` et `QQuickStyle::setStyle("Material")` dans [`main.cpp`](main.cpp)
  - [x] Retrait des modules `Qml`, `Quick`, `QuickControls2`, `QuickWidgets`, `qt_add_qml_module` et passage à `qt_generate_deploy_app_script` dans [`CMakeLists.txt`](CMakeLists.txt)
  - [x] Suppression de `asset/resource.qrc` et du dossier `asset/widget/`

---

## 2. Revoir la taille de la fenêtre

- [x] **Définir une taille par défaut adaptée** : fenêtre passée de `800 x 901` à `950 x 620` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui)
  - [x] Définir une `minimumSize` explicite sur la fenêtre principale (`gui_markdown`) pour petits écrans (ex. `800 x 550`)
- [x] **Vérifier le redimensionnement responsive** des layouts (accueil, explorateur de fichiers, éditeur 75%/25%, paramètres)

---

## 3. Mettre en place un espace « main » (principal / par défaut)

- [x] **Stocker l'espace principal dans la configuration** via [`librairy/csetting.cpp`](librairy/csetting.cpp) (clé `main_workspace/workspace`)
- [x] **Interface de sélection / modification de l'espace principal** :
  - [x] Permettre de définir quel espace est l'espace principal dans les paramètres (`setting`)
  - [x] Gérer le cas de suppression de l'espace principal dans `on_btn_del_space_validate_clicked()`
- [x] **Pré-sélectionner automatiquement l'espace principal** au démarrage dans `update_list_workspace_welcome()`
  - [x] Pré-sélectionner également l'espace principal par défaut dans [`main_gui/gui_create.cpp`](main_gui/gui_create.cpp)

---

## 4. Revoir l'affichage du Markdown (notamment les zones de code)

- [x] **Implémenter les blocs de code multi-lignes (` ``` ` et `~~~`)** dans [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) et [`editor/markdowneditor.cpp`](editor/markdowneditor.cpp) :
  - [x] Utilisation de `previousBlockState()` / `setCurrentBlockState()` avec masquage des délimiteurs
  - [x] Police monospace, fond pleine largeur via `ExtraSelection` et bouton « Copier »
  - [x] Style du code inline (`` `...` ``) adapté aux thèmes clair et sombre
- [x] **Compléter et corriger les autres règles Markdown** dans [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) :
  - [x] Règles `linkFormat` (`[texte](url)`, avec ouverture Ctrl/Cmd + clic) et `imageFormat` (`![alt](url)`) activées
  - [x] Rendu des citations (`> ...`) et des cases à cocher interactives (`- [ ]` / `- [x]`)
  - [x] Ignorer les règles Markdown classiques à l'intérieur d'un bloc de code
  - [x] Adaptation automatique aux thèmes clair et sombre (`QApplication::palette()` + `refreshTheme()`)
- [x] **Rendu HTML/PDF** dans `MarkdownEditor::getHtmlContent()` (titres, `++souligné++`, retours à la ligne, tableaux `QTextTable`)

---

## 5. Rendre les fichiers `.md` ouvrables et créables comme les `.amd`

- [x] **Ouverture de fichiers** dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) (`on_btn_open_clicked()`) : filtre `*.amd` et `*.md`
- [x] **Explorateur d'espace de travail** (`update_tree_welcome()`) : filtre `QStringList() << "*.amd" << "*.md"`
- [x] **Création de fichiers** dans [`main_gui/gui_create.ui`](main_gui/gui_create.ui) et [`main_gui/gui_create.cpp`](main_gui/gui_create.cpp) :
  - [x] Sélecteur de format (`.amd` / `.md`) et respect de l'extension saisie
  - [x] Utilisation des templates (`.amd`) lors de la création d'un fichier `.md`
- [x] **Sauvegarde et export** : `save_document()` et l'auto-save conservent l'extension d'origine (`.md` ou `.amd`)

---

## 6. Permettre à l'application d'ouvrir les fichiers directement

- [x] **Ouverture via arguments de ligne de commande** :
  - [x] `open_document_with_path(QString file)` publique dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h)
  - [x] Lecture des arguments passés à l'application dans [`main.cpp`](main.cpp)
- [x] **Support macOS (`QFileOpenEvent`)** :
  - [x] `FileOpenFilter` installé dans [`main.cpp`](main.cpp) pour intercepter `QEvent::FileOpen`
- [x] **Association de fichiers côté OS** :
  - [x] **macOS** : [`asset/Info.plist.in`](asset/Info.plist.in) configuré via `MACOSX_BUNDLE_INFO_PLIST` dans [`CMakeLists.txt`](CMakeLists.txt) pour `.amd` et `.md`
  - [x] **Linux** : [`asset/linux/fr.arrera-software.arrera-markdown.desktop`](asset/linux/fr.arrera-software.arrera-markdown.desktop) (`MimeType`) et [`asset/linux/fr.arrera-software.arrera-markdown.xml`](asset/linux/fr.arrera-software.arrera-markdown.xml) pour `.amd` et `.md`, installés via [`CMakeLists.txt`](CMakeLists.txt)
  - [x] **Windows** : ressource d'icône [`asset/windows/arrera_markdown.rc`](asset/windows/arrera_markdown.rc) intégrée via [`CMakeLists.txt`](CMakeLists.txt), et clés registre installeur/enregistrement pour `.amd` et `.md` dans [`asset/windows/arrera_markdown.iss`](asset/windows/arrera_markdown.iss), [`asset/windows/file_associations.nsh`](asset/windows/file_associations.nsh) et [`asset/windows/register_file_associations.ps1`](asset/windows/register_file_associations.ps1)
- [x] **Glisser-déposer (Drag & Drop)** :
  - [x] `setAcceptDrops(true)` et implémentation de `dragEnterEvent` / `dropEvent` dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp)
- [x] **Gestion des conflits / document déjà ouvert** :
  - [x] Sauvegarde du document en cours avant l'ouverture du nouveau fichier dans `open_document_with_path()`

---

## 7. Passer à la bibliothèque ArreraQT

- [x] **Intégrer `Arrera_qt` dans le projet** :
  - [x] Intégré via `add_subdirectory` / `FetchContent` et lié à `Arrera::Qt` dans [`CMakeLists.txt`](CMakeLists.txt)
- [x] **Migrer les composants locaux vers `Arrera_qt`** :
  - [x] Widgets UI migrés (`AFrame`, `APushButton`, `Arrera_Theme`, `ALabel`, `AComboBox`, `ALineEdit`, `AScrollArea`, `ASpinBox`, `ATabWidget`) et suppression de `custom_widget/`
  - [x] Mise à jour des `<header>` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) et [`main_gui/gui_create.ui`](main_gui/gui_create.ui) ainsi que des `#include` C++
- [x] **Vérifier la compatibilité** :
  - [x] Signatures adaptées et compilation complète validée via CMake
- [x] **Modules utilitaires gardés en local** : [`librairy/csetting.h`](librairy/csetting.h), [`librairy/csocketclient.h`](librairy/csocketclient.h) et [`updater/ctigerdemon.h`](updater/ctigerdemon.h) ne sont pas migrés (projet `arrera_core` abandonné, trop de travail pour peu de gain)

---

## 8. Raccourcis clavier et multi-fenêtre

- [ ] **Raccourci d'export sous macOS (`Cmd+E`)** :
  - [ ] Associer `QKeySequence(Qt::CTRL | Qt::Key_E)` à `m_actExportMd` (« Exporter en Markdown… ») dans `setupMacMenuBar()` ([`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp))
- [ ] **Implémenter les raccourcis clavier sous Linux et Windows** :
  - [ ] Ajouter les raccourcis contextuels (`QShortcut` ou `QAction` sur `gui_markdown`) hors éditeur (`Ctrl+N`, `Ctrl+O`, `Ctrl+,`) et dans l'éditeur (`Ctrl+S`, `Ctrl+E`, `Ctrl+P`, `Ctrl+W`, `Ctrl+B`, `Ctrl+I`, `Ctrl+U`)
- [ ] **Ouverture multi-fenêtre sous macOS** :
  - [ ] Ajouter une action « Nouvelle fenêtre » dans le menu macOS (`setupMacMenuBar()`) pour ouvrir une nouvelle fenêtre indépendante de `gui_markdown` (`Qt::WA_DeleteOnClose`)

---

## 9. Finaliser l'intégration avec les assistants (`ann-core`) et l'écosystème

Actuellement, `ann-core` crée un fichier `<projet>.amd` et envoie `openfile <chemin>` par socket, mais `gui_markdown::gestion_message_assistant()` ne traite encore que `text` (correction orthographique).

- [ ] **Gérer l'ouverture de fichier demandée par un assistant (`openfile <chemin>`)** dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) (`gestion_message_assistant`) :
  - [ ] Parser les messages commençant par `openfile ` pour extraire le chemin du fichier `.amd` / `.md` envoyé par `ann-core` et appeler `open_document_with_path()`
- [ ] **Corriger la réception des corrections (`text <texte>`)** dans `gestion_message_assistant()` :
  - [ ] Reconnaître `text` seulement au début du message et ne retirer que ce premier mot (aujourd'hui, « text » est supprimé partout : « texte » devient « e »)
- [ ] **Préparer les échanges avec `Arrera-Interface` (v2027)** :
  - [ ] Exposer la liste des derniers documents ouverts et l'ouverture de fichiers sur le bus Arrera