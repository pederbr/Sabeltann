# Sets up Kaptein Sabeltann - Grusomme Gabriels forbannelse on Windows 10/11.
# Usage: install.cmd ["path to InstallKapteinSabeltann.exe on your disc"]
param([string]$Setup = "")
$ErrorActionPreference = "Stop"
try {
    if (-not $Setup) {
        $places = @((Join-Path $PSScriptRoot "..\InstallKapteinSabeltann.exe"))
        $places += Get-PSDrive -PSProvider FileSystem | ForEach-Object { $_.Root + "InstallKapteinSabeltann.exe" }
        $Setup = $places | Where-Object { Test-Path -LiteralPath $_ -ErrorAction SilentlyContinue } | Select-Object -First 1
    }
    if (-not $Setup) { throw "Insert your game disc, or give the path to InstallKapteinSabeltann.exe." }
    $Setup = (Resolve-Path -LiteralPath $Setup).ProviderPath

    $me = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
    if (-not $me.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
        $line = '-NoProfile -ExecutionPolicy Bypass -File "{0}" -Setup "{1}"' -f $PSCommandPath, $Setup
        $p = Start-Process powershell -Verb RunAs -ArgumentList $line -Wait -PassThru
        if ($p.ExitCode -ne 0) { throw "Setup did not finish." }
        Write-Host "Done! Start 'Kaptein Sabeltann' from the desktop."
        exit 0
    }

    $base = ${env:ProgramFiles(x86)}; if (-not $base) { $base = $env:ProgramFiles }
    $game = Join-Path $base "Artplant\Kaptein Sabeltann - Grusomme Gabriels forbannelse"
    $start = Join-Path $game "StartGame.exe"
    if (-not (Test-Path -LiteralPath $start)) {
        Write-Host "Installing the game from your disc..."
        Start-Process -FilePath $Setup -ArgumentList "/SILENT /SP- /NORESTART" -Wait
    }
    if (-not (Test-Path -LiteralPath $start)) { throw "The game's installer did not finish." }
    $hash = (Get-FileHash -LiteralPath $start -Algorithm SHA256).Hash
    if ($hash -ne "8C617CE21BFB4AA03999BCC055DA771B4A4CB10688C6B63332FBD3231C3CB988") {
        throw "This is a different edition of the game, which this kit does not know."
    }

    Write-Host "Creating the launcher..."
    $stub = [IO.File]::ReadAllBytes((Join-Path $PSScriptRoot "..\src\launcher-stub.bin"))
    $old = [IO.File]::ReadAllBytes($start)
    $new = New-Object byte[] ($stub.Length + 797467)
    [Array]::Copy($stub, 0, $new, 0, $stub.Length)
    [Array]::Copy($old, 81920, $new, $stub.Length, 797467)
    $exe = Join-Path $game "Sabeltann.exe"
    [IO.File]::WriteAllBytes($exe, $new)

    $link = (New-Object -ComObject WScript.Shell).CreateShortcut((Join-Path ([Environment]::GetFolderPath("CommonDesktopDirectory")) "Kaptein Sabeltann.lnk"))
    $link.TargetPath = $exe
    $link.WorkingDirectory = $game
    $link.IconLocation = "$start,0"
    $link.Save()
    Write-Host "Done! Start 'Kaptein Sabeltann' from the desktop."
} catch {
    Write-Host ("Error: " + $_.Exception.Message) -ForegroundColor Red
    if ($Host.Name -eq "ConsoleHost") { Read-Host "Press Enter to close" | Out-Null }
    exit 1
}
