# Projektaufbau

Nolphin ist ein Dateimanager in C (C11) mit GTK3. Gebaut wird mit Meson und Ninja. Der Code stammt aus Nemo 6.7.7, alles ist in Nolphin umbenannt. Die eigenen Teile liegen in eigenen Dateien, damit sie sich vom übernommenen Nemo-Code gut unterscheiden lassen.

Aus dem Quellcode startest du Nolphin mit `meson setup build`, `ninja -C build` und dem Aufruf aus der [Installationsanleitung](benutzerhandbuch/installation.md). Nach der Installation steht der Befehl `nolphin` zur Verfügung.

## Ordner

```text
src/                    Programm: Fenster, Registerband, Ansichten, Arbeitsbereich und seine Seiten
libnolphin-private/     interne Bibliothek: Dateien, Archive, Prüfsummen, ACL, GPG, Git, CAD, Einstellungen
libnolphin-extension/   Schnittstelle für Erweiterungen (LGPL)
eel/                    Hilfsfunktionen aus Nemo
gresources/             Beschreibungen der Oberfläche (Menüs, Dialoge, CSS)
data/                   Desktop-Dateien, D-Bus-Dienste, Symbole, Aktionen
files/                  mitgelieferte Aktionen unter /usr/share/nolphin
gtk-module/             GTK-Modul für die Vorschau in Dateidialogen anderer Programme
action-layout-editor/   Layout-Editor für Aktionen (Python)
search-helpers/         Hilfsprogramme für die Suche im Dateiinhalt
test/                   automatische Tests (Meson)
po/                     Übersetzungen
debian/                 Debian-Paket
utils/                  Hilfsskripte, etwa paket-pruefen.sh
dokumentation/          diese Dokumentation
  benutzerhandbuch/       Handbuch; die nummerierten Seiten sind zugleich die Hilfe (F1)
  entwicklung/            Entwicklungsstand, Änderungsprotokoll, Abhängigkeiten
  konzepte/               Handy-Austausch: Analyse und Schnittstelle
  nemo/                   Handbuchseiten und Beschreibungen aus Nemo (englisch)
ressourcen/bilder/      Bilder für README, Handbuch und Hilfe
```

## Einstiegspunkte

- **Fenster:** `src/nolphin-window.c` baut das Hauptfenster zusammen. Die klassischen Menüs und ihre Aktionen stehen in `src/nolphin-window-menus.c` und `gresources/nolphin-shell-ui.xml`.
- **Registerband und Symbolleiste rechts:** `src/nolphin-ribbon.c`. Reiter, Abschnitte und Knöpfe stehen dort als Tabellen. Jeder Knopf ruft eine vorhandene Aktion auf, deshalb gelten Tastenkürzel und Ausgrauen weiter.
- **Arbeitsbereich:** `src/nolphin-workspace-panel.c` verwaltet die Seiten rechts neben den Dateien. Größere Seiten haben eigene Dateien, zum Beispiel `nolphin-git-page.c`, `nolphin-versions.c`, `nolphin-sync.c`, `nolphin-rules.c`, `nolphin-duplicates.c`, `nolphin-deb-builder.c`, `nolphin-phone.c` und `nolphin-diagnostics.c`.
- **Ansichten:** `src/nolphin-view.c` ist die gemeinsame Grundlage, dazu `nolphin-list-view.c` mit `nolphin-list-model.c` (dort steckt das Gruppieren) und `nolphin-icon-view.c`.
- **Seitenleiste:** `src/nolphin-places-sidebar.c`, die GID-Projekte in `nolphin-gid-sidebar.c` und `nolphin-gid-projects.c`.
- **Markdown:** `src/nolphin-markdown-view.c` stellt die README der GID-Projekte und die Hilfe dar.
- **Hilfe (F1):** `src/nolphin-help.c` liest die nummerierten Seiten aus `dokumentation/benutzerhandbuch/` und die Bilder aus `ressourcen/bilder/`.
- **Terminal:** `src/nolphin-terminal.c`, ein eigenes Fenster mit VTE.
- **Handy-Austausch:** `src/nolphin-phone.c` (Seite im Arbeitsbereich), `nolphin-phone-server.c` (Server) und `nolphin-phone-tls.c` (Zertifikat).
- **Einstellungen:** das GSettings-Schema `org.nolphin` in `libnolphin-private/org.nolphin.gschema.xml`.

## Darstellung

Nolphin zeichnet keine eigene Titelleiste. Titelleiste und Fensterknöpfe kommen vom Fenstermanager, Farben und Symbole aus dem GTK-Theme und dem Symbolthema des Systems. Das Registerband nutzt nur die benannten Farben des Themes, feste Farbwerte gibt es dort nicht.

## Bauen, Testen, Paket

| Schritt | Befehl |
|---|---|
| Bauen | `meson setup build && ninja -C build` |
| Testen | `meson test -C build` |
| Debian-Paket | `dpkg-buildpackage -us -uc -b` |
| Paket prüfen | `utils/paket-pruefen.sh ../nolphin_*_amd64.deb` |

Die Hilfe wird nach `/usr/share/nolphin/help/` installiert, mit denselben Unterordnern wie im Projekt (`dokumentation/benutzerhandbuch/` und `ressourcen/bilder/`). So stimmen die relativen Bildpfade der Seiten auf GitHub und im Programm.

## Weitere Dokumente

Diese drei stammen aus Nemo und sind englisch. Sie beschreiben Innereien, die Nolphin unverändert übernommen hat.

| Thema | Dokument |
| ----- | -------- |
| Ziehen und Ablegen | [dnd.txt](nemo/dnd.txt) |
| Tastatur und Maus in den Ansichten | [key_mouse_navigation.txt](nemo/key_mouse_navigation.txt) |
| Ein- und Ausgabe | [nolphin-io.txt](nemo/nolphin-io.txt) |

Was sich wann warum geändert hat, steht im [Änderungsprotokoll](entwicklung/aenderungsprotokoll.md). Die Pakete, die Nolphin braucht, listet [Abhängigkeiten](entwicklung/abhaengigkeiten.md).

---

[Zurück zur README](../README.md)
