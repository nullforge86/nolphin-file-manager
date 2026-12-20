![Nolphin Dateimanager: zwei Fenster mit Registerband, links mit Dateivorschau, rechts mit den GID-Projekten, in der Mitte das Nolphin-Symbol. Darunter der Satz: Die Funktion kommt zu dir – nicht umgekehrt.](ressourcen/bilder/titelbild.png)

# Nolphin

Nolphin ist ein Dateimanager für Linux Mint mit Cinnamon. Er läuft auch unter XFCE und MATE. Entstanden ist er aus Nemo 6.7.7 und ist wie dieser in C mit GTK3 geschrieben.

Oben im Fenster liegt ein **Registerband** mit den Reitern Start, Teilen, Ansicht und Werkzeuge statt voller Menüs. Rechts neben den Dateien sitzt ein fester **Arbeitsbereich** für Vorschau, Eigenschaften, Archive, Git und die übrigen Werkzeuge. Das Terminal öffnet sich in einem eigenen Fenster.

Titelleiste, Fensterknöpfe, Farben und Symbole übernimmt Nolphin aus deinem Theme. Stellst du in den Systemeinstellungen ein anderes Theme ein, zieht Nolphin mit.

> **Hinweis:** Nolphin ist ein unabhängiges Open-Source-Projekt. Mit Linux Mint hat es offiziell nichts zu tun.

## Die Idee hinter Nolphin

**Die Funktion kommt zur Datei, nicht umgekehrt.**

Wer viel mit technischen Dateien arbeitet, springt ständig zwischen Dateimanager, Terminal und kleinen Hilfsprogrammen hin und her. Nolphin holt diese Werkzeuge ins Hauptfenster. Die Dateiansicht bleibt stehen, und das Werkzeug, das du gerade brauchst, öffnet sich rechts daneben.

Dabei gelten drei Regeln:

- **Nichts vortäuschen.** Fehlt ein Hilfsprogramm, sagt Nolphin das, statt so zu tun, als ginge es trotzdem.
- **Die Bedienung bleibt vertraut.** Wer Nemo oder den Windows-Explorer kennt, findet sich schnell zurecht.
- **Fertig ist, was belegt ist.** „Umgesetzt“ heißt: im Code vorhanden. „Getestet“ heißt: von den automatischen Tests abgedeckt.

![Nolphin: oben das Registerband, links die Orte, in der Mitte die Dateien des Ordners „Bilder“, rechts der Arbeitsbereich mit der Vorschau und ganz rechts die schmale Symbolleiste](ressourcen/bilder/uebersicht.png)

## Installation und Start

| Weg | Befehl |
|---|---|
| Debian-Paket bauen und installieren (Linux Mint 22) | `dpkg-buildpackage -us -uc -b`, danach `sudo apt install ../nolphin_*_amd64.deb` |
| Aus dem Quellcode bauen | `meson setup build && ninja -C build` |
| Ohne Installation ausprobieren | nach dem Bauen direkt aus dem Build-Ordner starten, siehe unten |

Aus dem Build-Ordner startest du Nolphin so:

```bash
meson setup build
ninja -C build
env GSETTINGS_SCHEMA_DIR="$(pwd)/build/libnolphin-private" \
    LD_LIBRARY_PATH="$(pwd)/build/libnolphin-extension" \
    ./build/src/nolphin
```

Bau das Debian-Paket nur auf Linux Mint. Vor dem Installieren prüft `utils/paket-pruefen.sh`, ob apt dabei etwas am Desktop ändern würde. Was du dafür brauchst und wie die Prüfung abläuft, steht in der [Installationsanleitung](dokumentation/benutzerhandbuch/installation.md).

## Was Nolphin kann und wie weit es ist

Nolphin ist noch in Entwicklung. Funktionen können sich noch ändern, und nicht alles ist gleich gut geprüft. Was umgesetzt und was getestet ist, steht im [Entwicklungsstand](dokumentation/entwicklung/entwicklungsstand.md).

- **Registerband:** Start, Teilen, Ansicht und Werkzeuge. Abschnitte wie „Zwischenablage“ stehen als ein Knopf im Band und zeigen ihre Befehle an Ort und Stelle. Die Reiter **Archiv** und **Git** erscheinen nur, wenn sie passen. Das Seltene liegt im **☰ Menü**, die klassische Menüleiste zeigt **Alt** kurz an.
- **Arbeitsbereich (F11):** Vorschau, Eigenschaften, Archive, Git, DEB-Ersteller, Massenumbenennung und alle Werkzeuge öffnen sich an derselben Stelle rechts neben den Dateien. Am rechten Fensterrand öffnet eine schmale Symbolleiste die häufigen Werkzeuge mit einem Klick.
- **Terminal (F4):** ein eigenes Fenster im aktuellen Ordner, auf Wunsch mit mehreren Reitern.
- **Gruppieren wie im Windows-Explorer:** nach Datum (Heute, Gestern, Diese Woche … Älter), Anfangsbuchstabe, Größe oder Typ, in der Listen-, Symbol- und Kompaktansicht. Gruppen lassen sich einklappen. Nolphin merkt sich die Wahl für jeden Ordner, Downloads ist von Anfang an nach Datum gruppiert.
- **GID-Projekte:** Deine Projektordner stehen in der Seitenleiste. Ein Klick zeigt die `README.md` rechts an, so wie GitHub sie darstellt.
- **Vorschau mit Medieninfos:** Bilder, PDF (Titel, Autor, Seiten), Video und Audio (Dauer, Codec, Auflösung). Sterne, Tags und Kommentar vergibst du direkt im Info-Panel.
- **Git im Dateimanager:** Symbole an den Dateien und eine Git-Seite vom schnellen Commit bis zu Branches, Konflikten und GitHub über `gh`.
- **Archive:** packen, entpacken, prüfen und im Archiv-Manager direkt ändern.
- **Handy-Austausch:** **Teilen → Handy-Austausch** zeigt einen QR-Code. Die App [Nolphin Handy](https://github.com/kaysiebke-cell/nolphin-handy), ein eigenes, optionales Projekt, verbindet sich damit verschlüsselt mit genau diesem PC. Dateien gehen in beide Richtungen.
- **Werkzeuge:** Ordner abgleichen (löscht nie), Regeln anwenden, Duplikate finden, Versionen einer Datei sichern, Massenumbenennung und Stapelverarbeitung. Jedes Werkzeug zeigt erst eine Vorschau.
- **Suche** mit UND, ODER, NICHT, exakten Namen, Platzhaltern und regulären Ausdrücken.
- **Mehrere Bereiche:** bis zu vier in einem Fenster. Arbeitsbereiche speichern Reiter, Teilung und Fenstergröße unter einem Namen.
- **Sicherheit:** Prüfsummen, GPG-Verschlüsselung und ACL-Verwaltung.
- **DEB-Pakete bauen**, ohne dass `dpkg-deb` installiert sein muss.
- **CAD und 3D:** Nolphin erkennt STL, STEP, FreeCAD `.FCStd` und weitere Formate.
- **Hilfe (F1):** 21 Themen mit Bildern, Tabellen und Suche, direkt im Hauptbereich.
- **Was von Nemo bleibt:** Reiter, Symbol-, Listen- und Kompaktansicht, Fortschrittsanzeige, Rückgängig und der Netzwerkzugriff über GVfs.

## Zusätzliche Programme

Nolphin läuft auch ohne diese Programme. Fehlt eines, ist die passende Funktion ausgegraut oder sagt, was fehlt. Unter **Werkzeuge → System → Diagnose** siehst du, was auf deinem Rechner gefunden wurde.

| Funktion | Programm | Paket unter Linux Mint |
|---|---|---|
| Archive | `zip`, `unzip`, `7z`, `zstd`, `lz4`, `xz` | `zip unzip p7zip-full zstd lz4 xz-utils` |
| Git und GitHub | `git`, `gh` | `git gh` |
| PDF-Vorschau | `pdfinfo`, `pdftocairo` | `poppler-utils` |
| Video- und Audio-Infos | `gst-discoverer-1.0` | `gstreamer1.0-tools` |
| Ordner abgleichen | `rsync` | `rsync` |
| Verschlüsseln | `gpg` | `gnupg` |
| Zugriffsrechte (ACL) | `getfacl`, `setfacl` | `acl` |
| Handy-Austausch | `openssl`, TLS für GIO | `openssl glib-networking` |

Die vollständige Liste mit allen Bibliotheken steht unter [Abhängigkeiten](dokumentation/entwicklung/abhaengigkeiten.md).

## Datenschutz

Nolphin arbeitet auf deinem Rechner. Ein Benutzerkonto braucht es nicht, und von sich aus schickt es nichts ins Internet.

- Der **Handy-Austausch** läuft nur, wenn du ihn startest, nur im lokalen Netz und nur verschlüsselt.
- Die **GitHub-Funktionen** der Git-Seite laufen über `gh` und nur, wenn du sie aufrufst.
- Den **Fehlerbericht** speichert Nolphin als Datei auf deinem Rechner. Ob du ihn weitergibst, entscheidest du.

Einstellungen liegen in dconf unter `org.nolphin`, gesicherte Versionen und andere Daten unter `~/.local/share/nolphin`.

## Hilfe und Dokumentation

Die Hilfe findest du auch direkt im Programm unter **F1** oder **☰ Menü → Hilfe**.

**Benutzerhandbuch**

- [Installation](dokumentation/benutzerhandbuch/installation.md)
- [Willkommen bei Nolphin](dokumentation/benutzerhandbuch/01-ueberblick.md), mit einer Übersicht aller 21 Hilfethemen
- [Dateien verwalten](dokumentation/benutzerhandbuch/02-dateien.md)
- [Der rechte Arbeitsbereich](dokumentation/benutzerhandbuch/arbeitsbereich.md)
- [Funktionen im Detail](dokumentation/benutzerhandbuch/funktionen.md)
- [Einstellungen](dokumentation/benutzerhandbuch/17-einstellungen.md)
- [Tastenkürzel](dokumentation/benutzerhandbuch/19-tastenkuerzel.md)
- [Handy-Austausch](dokumentation/benutzerhandbuch/21-handy-austausch.md)
- [Andere Desktops: XFCE und MATE](dokumentation/benutzerhandbuch/andere-desktops.md)
- [Nolphin und Nemo](dokumentation/benutzerhandbuch/nolphin-und-nemo.md)
- [Nolphin als Nemo-Ersatz einrichten](dokumentation/benutzerhandbuch/nemo-ersatz-einrichten.md)
- [Fehler melden](dokumentation/benutzerhandbuch/fehler-melden.md)

**Konzepte**

- [Handy-Austausch: Analyse](dokumentation/konzepte/handy-austausch-analyse.md)
- [Handy-Austausch: Schnittstelle](dokumentation/konzepte/handy-austausch-api.md)

**Aufbau des Programms**

- [Projektaufbau](dokumentation/README.md)
- [Abhängigkeiten](dokumentation/entwicklung/abhaengigkeiten.md)
- [Entwicklungsstand](dokumentation/entwicklung/entwicklungsstand.md)
- [Änderungsprotokoll](dokumentation/entwicklung/aenderungsprotokoll.md)

## Herkunft

Nolphin startete als Quellstand von **Nemo 6.7.7**, das selbst aus Nautilus 3.4 hervorgegangen ist. Danach wurde es umbenannt, umgebaut und Stück für Stück erweitert. Wer an Nemo und Nautilus mitgearbeitet hat, steht in [AUTHORS](AUTHORS) und [THANKS](THANKS).

## Mitmachen

Rückmeldungen helfen dabei zu verstehen, was schon gut funktioniert und wo noch etwas fehlt. Fehler und Wünsche kannst du als [Issue](https://github.com/nullforge86/nolphin-file-manager/issues/new/choose) melden. Was in einen guten Fehlerbericht gehört, steht unter [Fehler melden](dokumentation/benutzerhandbuch/fehler-melden.md).

## Lizenz

Nolphin steht unter der **GPL-2.0-or-later**, siehe [COPYING](COPYING). Die Bibliothek `libnolphin-extension` steht unter der LGPL, siehe [COPYING.LIB](COPYING.LIB) und [COPYING.EXTENSIONS](COPYING.EXTENSIONS).
