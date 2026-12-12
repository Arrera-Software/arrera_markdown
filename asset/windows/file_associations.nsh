; Macros NSIS pour enregistrer et supprimer les associations de fichiers Windows (.amd et .md)
; Utilise SHCTX (HKLM pour une installation admin, HKCU pour une installation utilisateur).

!macro RegisterArreraMarkdownFileAssociations
    ; App Paths
    WriteRegStr SHCTX "Software\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" "" "$INSTDIR\arrera_markdown.exe"
    WriteRegStr SHCTX "Software\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" "Path" "$INSTDIR"

    ; Capacités & Applications par défaut
    WriteRegStr SHCTX "Software\Arrera Software\Arrera Markdown\Capabilities" "ApplicationName" "Arrera Markdown"
    WriteRegStr SHCTX "Software\Arrera Software\Arrera Markdown\Capabilities" "ApplicationDescription" "Éditeur de documents Markdown (.md) et Arrera Markdown (.amd)"
    WriteRegStr SHCTX "Software\Arrera Software\Arrera Markdown\Capabilities\FileAssociations" ".amd" "ArreraMarkdown.amd"
    WriteRegStr SHCTX "Software\Arrera Software\Arrera Markdown\Capabilities\FileAssociations" ".md" "ArreraMarkdown.md"
    WriteRegStr SHCTX "Software\RegisteredApplications" "Arrera Markdown" "Software\Arrera Software\Arrera Markdown\Capabilities"

    ; ProgID .amd
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.amd" "" "Document Arrera Markdown"
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.amd\DefaultIcon" "" "$INSTDIR\arrera_markdown.exe,0"
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.amd\shell\open\command" "" '"$INSTDIR\arrera_markdown.exe" "%1"'

    ; ProgID .md
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.md" "" "Document Markdown"
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.md\DefaultIcon" "" "$INSTDIR\arrera_markdown.exe,0"
    WriteRegStr SHCTX "Software\Classes\ArreraMarkdown.md\shell\open\command" "" '"$INSTDIR\arrera_markdown.exe" "%1"'

    ; Extension .amd (propriétaire)
    WriteRegStr SHCTX "Software\Classes\.amd" "" "ArreraMarkdown.amd"
    WriteRegStr SHCTX "Software\Classes\.amd" "Content Type" "application/x-arrera-markdown"
    WriteRegStr SHCTX "Software\Classes\.amd" "PerceivedType" "text"
    WriteRegStr SHCTX "Software\Classes\.amd\OpenWithProgids" "ArreraMarkdown.amd" ""

    ; Extension .md (Ouvrir avec)
    WriteRegStr SHCTX "Software\Classes\.md\OpenWithProgids" "ArreraMarkdown.md" ""

    ; Notifier l'Explorateur Windows
    System::Call 'shell32::SHChangeNotify(i 0x08000000, i 0, p 0, p 0)'
!macroend

!macro UnregisterArreraMarkdownFileAssociations
    DeleteRegKey SHCTX "Software\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe"
    DeleteRegValue SHCTX "Software\RegisteredApplications" "Arrera Markdown"
    DeleteRegKey SHCTX "Software\Arrera Software\Arrera Markdown"

    DeleteRegValue SHCTX "Software\Classes\.amd\OpenWithProgids" "ArreraMarkdown.amd"
    DeleteRegValue SHCTX "Software\Classes\.md\OpenWithProgids" "ArreraMarkdown.md"

    DeleteRegKey SHCTX "Software\Classes\ArreraMarkdown.amd"
    DeleteRegKey SHCTX "Software\Classes\ArreraMarkdown.md"

    System::Call 'shell32::SHChangeNotify(i 0x08000000, i 0, p 0, p 0)'
!macroend
