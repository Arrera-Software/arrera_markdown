param(
    [string]$ExePath,
    [switch]$SetMdDefault,
    [switch]$Unregister
)

$ErrorActionPreference = "Stop"

$regBase = "HKCU:\Software"
$classes = "$regBase\Classes"

Add-Type -TypeDefinition @"
using System;
using System.Runtime.InteropServices;
public class ShellNotify {
    [DllImport("shell32.dll", CharSet = CharSet.Auto, SetLastError = true)]
    public static extern void SHChangeNotify(uint wEventId, uint uFlags, IntPtr dwItem1, IntPtr dwItem2);
}
"@

function Notify-Explorer {
    [ShellNotify]::SHChangeNotify(0x08000000, 0, [IntPtr]::Zero, [IntPtr]::Zero)
}

if ($Unregister) {
    Remove-Item "$regBase\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" -Recurse -Force -ErrorAction SilentlyContinue
    Remove-ItemProperty "$regBase\RegisteredApplications" -Name "Arrera Markdown" -ErrorAction SilentlyContinue
    Remove-Item "$regBase\Arrera Software\Arrera Markdown" -Recurse -Force -ErrorAction SilentlyContinue
    Remove-ItemProperty "$classes\.amd\OpenWithProgids" -Name "ArreraMarkdown.amd" -ErrorAction SilentlyContinue
    Remove-ItemProperty "$classes\.md\OpenWithProgids" -Name "ArreraMarkdown.md" -ErrorAction SilentlyContinue
    Remove-Item "$classes\ArreraMarkdown.amd" -Recurse -Force -ErrorAction SilentlyContinue
    Remove-Item "$classes\ArreraMarkdown.md" -Recurse -Force -ErrorAction SilentlyContinue
    Notify-Explorer
    Write-Host "Associations de fichiers Arrera Markdown supprimées (HKCU)."
    exit 0
}

if ([string]::IsNullOrWhiteSpace($ExePath)) {
    $ExePath = Join-Path $PSScriptRoot "arrera_markdown.exe"
}

$resolvedExe = (Resolve-Path $ExePath).Path
$exeDir = Split-Path $resolvedExe -Parent

# App Paths
New-Item "$regBase\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" -Force | Out-Null
Set-ItemProperty "$regBase\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" -Name "(Default)" -Value $resolvedExe
Set-ItemProperty "$regBase\Microsoft\Windows\CurrentVersion\App Paths\arrera_markdown.exe" -Name "Path" -Value $exeDir

# Capabilities & RegisteredApplications
New-Item "$regBase\Arrera Software\Arrera Markdown\Capabilities\FileAssociations" -Force | Out-Null
Set-ItemProperty "$regBase\Arrera Software\Arrera Markdown\Capabilities" -Name "ApplicationName" -Value "Arrera Markdown"
Set-ItemProperty "$regBase\Arrera Software\Arrera Markdown\Capabilities" -Name "ApplicationDescription" -Value "Éditeur de documents Markdown (.md) et Arrera Markdown (.amd)"
Set-ItemProperty "$regBase\Arrera Software\Arrera Markdown\Capabilities\FileAssociations" -Name ".amd" -Value "ArreraMarkdown.amd"
Set-ItemProperty "$regBase\Arrera Software\Arrera Markdown\Capabilities\FileAssociations" -Name ".md" -Value "ArreraMarkdown.md"
New-Item "$regBase\RegisteredApplications" -Force | Out-Null
Set-ItemProperty "$regBase\RegisteredApplications" -Name "Arrera Markdown" -Value "Software\Arrera Software\Arrera Markdown\Capabilities"

# ProgID .amd
New-Item "$classes\ArreraMarkdown.amd\DefaultIcon" -Force | Out-Null
New-Item "$classes\ArreraMarkdown.amd\shell\open\command" -Force | Out-Null
Set-ItemProperty "$classes\ArreraMarkdown.amd" -Name "(Default)" -Value "Document Arrera Markdown"
Set-ItemProperty "$classes\ArreraMarkdown.amd\DefaultIcon" -Name "(Default)" -Value "$resolvedExe,0"
Set-ItemProperty "$classes\ArreraMarkdown.amd\shell\open\command" -Name "(Default)" -Value "`"$resolvedExe`" `"%1`""

# ProgID .md
New-Item "$classes\ArreraMarkdown.md\DefaultIcon" -Force | Out-Null
New-Item "$classes\ArreraMarkdown.md\shell\open\command" -Force | Out-Null
Set-ItemProperty "$classes\ArreraMarkdown.md" -Name "(Default)" -Value "Document Markdown"
Set-ItemProperty "$classes\ArreraMarkdown.md\DefaultIcon" -Name "(Default)" -Value "$resolvedExe,0"
Set-ItemProperty "$classes\ArreraMarkdown.md\shell\open\command" -Name "(Default)" -Value "`"$resolvedExe`" `"%1`""

# Extension .amd
New-Item "$classes\.amd\OpenWithProgids" -Force | Out-Null
Set-ItemProperty "$classes\.amd" -Name "(Default)" -Value "ArreraMarkdown.amd"
Set-ItemProperty "$classes\.amd" -Name "Content Type" -Value "application/x-arrera-markdown"
Set-ItemProperty "$classes\.amd" -Name "PerceivedType" -Value "text"
Set-ItemProperty "$classes\.amd\OpenWithProgids" -Name "ArreraMarkdown.amd" -Value ""

# Extension .md
New-Item "$classes\.md\OpenWithProgids" -Force | Out-Null
Set-ItemProperty "$classes\.md\OpenWithProgids" -Name "ArreraMarkdown.md" -Value ""
if ($SetMdDefault) {
    Set-ItemProperty "$classes\.md" -Name "(Default)" -Value "ArreraMarkdown.md"
}

Notify-Explorer
Write-Host "Associations de fichiers .amd et .md enregistrées dans HKCU pour : $resolvedExe"
