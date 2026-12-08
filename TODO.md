# TODO — Arrera Markdown v2027

Roadmap structurée par chantier pour la version 2027.

---

## 1. Supprimer QML et migrer vers de vrais Widgets Qt

Migration terminée : l'application est désormais en 100 % Qt Widgets (`Arrera_qt`).

- [x] **Remplacer les `QQuickWidget` d'accueil et de navigation** dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) :
  - [x] `main_quick_widget` (`welcome_gui.qml`) → barre latérale avec `APushButton` (`btn_new`, `btn_open`, `btn_space`, `btn_template`, `btn_setting`)
  - [x] `qwidget_add_welcome` (`welcome_add.qml`) → supprimé / remplacé par les actions directes de l'accueil
  - [x] `qwidget_view_template` (`welcome_view_template.qml`) → `AScrollArea` (`templace_scroll_area`) + `QGridLayout` (`grid_templates`) alimenté par `update_list_templates()` et [`librairy/manage_template.h`](librairy/manage_template.h)
- [x] **Remplacer les `QQuickWidget` des paramètres et À propos** :
  - [x] `qwidget_setting` (`setting_center_page.qml`) → boutons natifs (`on_btn_setting_reset_template_clicked`, `on_btn_back_wellcome_setting_clicked`)
  - [x] `qwidget_space_welcome` (`welcome_space_setting.qml`), `qwidget_space_add` (`add_space_setting.qml`), `qwidget_space_del` (`del_space_setting.qml`) → boutons natifs
  - [x] `about_qwidget_setting` (`about_btn.qml`) → boutons natifs (`on_btn_about_update_clicked`, `on_btn_about_doc_clicked`, `on_btn_about_source_clicked`, `on_btn_about_back_clicked`)
- [x] **Remplacer la barre d'outils de l'éditeur** (`qwidget_menu_editor` + `editor_menu_one/two/three.qml`) :
  - [x] Remplacé par `TOP_FRAME_EDITOR` (avec `btn_hide_top` / `btn_hide_tab` et `reset_editor_ui()`) + panneau latéral `tabs_editor` (`ATabWidget` à 4 onglets : *Style*, *Insérer*, *Correction*, *Exporter*) et suppression des anciens dialogues `gui_add_table`, `gui_export` et `gui_check_orthographe`
- [x] **Nettoyer le code C++ et les fichiers de build** :
  - [x] Supprimer `rootContext()->setContextProperty(...)`, `setClearColor(Qt::transparent)`, `WA_AlwaysStackOnTop` et `Q_INVOKABLE` dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h) et [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp)
  - [x] Retirer `QQmlApplicationEngine` et `QQuickStyle::setStyle("Material")` dans [`main.cpp`](main.cpp)
  - [x] Retirer les modules `Qml`, `Quick`, `QuickControls2`, `QuickWidgets`, `qt_add_qml_module` et passer à `qt_generate_deploy_app_script` dans [`CMakeLists.txt`](CMakeLists.txt)
  - [x] Supprimer le préfixe `/qml` dans [`asset/resource.qrc`](asset/resource.qrc) et le dossier `asset/widget/`

---

## 2. Revoir la taille de la fenêtre

Actuellement, [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui) avait une taille initiale verticale de `800 x 901`.

- [x] **Définir une taille par défaut adaptée** (`950 x 620`, avec réduction des contraintes minimales comme `about_label_icon` à `200 x 200`)
- [x] **Vérifier le redimensionnement responsive** des layouts (accueil, explorateur de fichiers, éditeur, paramètres) sans éléments tronqués ni espaces vides excessifs

---

## 3. Mettre en place un espace « main » (principal / par défaut)

Terminé : l'espace principal est géré via `[main_workspace]` dans [`CSetting`](librairy/csetting.h), avec repli sur les templates s'il n'y a aucun espace.

- [x] **Ajouter la notion d'espace principal dans [`librairy/csetting.h`](librairy/csetting.h)** (`main_workspace` / `workspace`)
- [x] **Fallback s'il n'y a aucun espace** : lancement sur la vue des templates (`index_welcome_template`)
- [x] **Interface de sélection / modification de l'espace principal** :
  - [x] Choix de l'espace principal dans les paramètres (`f_main_workspace`, `list_space_setting`, `on_btn_valide_setting_define_main_space_clicked()`)
  - [x] Suppression propre de la clé `main_workspace` dans `on_btn_del_space_validate_clicked()` si l'espace principal est supprimé
- [x] **Pré-sélectionner automatiquement l'espace principal** au démarrage dans `update_list_workspace_welcome()` (sinon ordre par défaut conservé)

---

## 4. Revoir l'affichage du Markdown (notamment les zones de code)

Terminé dans [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) et [`editor/markdowneditor.cpp`](editor/markdowneditor.cpp) :

- [x] **Implémenter les blocs de code multi-lignes (` ``` ` et `~~~`)** dans `MarkdownHighlighter::highlightBlock` :
  - [x] Utiliser `previousBlockState()` / `setCurrentBlockState()` pour colorer toutes les lignes entre les délimiteurs ouvrant et fermant
  - [x] Police monospace, couleurs adaptées et fond pleine largeur via `ExtraSelection` (`FullWidthSelection`) dans [`editor/markdowneditor.cpp`](editor/markdowneditor.cpp)
  - [x] Style du code inline (`` `...` ``) adapté aux thèmes clair et sombre
- [x] **Compléter et corriger les autres règles Markdown** dans [`editor/markdownhighlighter.cpp`](editor/markdownhighlighter.cpp) :
  - [x] Activer `linkFormat` (`[texte](url)`) avec masquage des balises, infobulle et ouverture via `Cmd/Ctrl + clic`, et activer `imageFormat` (`![alt](url)`)
  - [x] Ajouter le rendu des citations (`> ...`) et des cases à cocher interactives cliquables (`- [ ]` / `- [x]`) modifiant le Markdown
  - [x] Ignorer les règles Markdown classiques à l'intérieur des blocs de code et fusionner les styles (`applyMergedFormat`) pour cumuler titres + gras + italique + souligné
  - [x] Adapter les couleurs du highlighter au thème actif (mode sombre / mode clair via `refreshTheme()`)
- [x] **Vérifier le rendu HTML/PDF** dans `MarkdownEditor::getHtmlContent()` (préservation des blocs de code sans espaces ajoutés en fin de ligne)

---

## 5. Rendre les fichiers `.md` ouvrables et créables comme les `.amd`

Terminé : les fichiers `.md` sont pris en charge au même titre que les `.amd` (ouverture, explorateur, création avec ou sans template, et sauvegarde).

- [x] **Ouverture de fichiers** dans [`main_gui/gui_markdown.cpp`](main_gui/gui_markdown.cpp) (`open_document_btn_welcome()`) :
  - [x] Modifier le filtre de `QFileDialog::getOpenFileName` pour accepter `*.amd` et `*.md` (ex. `"Documents Markdown (*.amd *.md);;Fichiers AMD (*.amd);;Fichiers Markdown (*.md)"`)
- [x] **Explorateur d'espace de travail** (`update_tree_welcome()`) :
  - [x] Remplacer `model->setNameFilters(QStringList() << "*.amd")` par `QStringList() << "*.amd" << "*.md"`
- [x] **Création de fichiers** dans [`main_gui/gui_create.ui`](main_gui/gui_create.ui) et [`main_gui/gui_create.cpp`](main_gui/gui_create.cpp) :
  - [x] Ajouter un sélecteur de format (`.amd` par défaut / `.md`) dans la boîte de dialogue de création (mode normal et mode template), et respecter l'extension si l'utilisateur saisit `.md` / `.amd`
  - [x] Permettre l'utilisation des templates (`.amd`) lors de la création d'un fichier `.md`
- [x] **Sauvegarde et export** :
  - [x] S'assurer que l'auto-save et `save_document()` conservent l'extension d'origine (`.md` ou `.amd`)

---

## 6. Permettre à l'application d'ouvrir les fichiers directement

Permettre d'ouvrir un fichier `.amd` ou `.md` depuis le système (ligne de commande, double-clic dans Finder / Explorateur, glisser-déposer).

- [x] **Ouverture via arguments de ligne de commande** :
  - [x] Exposer `open_document_with_path(const QString &file)` en méthode publique dans [`main_gui/gui_markdown.h`](main_gui/gui_markdown.h)
  - [x] Lire les arguments passés à l'application dans [`main.cpp`](main.cpp) et ouvrir le fichier valide directement dans l'éditeur au démarrage
- [x] **Support macOS (`QFileOpenEvent`)** :
  - [x] Sur macOS, le double-clic dans le Finder ou le dépôt sur l'icône du Dock passe par `QEvent::FileOpen` (et non `argv`). Sous-classer `QApplication` (ou installer un `eventFilter`) pour intercepter `QFileOpenEvent` et ouvrir le fichier même si l'app est déjà lancée
- [ ] **Association de fichiers côté OS** :
  - [x] **macOS** : ajouter un fichier `Info.plist` personnalisé (`MACOSX_BUNDLE_INFO_PLIST` dans [`CMakeLists.txt`](CMakeLists.txt)) déclarant `CFBundleDocumentTypes` (et `UTExportedTypeDeclarations` pour `.amd`) pour `.amd` et `.md`
  - [ ] **Windows / Linux** : prévoir la configuration `.desktop` (`MimeType`) / clés registre installeur pour `.amd` et `.md`
- [x] **Glisser-déposer (Drag & Drop)** :
  - [x] Activer `setAcceptDrops(true)` sur la fenêtre principale et implémenter `dragEnterEvent` / `dropEvent` pour ouvrir les fichiers `.amd` / `.md` déposés sur l'application
- [x] **Gestion des conflits / document déjà ouvert** :
  - [x] Sauvegarder proprement le document en cours (ou demander confirmation si besoin) avant d'ouvrir le nouveau fichier reçu

---

## 7. Passer à la bibliothèque ArreraQT

Remplacer les widgets et utilitaires Arrera copiés localement par le dépôt officiel [Arrera_qt](https://github.com/Arrera-Librairy/Arrera_qt).

- [x] **Intégrer `Arrera_qt` dans le projet** :
  - [x] Ajouter `Arrera_qt` via `add_subdirectory` (`../Arrera_qt` si présent) ou `FetchContent` (`v1.1.1`) dans [`CMakeLists.txt`](CMakeLists.txt)
  - [x] Lier la cible `Arrera::Qt` à `arrera_markdown`
- [x] **Migrer les composants locaux vers `Arrera_qt`** :
  - [x] Widgets UI : `APushButton`, `RoundedFrame` → `AFrame`, `Arrera_Theme`, `ALabel`, `ALineEdit`, `AComboBox` (y compris `list_del_spac` et `list_space_template`), `AScrollArea` (suppression de `custom_widget/`, déplacement de `MarkdownEditor` / `MarkdownHighlighter` dans `editor/`)
  - [x] Modules utilitaires : vérifiés absents d'`Arrera_qt`, [`librairy/csetting.h`](librairy/csetting.h) et [`librairy/csocketclient.h`](librairy/csocketclient.h) conservés en local
  - [x] Mettre à jour les `<header>` dans les fichiers `.ui` ([`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui), [`main_gui/gui_create.ui`](main_gui/gui_create.ui)) et les `#include` C++
- [x] **Vérifier la compatibilité** :
  - [x] Adapter les appels et vérifier la compilation complète via CMake
  - [x] Vérifier le rendu visuel des thèmes / boutons / frames après migration (mode clair et sombre validés)
- [x] **Nouveaux widgets custom à créer dans `Arrera_qt`** :
  - [x] Créer un widget custom pour `QTabWidget` (`ATabWidget`, intégré sur `tabs_editor` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui))
  - [x] Créer un widget custom pour `QSpinBox` (`ASpinBox`, intégré sur `spin_nb_colone` / `spin_nb_ligne` dans [`main_gui/gui_markdown.ui`](main_gui/gui_markdown.ui))
