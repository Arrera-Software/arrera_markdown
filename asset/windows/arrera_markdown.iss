; Script Inno Setup pour Arrera Markdown (Windows)
; Prérequis : compiler le projet en Release et installer dans dist/ (cmake --install <build_dir> --prefix dist)

#define MyAppName "Arrera Markdown"
#define MyAppVersion "1.0"
#define MyAppPublisher "Arrera Software"
#define MyAppURL "https://arrera-software.fr/"
#define MyAppExeName "arrera_markdown.exe"
#define MyDistDir "..\..\dist"

[Setup]
AppId={{8F6E2C4A-1B3D-4D7E-9A5C-7C3E2A1B4D90}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
AppPublisherURL={#MyAppURL}
AppSupportURL={#MyAppURL}
AppUpdatesURL={#MyAppURL}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
AllowNoIcons=yes
PrivilegesRequiredOverridesAllowed=dialog
OutputBaseFilename=ArreraMarkdown-Setup-{#MyAppVersion}
SetupIconFile=..\icon_linux.ico
UninstallDisplayIcon={app}\{#MyAppExeName}
Compression=lzma
SolidCompression=yes
WizardStyle=modern
ChangesAssociations=yes

[Languages]
Name: "french"; MessagesFile: "compiler:Languages\French.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; GroupDescription: "{cm:AdditionalIcons}"; Flags: unchecked
Name: "assoc_amd"; Description: "Associer les fichiers Arrera Markdown (.amd) à {#MyAppName}"; GroupDescription: "Associations de fichiers :"
Name: "assoc_md"; Description: "Définir {#MyAppName} comme éditeur par défaut pour les fichiers Markdown (.md)"; GroupDescription: "Associations de fichiers :"; Flags: unchecked

[Files]
Source: "{#MyDistDir}\bin\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Registry]
; App Paths
Root: HKA; Subkey: "Software\Microsoft\Windows\CurrentVersion\App Paths\{#MyAppExeName}"; ValueType: string; ValueName: ""; ValueData: "{app}\{#MyAppExeName}"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Microsoft\Windows\CurrentVersion\App Paths\{#MyAppExeName}"; ValueType: string; ValueName: "Path"; ValueData: "{app}"

; Capacités & Applications par défaut (Windows 10/11)
Root: HKA; Subkey: "Software\Arrera Software\{#MyAppName}\Capabilities"; ValueType: string; ValueName: "ApplicationName"; ValueData: "{#MyAppName}"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Arrera Software\{#MyAppName}\Capabilities"; ValueType: string; ValueName: "ApplicationDescription"; ValueData: "Éditeur de documents Markdown (.md) et Arrera Markdown (.amd)"
Root: HKA; Subkey: "Software\Arrera Software\{#MyAppName}\Capabilities\FileAssociations"; ValueType: string; ValueName: ".amd"; ValueData: "ArreraMarkdown.amd"
Root: HKA; Subkey: "Software\Arrera Software\{#MyAppName}\Capabilities\FileAssociations"; ValueType: string; ValueName: ".md"; ValueData: "ArreraMarkdown.md"
Root: HKA; Subkey: "Software\RegisteredApplications"; ValueType: string; ValueName: "{#MyAppName}"; ValueData: "Software\Arrera Software\{#MyAppName}\Capabilities"; Flags: uninsdeletevalue

; ProgID .amd
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.amd"; ValueType: string; ValueName: ""; ValueData: "Document Arrera Markdown"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.amd\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\{#MyAppExeName},0"
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.amd\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\{#MyAppExeName}"" ""%1"""

; ProgID .md
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.md"; ValueType: string; ValueName: ""; ValueData: "Document Markdown"; Flags: uninsdeletekey
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.md\DefaultIcon"; ValueType: string; ValueName: ""; ValueData: "{app}\{#MyAppExeName},0"
Root: HKA; Subkey: "Software\Classes\ArreraMarkdown.md\shell\open\command"; ValueType: string; ValueName: ""; ValueData: """{app}\{#MyAppExeName}"" ""%1"""

; Extension .amd (propriétaire par défaut)
Root: HKA; Subkey: "Software\Classes\.amd"; ValueType: string; ValueName: ""; ValueData: "ArreraMarkdown.amd"; Tasks: assoc_amd; Flags: uninsdeletevalue
Root: HKA; Subkey: "Software\Classes\.amd"; ValueType: string; ValueName: "Content Type"; ValueData: "application/x-arrera-markdown"; Tasks: assoc_amd
Root: HKA; Subkey: "Software\Classes\.amd"; ValueType: string; ValueName: "PerceivedType"; ValueData: "text"; Tasks: assoc_amd
Root: HKA; Subkey: "Software\Classes\.amd\OpenWithProgids"; ValueType: string; ValueName: "ArreraMarkdown.amd"; ValueData: ""; Flags: uninsdeletevalue

; Extension .md (disponible dans "Ouvrir avec", et par défaut seulement si la tâche est cochée)
Root: HKA; Subkey: "Software\Classes\.md\OpenWithProgids"; ValueType: string; ValueName: "ArreraMarkdown.md"; ValueData: ""; Flags: uninsdeletevalue
Root: HKA; Subkey: "Software\Classes\.md"; ValueType: string; ValueName: ""; ValueData: "ArreraMarkdown.md"; Tasks: assoc_md; Flags: uninsdeletevalue

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "{cm:LaunchProgram,{#StringChange(MyAppName, '&', '&&')}}"; Flags: nowait postinstall skipifsilent
