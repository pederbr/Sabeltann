#!/bin/zsh
# Sets up Kaptein Sabeltann - Grusomme Gabriels forbannelse on an Apple Silicon Mac.
# Usage: ./install.command [path to InstallKapteinSabeltann.exe on your disc]
#        ./install.command --update     (or update.command: updates an installed game and keeps your saves)
set -eu
HERE="${0:A:h}"
NAME="${SABELTANN_NAME:-Kaptein Sabeltann}"
APP="${SABELTANN_APP:-$HOME/Applications/$NAME.app}"
CMD="/Applications/Whisky.app/Contents/Resources/WhiskyCmd"
WINE_ROOT="$HOME/Library/Application Support/com.isaacmarovitz.Whisky/Libraries/Wine"
GAME="drive_c/Program Files (x86)/Artplant/Kaptein Sabeltann - Grusomme Gabriels forbannelse"
fail() { print -u2 "\nError: $1"; exit 1 }
patch_file() {
  perl -e 'open F,"+<",$ARGV[0] or die; binmode F; open P,"<",$ARGV[1] or die; while(<P>){my($o,$h)=split; seek F,$o,0; print F pack("H*",$h)} close F or die' "$1" "$2"
}
sha() { shasum -a 256 "$1" | cut -c1-64 }

[[ -x "$CMD" ]] || fail "Whisky is not installed in /Applications."
[[ -x "$WINE_ROOT/bin/wine64" ]] || fail "Open Whisky once and let it finish its setup, then run this again."
export PATH="$WINE_ROOT/bin:$PATH" WINEDEBUG=-all WINEESYNC=1 WINEMSYNC=1

if [[ "${1:-}" == --update ]]; then
  [[ -f "$APP/Contents/MacOS/sabeltann" ]] || fail "Could not find $APP. Use install.command to install the game."
  P="$(sed -n 's/^export WINEPREFIX="\(.*\)"$/\1/p' "$APP/Contents/MacOS/sabeltann")"
  export WINEPREFIX="${P/#\$HOME/$HOME}"
  cd "$WINEPREFIX/$GAME" || fail "Could not find the installed game."
  [[ -z "$(lsof -t Sabeltann.exe 2>/dev/null)" ]] || fail "The game is running. Save and quit it, then run this again."
  # The update does not touch the saves. This copy is just in case.
  for d in "$WINEPREFIX"/drive_c/users/*/AppData/Roaming/Sabeltann2(N/); do
    B="$HOME/Documents/$NAME saves/$(date +%Y-%m-%d_%H.%M.%S)"
    mkdir -p "$B"; cp -Rp "$d/" "$B/"
    print "Copied your saves to $B"
  done
else
  [[ -e "$APP" ]] && fail "The game is already installed ($APP). Use update.command to update it."
  "$CMD" list | grep -qF "| $NAME " && fail "Whisky already has a bottle called '$NAME'. Delete it in Whisky first (this deletes its saves)."
  SETUP="${1:-}"
  if [[ -z "$SETUP" ]]; then
    for f in "$HERE/.."/InstallKapteinSabeltann.exe(N) /Volumes/*/InstallKapteinSabeltann.exe(N); do SETUP="$f"; break; done
  fi
  [[ -f "$SETUP" ]] || fail "Insert your game disc, or give the path to InstallKapteinSabeltann.exe."

  print "Creating a Whisky bottle..."
  "$CMD" create "$NAME" >/dev/null
  export WINEPREFIX="$("$CMD" shellenv "$NAME" | sed -n 's/^export WINEPREFIX="\(.*\)"$/\1/p')"
  [[ -d "$WINEPREFIX" ]] || fail "Could not find the new bottle."
  wine64 wineboot --init >/dev/null 2>&1; wineserver -w
  wine64 winecfg /v winxp64 >/dev/null 2>&1
  print "Installing the game from your disc..."
  wine64 "$SETUP" /VERYSILENT /SP- /SUPPRESSMSGBOXES /NORESTART >/dev/null 2>&1
  cd "$WINEPREFIX/$GAME" || fail "The game's installer did not finish."
fi

print "Creating the launcher..."
[[ "$(sha StartGame.exe)" == 8c617ce21bfb4aa03999bcc055da771b4a4cb10688c6b63332fbd3231c3cb988 ]] || fail "This is a different edition of the game, which this kit does not know."
{ cat "$HERE/../src/launcher-stub.bin"; tail -c +81921 StartGame.exe | head -c 797467 } > Sabeltann.new

print "Applying the graphics fix..."
/usr/bin/perl "$HERE/speed-up-3d.pl" Sabeltann.new "$HERE/shockwave3d.patch" || print "Note: the graphics fix was skipped. The picture may be choppy."
mv -f Sabeltann.new Sabeltann.exe

X="Xtras/SWADCmpr.x32"
if [[ "$(sha "$X")" == fa4470adf6f73ffda9e9bdf7f8141a18f8925eaf48a0f37d93e98a68b0e2ed92 ]]; then
  print "The loading fix is already in place."
elif [[ "$(sha "$X")" == dd75853f47a8930b523a19842e1391e10a81aabb4baa56ece6fc0e476b2d9aea ]]; then
  print "Applying the loading fix..."
  chmod u+w "$X"; cp "$X" "$X.original"
  patch_file "$X" "$HERE/swadcmpr.patch"
  [[ "$(sha "$X")" == fa4470adf6f73ffda9e9bdf7f8141a18f8925eaf48a0f37d93e98a68b0e2ed92 ]] || fail "The loading fix did not apply correctly."
else
  print "Note: unknown version of $X, so the loading fix was skipped. Loading may be slow."
fi

SOUND=""
DS="$WINE_ROOT/lib/wine/i386-windows/dsound.dll"
if [[ "$(sha "$DS")" == 7c67f0ba10ad27e934dd8e69a7e4b64a4be7d1d61a09a0e0d05a41eed489d05c ]]; then
  print "Applying the sound fix..."
  rm -f dsound.dll; cp "$DS" dsound.dll; chmod u+w dsound.dll
  patch_file dsound.dll "$HERE/dsound.patch"
  [[ "$(sha dsound.dll)" == bd11b9c22caf4401ab588065116dee0513e97e08a16870c39c271221cd9c7422 ]] || fail "The sound fix did not apply correctly."
  SOUND='export WINEDLLOVERRIDES="dsound=n,b"'
else
  print "Note: unknown Wine version, so the sound fix was skipped. Sound may be choppy."
fi

mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
# The game exits with 77 when it wants to start again with new display settings.
cat > "$APP/Contents/MacOS/sabeltann" <<X
#!/bin/zsh
export PATH="$WINE_ROOT/bin:\$PATH"
export WINEPREFIX="$WINEPREFIX"
export WINEDEBUG=fixme-all WINEESYNC=1 WINEMSYNC=1 SABELTANN_RESTART=1
$SOUND
cd "\$WINEPREFIX/$GAME" || exit 1
while wine64 Sabeltann.exe > "\$HOME/Library/Logs/KapteinSabeltann.log" 2>&1; [ \$? = 77 ]; do :; done
X
chmod +x "$APP/Contents/MacOS/sabeltann"
cat "$HERE/icon.icns" > "$APP/Contents/Resources/icon.icns"
cat > "$APP/Contents/Info.plist" <<X
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleName</key><string>$NAME</string>
<key>CFBundleIdentifier</key><string>local.${${NAME:l}// /-}</string>
<key>CFBundleExecutable</key><string>sabeltann</string>
<key>CFBundleIconFile</key><string>icon</string>
<key>CFBundlePackageType</key><string>APPL</string>
</dict></plist>
X
touch "$APP"   # makes Finder and the Dock notice the new icon
# Early versions had a separate app for the settings. Remove it if it is ours.
for OLD in "${APP:h}/$NAME Options.app" "${APP:h}/$NAME Settings.app"; do
  if grep -qsE 'Sabeltann.exe (make-)?options' "$OLD/Contents/MacOS/sabeltann"; then
    rm -f "$OLD/Contents/MacOS/sabeltann" "$OLD/Contents/Info.plist"
    rmdir "$OLD/Contents/MacOS" "$OLD/Contents" "$OLD" 2>/dev/null || true
  fi
done

if [[ "${1:-}" == --update ]]; then print "\nUpdated! Your saves and settings are unchanged."
else print "\nDone! Open '$NAME' from ${APP:h} (or Spotlight). Loading takes about half a minute."; fi
print "To play in a window or change the keys, move the mouse to the top of the screen in the game."
