![Nolphin File Manager – two windows, on the left with a file preview, on the right with the GID projects, the Nolphin icon in the middle. Below the slogan: The function comes to you – not the other way round.](docs/bilder/titelbild-en.png)

# Nolphin

**Ein Linux-Dateimanager für Linux Mint Cinnamon, der auch unter XFCE und MATE läuft. Rechts neben den Dateien sitzt ein fester Arbeitsbereich für Vorschau, Eigenschaften, Archive, Git und Paketbau, dazu kommt ein eingebautes Terminal im eigenen Fenster.**

Nolphin ist aus Nemo 6.7.7 entstanden (GTK3, C11), komplett in Nolphin umbenannt und um eigene Funktionen erweitert. Die Grundidee ist einfach: Die Dateiansicht bleibt stehen, und das Werkzeug, das du gerade brauchst, öffnet sich rechts daneben. Zusätzliche Fenster gibt es dafür nicht.

> **Hinweis:** Nolphin ist ein unabhängiges Open-Source-Projekt. Mit Linux Mint hat es offiziell nichts zu tun.

![Nolphin: links die Orte, in der Mitte die Dateien des Ordners „Bilder“, rechts der Arbeitsbereich mit den Ordner-Informationen](docs/bilder/uebersicht.png)

## Worum es geht

**Die Funktion kommt zur Datei, nicht umgekehrt.**

Wer viel mit technischen Dateien arbeitet, springt ständig zwischen Dateimanager, Terminal und kleinen Hilfsprogrammen hin und her. Nolphin holt diese Werkzeuge ins Hauptfenster. Dabei gelten drei Regeln:

* **Nichts vortäuschen.** Fehlt ein Hilfsprogramm oder ein Vorschau-Backend, sagt Nolphin das, statt so zu tun, als ginge es trotzdem.
* **Die Bedienung bleibt vertraut.** Wer Nemo kennt, findet sich sofort zurecht.
* **Fertig ist, was belegt ist.** Diese README beschreibt, was im Code steht. „Umgesetzt“ heißt: im Code vorhanden. „Getestet“ heißt: von den Meson-Tests abgedeckt.

## Schnellstart

Aus dem Quellcode bauen und direkt aus dem Build-Ordner starten:

```bash
meson setup build
ninja -C build
env GSETTINGS_SCHEMA_DIR="$(pwd)/build/libnolphin-private" \
    LD_LIBRARY_PATH="$(pwd)/build/libnolphin-extension" \
    ./build/src/nolphin
```

**F11** blendet den Arbeitsbereich ein, **F4** das Terminal-Fenster. Der Arbeitsbereich ist mindestens 400 Pixel breit, am Anfang 480. Du kannst ihn am Teiler breiter ziehen, Nolphin merkt sich die Breite.

Voraussetzungen, Installation, Debian-Paket und Tests stehen in [Bauen und Installieren](docs/bauen-und-installieren.md).

## Was Nolphin kann

* **Arbeitsbereich (F11):** Vorschau, Eigenschaften, Archive, Git, DEB-Ersteller, Massenumbenennung und die Werkzeuge weiter unten öffnen sich alle an derselben Stelle rechts neben den Dateien.
* **Terminal (F4):** ein eigenes Fenster mit VTE-Terminal im aktuellen Ordner, auf Wunsch mit mehreren Reitern.
* **Registerband:** Start, Teilen, Ansicht und Werkzeuge statt voller Menüs. Abschnitte stehen als ein Knopf im Band und klappen sich an Ort und Stelle auf. Die Reiter Archiv und Git erscheinen nur, wenn sie passen. Rechts am Fensterrand öffnet eine schmale Symbolleiste die Werkzeuge des Arbeitsbereichs mit einem Klick.
* **Gruppieren nach:** wie im Windows-Explorer, in der Listen-, Symbol- und Kompaktansicht: Heute, Gestern, Diese Woche, Letzte Woche … Älter, dazu Anfangsbuchstabe, Größe und Typ. Gruppen lassen sich einklappen und mit einem Klick auf ihren Namen auswählen. Nolphin merkt sich die Wahl pro Ordner, Downloads ist von Anfang an nach Datum gruppiert.
* **GID-Projekte:** Lokale Projektordner stehen in der Seitenleiste. Ein Klick zeigt die `README.md` rechts an, so wie GitHub sie darstellt, mit Tabellen, Aufgabenlisten, Bildern und aufklappbaren Abschnitten. Links auf andere Markdown-Dateien im Projekt lassen sich wie auf GitHub durchklicken. Alles bleibt auf deinem Rechner.
* **Vorschau mit Medieninfos:** Bilder, PDF (Titel, Autor, Seiten, Seitengröße), Video und Audio (Dauer, Codec, Auflösung, Bildrate, Kanäle).
* **Metadaten:** Sterne, Tags und einen Kommentar vergibst du direkt im Info-Panel.
* **Git im Dateimanager:** Symbole an den Dateien zeigen, was hinzugefügt, geändert oder noch nicht versioniert ist. Die Git-Seite im Arbeitsbereich deckt den Alltag ab (vormerken, committen, pullen, pushen) und geht bei Bedarf deutlich weiter: Branches, Tags, Konflikte lösen und über die GitHub-CLI `gh` auch Pull Requests, Issues, Actions und Releases.
* **Archive:** Packen, Entpacken und Prüfen. Der Archiv-Manager zeigt den Inhalt eines Archivs und fügt Dateien hinzu, ersetzt oder entfernt sie.
* **Handy-Austausch, verschlüsselt, in beide Richtungen:** Datei ▸ Handy ▸ Austausch öffnen … zeigt rechts einen QR-Code und in der Hauptansicht den Ordner `~/Handy`, den du auch über „Handy“ in der Seitenleiste erreichst. Die Handy-App [Nolphin Handy](https://github.com/kaysiebke-cell/nolphin-handy), ein eigenes, optionales Projekt, scannt den Code und verbindet sich verschlüsselt mit genau diesem PC. Sie schickt Dateien und Ordner nach `~/Handy/Vom Handy` und holt sich alle Dateien, die direkt in `~/Handy` liegen. Am PC braucht das `openssl`. Details in der [Schnittstellenbeschreibung](docs/handy-austausch-api.md).
* **Werkzeuge:** Ordner vergleichen und abgleichen (rsync, löscht nie), Regeln auf einen Ordner anwenden, Duplikate finden, Versionen einer Datei sichern und zurückholen.
* **Suche mit Operatoren:** UND, ODER, NICHT, exakte Namen, Platzhalter und reguläre Ausdrücke.
* **Mehrere Bereiche:** Bis zu vier Bereiche in einem Fenster. Arbeitsbereiche speichern Reiter, Teilung und Fenstergröße unter einem Namen.
* **Gehe zu:** Verlauf, häufig besuchte Orte und die offenen Reiter.
* **Hilfe (F1):** 21 Themen mit Bildern, Tabellen und Suche. Sie öffnet sich wie die Einstellungen im Hauptbereich. Die Texte liegen als Markdown unter `docs/hilfe/`.
* **Diagnose:** Protokoll, Systeminformationen, Plugin-Status und ein fertiger Fehlerbericht.
* **Einstellungen** lassen sich exportieren, importieren und zurücksetzen.
* **DEB-Pakete bauen:** Nolphin schreibt das `.deb` selbst als `ar`-Archiv, `dpkg-deb` braucht es nicht.
* **Massenumbenennung:** Suchen und Ersetzen, Nummerieren, Groß- und Kleinschreibung, alles mit Vorschau und rückgängig machbar.
* **CAD und 3D:** Nolphin erkennt STL, STEP/STP, FreeCAD `.FCStd` und weitere Formate und zeigt, was sich daraus lesen lässt.
* **Sicherheit:** Prüfsummen, GPG-Verschlüsselung, ACL-Verwaltung.
* **Papierkorb-Automatik** und **gespeicherte Dateiauswahlen.**
* **Was von Nemo bleibt:** Reiter, Symbol-, Listen- und Kompaktansicht, Fortschrittsanzeige, Rückgängig, Netzwerkzugriff über GVfs.

## Dokumentation

| Nr. | Seite | Inhalt |
| --- | ----- | ------ |
| 1 | [Bauen und Installieren](docs/bauen-und-installieren.md) | Voraussetzungen, Bauen, Tests, Installation, Debian-Paket |
| 2 | [Der rechte Arbeitsbereich](docs/arbeitsbereich.md) | Alle Panels mit Bildern |
| 3 | [Funktionen im Detail](docs/funktionen.md) | Dateiverwaltung, Archive, Git, Werkzeuge, Suche, Handy-Austausch, GID-Projekte, Sicherheit |
| 3a | [Handy-Austausch: Analyse](docs/handy-austausch-analyse.md) | Vergleich mit LocalSend, Warpinator und PairDrop, Verbindungsablauf, Sicherheit, Tests |
| 3b | [Handy-Austausch: Schnittstelle](docs/handy-austausch-api.md) | Verbindungslink, QR-Format, Anfragen, Fehlercodes, Verhalten der App |
| 3c | [Handy-Austausch: Ist-Zustand](docs/handy-austausch-ist-zustand.md) | Stand vor der Umstellung auf Verschlüsselung |
| 4 | [Einstellungen und Anpassung](docs/einstellungen.md) | Einstellungsseiten, Layout-Editor, Export und Import |
| 5 | [Andere Desktops: XFCE und MATE](docs/andere-desktops.md) | Optionale Bibliotheken, Symbol-Ersatz, Teststand, bekannte Grenzen |
| 6 | [Nolphin und Nemo](docs/nolphin-und-nemo.md) | Vergleich und Einrichtung als Nemo-Ersatz |
| 7 | [Entwicklungsstand](docs/entwicklungsstand.md) | Was umgesetzt und was getestet ist |
| 8 | [Projektstruktur](docs/projektstruktur.md) | Ordner, Schema, weitere Dokumente |
| 9 | [Fehler melden](docs/fehler-melden.md) | Was in einen guten Bericht gehört |

Die eingebaute Hilfe (**F1**) liegt als Markdown unter [docs/hilfe/](docs/hilfe/).

## Herkunft

Nolphin startete als Quellstand von **Nemo 6.7.7**. Danach wurde es umbenannt, umgebaut und Stück für Stück erweitert. Wie das im Einzelnen lief, zeigt die Git-Historie.

## Lizenz

**GPL-2.0-or-later**, siehe [COPYING](COPYING).
