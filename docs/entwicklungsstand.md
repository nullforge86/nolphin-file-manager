[Startseite](../README.md) | [← Nolphin und Nemo](nolphin-und-nemo.md) | [Projektstruktur →](projektstruktur.md)

# Entwicklungsstand

Nolphin ist in Entwicklung. Funktionen können sich noch ändern, und nicht alles ist gleich gut geprüft. Diese Seite trennt deshalb, was im Code steht, von dem, was tatsächlich getestet wurde.

## Umgesetzt

* [x] Dateiverwaltung auf Basis von Nemo mit Reitern, geteilter Ansicht (bis zu vier Bereiche) und allen Ansichten
* [x] Rechter Arbeitsbereich, in dem die Panels wechseln
* [x] Vorschau und Info-Panel mit Sternen, Tags und Kommentar
* [x] PDF-, Audio- und Video-Informationen über `pdfinfo`, `pdftocairo` und `gst-discoverer-1.0`
* [x] Eigenschaften im Arbeitsbereich
* [x] Eingebautes Terminal (F4) mit mehreren Reitern
* [x] Archive packen und entpacken, Archiv-Manager
* [x] Fortschrittsfenster mit Pause und Abbruch auch für Archiv- und Git-Vorgänge (Klonen, Pull, Push, Synchronisieren); ein abgebrochenes Packen löscht das halbe Archiv wieder
* [x] DEB-Paket-Ersteller
* [x] Massenumbenennung
* [x] Erkennung von CAD- und 3D-Dateien (STL, STEP, FCStd und weitere)
* [x] Git-Symbole an den Dateien
* [x] Git-Seite im Arbeitsbereich mit den Reitern Schnell, Änderungen, Verlauf, Branches, Server, Tags, Konflikte und GitHub (über `gh`)
* [x] Prüfsummen, GPG, ACL
* [x] Papierkorb-Automatik
* [x] Gespeicherte Dateiauswahlen
* [x] Arbeitsbereiche, die letzte Sitzung wird gemerkt
* [x] Gehe zu: Verlauf, häufig besuchte Orte, Reiter
* [x] Synchronisation über `rsync`, Regeln, Duplikatsuche, Versionen
* [x] Diagnose mit Protokoll, Systeminformationen, Plugin-Status und Fehlerbericht
* [x] Einstellungen exportieren, importieren, zurücksetzen
* [x] Läuft unter XFCE und MATE, weil die Bibliotheken und Schemas von Cinnamon optional sind (siehe [Andere Desktops](andere-desktops.md))
* [x] Seitenleiste sieht unter Mint-Y und Mint-X wieder aus wie bei Nemo, Mindestbreite 140 Pixel wie bei Nemo
* [x] Ein einziges Debian-Paket `nolphin`, das nur gegen die Bibliotheken von Mint gebaut wird und keine `-dev`-Pakete verlangt (siehe [Bauen und Installieren](bauen-und-installieren.md))
* [x] GID-Projekte: Projektliste in der Seitenleiste, README im Arbeitsbereich in der Darstellung von GitHub (Tabellen, Aufgabenlisten, lokale Bilder, eine Auswahl an HTML), Navigation durch verlinkte Markdown-Dateien mit Zurück, Vor und Brotkrumen
* [x] Handy-Austausch, **nur verschlüsselt und nur mit der Handy-App** (Details unten)
* [x] Handy-App für Android als optionale Erweiterung (Details unten)

### Handy-Austausch am PC

Datei ▸ Handy ▸ Austausch öffnen … startet einen eigenen Server mit TLS. Er hört auf allen privaten Netzen, also auch auf einem USB-Kabelnetz (USB-Tethering), und nimmt dessen Adresse zuerst, wenn das Kabel steckt. In der Seitenleiste stehen „Handy“ und „Vom Handy“, ein grüner Punkt zeigt die verbundene App. Das Zertifikat erstellt Nolphin selbst, für jeden Schlüssel neu, und sein Fingerabdruck steht im QR-Code, den die App prüft. Es gibt feste Ordner: `~/Handy` für Dateien zum Handy und `~/Handy/Vom Handy` für Dateien vom Handy. Dateien gehen aufs Handy, indem du sie auf „Handy“ ziehst oder „An Handy senden“ wählst. Den Weg über den Browser des Handys und die Webseite dafür gibt es nicht mehr. Am PC braucht das `openssl` und `glib-networking`. Fehlt eines davon, startet der Austausch nicht, eine unverschlüsselte Ausweichlösung gibt es nicht.

**Automatisch getestet** (`meson test`, 26 von 26, Stand 13. Oktober 2026): echte TLS-Verbindungen mit Prüfung des Fingerabdrucks, eine Klartext-Anfrage bekommt keine Antwort, Schlüssel- und Zertifikatwechsel, Wiederaufnahme nach einem Neustart, Größe des QR-Codes. Zwei absichtlich eingebaute Fehler hat der Test jeweils erkannt.

**Am echten Handy bestätigt** (Android 14): verschlüsselt verbinden, eine Datei vom PC laden, eine Datei und einen Ordner mit Unterordner zum PC senden.

### Handy-App

Die App ist ein eigenes Projekt, [`nolphin-handy`](https://github.com/kaysiebke-cell/nolphin-handy). Der Stand hier bezieht sich auf Version 4.27 vom 13. Oktober 2026.

**Am echten Handy geprüft:** Verbinden mit dem Scanner der App, der auch schräg gehaltene Codes liest. Ein falscher Fingerabdruck und alte Links werden mit einer deutlichen Meldung abgelehnt. Dateien und Ordner mit Unterordnern lassen sich an den PC senden, eine Datei vom PC laden. Im Dateimanager funktionieren Kopieren, Verschieben, Umbenennen, Löschen, ZIP packen und entpacken, Umbenennen mehrerer Dateien mit Vorschau, die Speicheranalyse (Hauptspeicher und SD-Karte) und der Papierkorb (Hauptspeicher und SD-Karte, Zurückholen und Leeren).

**Nur am PC automatisch getestet** (`nolphin-handy/test.sh`): der QR-Leser mit 181 Prüfungen, darunter starke Schräglage mit Mauszeiger auf dem Code und ein künstlich verwischtes Testbild. Dazu Link-Prüfung (55), Fingerabdruck-Prüfung der App (16), die App-Seite gegen den echten Nolphin-Server (7), Dateioperationen (60), Sortierung (22), ZIP und Umbenennen (52), Speicheranalyse (39) und Papierkorb (39).

**Nicht am Handy geprüft:** ob die Scanner-Apps anderer Hersteller `nolphin://`-Links weitergeben (der Scanner von Xiaomi gibt nichts an die App zurück und wird deshalb nicht benutzt), das automatische Leeren des Papierkorbs nach 30 Tagen und der helle Modus der Fenster für Speicheranalyse und Papierkorb. Die Oberfläche selbst ist nicht automatisch getestet.

Die Verbindung ist verschlüsselt. Wer den QR-Code sieht, kann sich aber verbinden, bis der Zugang widerrufen wird.

## Teststand

Im Projekt sind derzeit 26 Meson-Tests angelegt. Der letzte Lauf, der hier festgehalten ist, war am 13. Oktober 2026: `meson test` meldete 26 von 26 bestanden. Den Build ohne `cinnamon-desktop` und `xapp` hat zuletzt der Lauf vom 11. Oktober 2026 geprüft, damals ebenfalls ohne Fehler.

Seitdem ist Folgendes dazugekommen, ohne dass ein vollständiger Testlauf in der Doku festgehalten wurde: der Test der Fortschrittsanzeige (`Tool progress test`, 26. Oktober), die Git-Seite, die Terminal-Reiter und die Navigation auf der GID-Seite. Für die Git-Seite, die Terminal-Reiter und die GID-Navigation gibt es noch keine automatischen Tests.

Was die Tests abdecken, im Überblick:

* Archive, Archiv-Manager, Fortschrittsanzeige, CAD-Erkennung, Prüfsummen, Verschlüsselung, ACL, Git und Git-Symbole, Papierkorb, gespeicherte Auswahlen, Metadaten, Medieninformationen, Suchausdrücke
* der eigene Thumbnailer, die Wahl des Desktop-Schemas und der Symbol-Ersatz, der auch prüft, dass jeder im Quellcode benutzte `xsi`-Name in der Ersatzliste steht (siehe [Andere Desktops](andere-desktops.md)). Der Schema-Test prüft gegen die auf dem Rechner installierten Schemas und überspringt Fälle, deren Schemas fehlen.
* der Markdown-Renderer (Tabellen, Aufgabenlisten, Listenebenen, Überschriften, HTML-Auswahl, Entities, lokale Bilder) und die Projektliste der GID-Projekte (Hinzufügen, Entfernen, Branch-Erkennung)
* der Handy-Austausch (siehe oben)

Die Tests Copy, Search Engine und Directory Async waren in Nemo Demo-Programme, die Argumente erwarteten oder endlos liefen. Heute sind es echte Tests: Kopieren in einen temporären Ordner, Namenssuche mit den Operatoren und Laden eines Ordners samt neu angelegter Datei.

Die Tests brauchen eine laufende grafische Sitzung, weil sie GTK benutzen. Fehlt der Bus für Barrierefreiheit, etwa in einer reinen Shell-Sitzung, bricht der Eel-Test wegen einer Warnung ab. Mit `NO_AT_BRIDGE=1 meson test -C build` läuft er durch. Beim Bau des Debian-Pakets laufen die Tests unter `xvfb-run`.

Für Synchronisation, Regeln, Duplikate und Versionen und für die Fensterfunktionen gibt es noch keine automatischen Tests.

---

[Weiter: Projektstruktur →](projektstruktur.md)
