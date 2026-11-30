[Startseite](../README.md) | [Nolphin und Nemo](nolphin-und-nemo.md)

# Nolphin als Nemo-Ersatz einrichten

Diese Anleitung zeigt, wie Nolphin auf Linux Mint mit Cinnamon die Aufgaben von Nemo übernimmt: die Symbole auf dem Desktop und die Rolle als Standard-Dateimanager. Nemo bleibt dabei installiert.

## Warum Nemo installiert bleibt

Das Paket `cinnamon` hängt fest von `nemo` ab:

```bash
apt-cache depends cinnamon | grep nemo
#   Hängt ab von: nemo
#   Hängt ab von: gir1.2-nemo-3.0
#   Hängt ab von: nemo-fileroller
```

`apt remove nemo` würde also auch `cinnamon` entfernen, und die grafische Oberfläche wäre weg. Deshalb bleibt Nemo auf dem System und erfüllt die Abhängigkeit. Mit den Einstellungen unten wird es nur nicht mehr aufgerufen.

## 1. Nolphin bauen und installieren

```bash
cd ~/nolphin-file-manager-master
meson setup build
ninja -C build
sudo ninja -C build install
```

Dabei landen unter anderem diese Dateien auf dem System:

- `/usr/local/bin/nolphin`
- `/usr/local/bin/nolphin-desktop`
- `/usr/local/share/applications/org.nolphin.FileManager.desktop`
- `/usr/local/share/applications/nolphin-autostart.desktop`
- `/usr/local/share/glib-2.0/schemas/org.nolphin.gschema.xml` (schon kompiliert)

Installierst du stattdessen das Debian-Paket (siehe [Bauen und Installieren](bauen-und-installieren.md)), liegen dieselben Dateien unter `/usr` statt unter `/usr/local`. Pass die Pfade in den folgenden Schritten dann entsprechend an.

## 2. Desktop-Symbole: Nolphin statt Nemo

```bash
# Autostart-Eintrag von Nolphin dorthin kopieren, wo er beim Anmelden gelesen wird
mkdir -p ~/.config/autostart
cp ~/nolphin-file-manager-master/data/nolphin-autostart.desktop \
   ~/.config/autostart/nolphin-autostart.desktop

# Desktop-Symbole von Nemo abschalten (nur eine Einstellung, keine Deinstallation)
gsettings set org.nemo.desktop show-desktop-icons false
```

Ganz greift das erst nach dem nächsten Anmelden. Zum sofortigen Ausprobieren:

```bash
pkill -f nolphin-desktop
nohup /usr/local/bin/nolphin-desktop >/tmp/nolphin-desktop.log 2>&1 &
disown
```

## 3. Standard-Dateimanager: Nolphin statt Nemo

```bash
xdg-mime default org.nolphin.FileManager.desktop inode/directory application/x-directory
```

Ob es geklappt hat, zeigt `gio open ~`: Jetzt sollte Nolphin aufgehen.

## 4. Von Hand: angeheftete Symbole in Leiste und Menü

Ein in der Leiste angeheftetes Nemo-Symbol zeigt weiter auf `nemo.desktop`. Das steht in einer Datei, die Cinnamon selbst verwaltet, zum Beispiel `~/.config/cinnamon/spices/grouped-window-list@cinnamon.org/<instanz>.json`. Am einfachsten löst du das alte Symbol per Rechtsklick ▸ „Lösen“ und heftest danach Nolphin an.

## 5. Zurück zum alten Zustand

Falls etwas nicht funktioniert: Mit Strg+Alt+F3 kommst du auf eine reine Textkonsole, die Cinnamon nicht braucht. Dort anmelden und eingeben:

```bash
gsettings set org.nemo.desktop show-desktop-icons true
rm ~/.config/autostart/nolphin-autostart.desktop
xdg-mime default nemo.desktop inode/directory application/x-directory
```

Strg+Alt+F1 (oder F2) bringt dich zurück zur grafischen Oberfläche. Da Nemo nie deinstalliert war, ist damit alles wieder wie vorher. Nur wenn das Nemo-Paket selbst beschädigt sein sollte, hilft:

```bash
sudo apt install --reinstall nemo nemo-data nemo-fileroller
```

## Für Entwickler: Arbeitsbereich auf dem Desktop

Beim ersten Versuch zeigte `nolphin-desktop` die rechte Vorschau- und Eigenschaftenleiste des normalen Fensters mit auf dem Desktop an. Der Grund: Das Desktop-Fenster (`NolphinDesktopWindow`) erbt vom normalen Fenster (`NolphinWindow`) und bekam so auch dessen Vorschauleiste, die standardmäßig eingeblendet wird.

Behoben ist das in `src/nolphin-window.c`, Funktion `nolphin_window_constructed()`:

```c
if (!NOLPHIN_IS_DESKTOP_WINDOW (window)) {
    nolphin_window_set_show_preview (window,
                                     g_settings_get_boolean (nolphin_window_state,
                                                              NOLPHIN_WINDOW_STATE_START_WITH_PREVIEW));
}
```

Wer einen älteren Stand installiert hat, baut neu und installiert noch einmal (Schritt 1), damit die Korrektur in `nolphin-desktop` ankommt.
