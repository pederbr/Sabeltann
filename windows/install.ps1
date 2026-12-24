# Sets up Kaptein Sabeltann - Grusomme Gabriels forbannelse on Windows 10/11.
# Usage: install.cmd ["path to InstallKapteinSabeltann.exe on your disc"]
#        update.cmd     (updates an installed game and keeps your saves)
param([string]$Setup = "", [switch]$Update, [switch]$Elevated)
$ErrorActionPreference = "Stop"
try {
    $base = ${env:ProgramFiles(x86)}; if (-not $base) { $base = $env:ProgramFiles }
    $game = Join-Path $base "Artplant\Kaptein Sabeltann - Grusomme Gabriels forbannelse"
    $start = Join-Path $game "StartGame.exe"
    $installed = Test-Path -LiteralPath $start
    if ($Update -and -not $installed) { throw "The game is not installed. Use install.cmd to install it." }
    if (-not $Setup -and -not $installed) {
        $places = @((Join-Path $PSScriptRoot "..\InstallKapteinSabeltann.exe"))
        $places += Get-PSDrive -PSProvider FileSystem | ForEach-Object { $_.Root + "InstallKapteinSabeltann.exe" }
        $Setup = $places | Where-Object { Test-Path -LiteralPath $_ -ErrorAction SilentlyContinue } | Select-Object -First 1
    }
    if (-not $Setup -and -not $installed) { throw "Insert your game disc, or give the path to InstallKapteinSabeltann.exe." }
    if ($Setup) { $Setup = (Resolve-Path -LiteralPath $Setup).ProviderPath }
    $done = "Done! Start 'Kaptein Sabeltann' from the desktop."
    if ($Update) { $done = "Updated! Your saves and settings are unchanged." }
    $done += "`nTo play in a window or change the keys, move the mouse to the top of the screen in the game."

    if (Get-Process -Name Sabeltann -ErrorAction SilentlyContinue) { throw "The game is running. Save and quit it, then run this again." }
    # Setup does not touch the saves. This copy is just in case. It is made here, before the administrator
    # prompt, because that may switch to another user.
    $saves = Join-Path $env:APPDATA "Sabeltann2"
    if ($installed -and -not $Elevated -and (Test-Path -LiteralPath $saves)) {
        $copy = Join-Path ([Environment]::GetFolderPath("MyDocuments")) ("Kaptein Sabeltann saves\" + (Get-Date -Format "yyyy-MM-dd_HH.mm.ss"))
        New-Item -ItemType Directory -Path (Split-Path $copy) -Force | Out-Null
        Copy-Item -LiteralPath $saves -Destination $copy -Recurse
        Write-Host "Copied your saves to $copy"
    }

    $me = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
    if (-not $me.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
        $line = '-NoProfile -ExecutionPolicy Bypass -File "{0}" -Elevated' -f $PSCommandPath
        if ($Setup) { $line += ' -Setup "{0}"' -f $Setup }
        if ($Update) { $line += ' -Update' }
        $p = Start-Process powershell -Verb RunAs -ArgumentList $line -Wait -PassThru
        if ($p.ExitCode -ne 0) { throw "Setup did not finish." }
        Write-Host $done
        exit 0
    }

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

    # The game's 3D component puts the graphics driver's path in a 260-byte buffer. Modern drivers
    # register much longer paths, so the game crashes at startup. This raises it to 16 KB.
    $x3d = Join-Path $game "Xtras\Shockwave 3D Asset.x32"
    $hash = (Get-FileHash -LiteralPath $x3d -Algorithm SHA256).Hash
    if ($hash -eq "DD38F6790945FF1F9D21DC36A1C24529DC34B09E285219397BC03337CD886BCF") {
        Write-Host "Applying the graphics driver fix..."
        Copy-Item -LiteralPath $x3d -Destination "$x3d.original" -Force
        $bytes = [IO.File]::ReadAllBytes($x3d)
        $bytes[0xFA3E9] = 0x41    # buffer size 0x104 -> 0x4104
        Set-ItemProperty -LiteralPath $x3d -Name IsReadOnly -Value $false
        [IO.File]::WriteAllBytes($x3d, $bytes)
        $hash = (Get-FileHash -LiteralPath $x3d -Algorithm SHA256).Hash
        if ($hash -ne "3EF3167C2A90DC5BF0AEC1B0B2AB165EDFC6BFF8BEC253754375AA1D890FE73F") {
            throw "The graphics driver fix did not apply correctly."
        }
    } elseif ($hash -ne "3EF3167C2A90DC5BF0AEC1B0B2AB165EDFC6BFF8BEC253754375AA1D890FE73F") {
        Write-Host "Note: unknown version of the 3D component, so the graphics driver fix was skipped. The game may crash at startup."
    }

    # The game's installer makes shortcuts to StartGame.exe, which can't start on Windows 10/11.
    # Remove its desktop icon (ours replaces it) and point the others to the new launcher.
    $shell = New-Object -ComObject WScript.Shell
    $desktop = [Environment]::GetFolderPath("CommonDesktopDirectory")
    $name = "Kaptein Sabeltann - Grusomme Gabriels forbannelse"
    $links = @(
        (Join-Path $desktop "$name.lnk"),
        (Join-Path ([Environment]::GetFolderPath("CommonPrograms")) "Artplant\$name\$name.lnk"),
        (Join-Path $env:APPDATA "Microsoft\Internet Explorer\Quick Launch\$name.lnk")
    )
    foreach ($path in $links) {
        if (-not (Test-Path -LiteralPath $path)) { continue }
        $link = $shell.CreateShortcut($path)
        if ($link.TargetPath -ne $start) { continue }
        if ((Split-Path $path) -eq $desktop) { Remove-Item -LiteralPath $path; continue }
        $link.TargetPath = $exe
        $link.WorkingDirectory = $game
        $link.IconLocation = "$exe,0"
        $link.Save()
    }

    $link = $shell.CreateShortcut((Join-Path $desktop "Kaptein Sabeltann.lnk"))
    $link.TargetPath = $exe
    $link.WorkingDirectory = $game
    $link.IconLocation = "$exe,0"
    $link.Save()
    Write-Host $done
} catch {
    Write-Host ("Error: " + $_.Exception.Message) -ForegroundColor Red
    if ($Host.Name -eq "ConsoleHost") { Read-Host "Press Enter to close" | Out-Null }
    exit 1
}
