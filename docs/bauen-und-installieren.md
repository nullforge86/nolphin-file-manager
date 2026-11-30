[Startseite](../README.md) | [Der rechte Arbeitsbereich →](arbeitsbereich.md)

# Bauen und Installieren

## Voraussetzungen

Nolphin läuft nur unter Linux und ist auf Linux Mint mit Cinnamon zugeschnitten.

* Meson (ab 0.64), Ninja und ein C-Compiler mit C11
* GTK3, GLib, GIO, GVfs, VTE 2.91
* optional: XApp (abschaltbar mit `-Dxapp=disabled`), cinnamon-desktop (`-Dcinnamon_desktop=disabled`), libexif, exempi
* zur Laufzeit, je nach Funktion: `zip`/`unzip`, `tar`, `7z`, `zstd`, `lz4`, `xz`, `git`, `gh` (nur für den GitHub-Reiter), `gpg`, `getfacl`/`setfacl`, `rsync`, `pdfinfo`/`pdftocairo` aus `poppler-utils`, `gst-discoverer-1.0` aus `gstreamer1.0-tools`, für den Handy-Austausch `openssl` und `glib-networking`

Welche Pakete das unter Mint genau sind, steht in [Abhängigkeiten](DEPENDENCIES.md).

## Bauen und testen

```bash
meson setup build
ninja -C build
meson test -C build
```

## Handy-App bauen (optional)

Für den Handy-Austausch gibt es eine kleine Android-App. Wenn sie mitinstalliert werden soll, baust du sie **vor** dem Installieren:

```bash
../nolphin-handy/build.sh
```

Dafür brauchst du ein JDK und das Android-SDK (`ANDROID_HOME`, sonst `~/Android/Sdk`). Ohne App gibt es keinen Handy-Austausch, den früheren Weg über den Browser des Handys gibt es nicht mehr. Alles andere in Nolphin funktioniert ohne sie. Die App ist ein eigenes Projekt (`../nolphin-handy`, auf GitHub kaysiebke-cell/nolphin-handy), mehr dazu in dessen README.

## Installieren

```bash
sudo ninja -C build install
```

## Debian-Paket bauen (Linux Mint 22.3 / Ubuntu 24.04)

Gebaut wird **ein einziges Paket `nolphin`**. Darin stecken Programm, Daten, Übersetzungen, die Bibliothek `libnolphin-extension` und ihre Typelib. Entwicklerdateien (Header, `.pc`, `.gir`) fehlen absichtlich, damit das Paket keine `-dev`-Pakete auf das System zieht.

**Bau das Paket nur auf Linux Mint.** Die Cinnamon-Bibliothek heißt bei Mint `libcinnamon-desktop4` (Version 6.6), bei Ubuntu `libcinnamon-desktop4t64` (6.0). Ein unter Ubuntu gebautes Paket verlangt auf Mint die ältere Ubuntu-Bibliothek. apt ersetzt dann die Cinnamon-Bibliothek, und der Desktop startet nicht mehr. Deshalb bricht `debian/rules` ab, sobald `libcinnamon-desktop4t64` installiert ist, und `debian/check-depends` lehnt jedes Paket ab, das `-dev`-Pakete oder die Ubuntu-Variante von Cinnamon voraussetzt.

```bash
sudo apt install devscripts equivs
sudo mk-build-deps -i -r debian/control     # Build-Abhängigkeiten aus debian/control
dpkg-buildpackage -us -uc -b                # ohne Tests: DEB_BUILD_OPTIONS=nocheck
utils/paket-pruefen.sh ../nolphin_*_amd64.deb   # prüft nur, ändert nichts
sudo apt install ../nolphin_*_amd64.deb     # erst, wenn die Prüfung "keine Risiken" meldet
```

`utils/paket-pruefen.sh` zeigt Mint-Version, Ubuntu-Basis und Architektur, die Felder `Depends`, `Conflicts`, `Breaks`, `Replaces` und `Provides`, Dateien, die bereits einem anderen Paket gehören, und was `apt-get -s install` vorhat. Würde apt dabei Teile des Desktops anfassen (Cinnamon, Muffin, GTK, GLib, XApp) oder andere Pakete entfernen, meldet das Skript ein Risiko und endet mit Rückgabewert 1.

Das Paket installiert nach `/usr/bin/nolphin`, `/usr/lib/<Architektur>/nolphin/` und `/usr/share/nolphin/`, dazu das Schema `org.nolphin.gschema.xml`. Ältere, aufgeteilte Pakete (`nolphin-data`, `libnolphin-extension1`, `libnolphin-extension-dev`, `gir1.2-nolphin-3.0`, `nolphin-dbg`) ersetzt apt dabei von selbst.

Entfernen geht mit `sudo apt remove nolphin`. Deine Einstellungen in dconf und die Dateien in deinem persönlichen Ordner bleiben dabei liegen.

---

[Weiter: Der rechte Arbeitsbereich →](arbeitsbereich.md)
