# Willkommen bei Nolphin

Nolphin ist ein Dateimanager für Linux Mint mit Cinnamon. Der Gedanke dahinter: **Die Funktion kommt zur Datei, nicht umgekehrt.** Statt zwischen Dateimanager, Terminal und Zusatzprogrammen hin und her zu springen, öffnen sich Vorschau, Eigenschaften, Archive, Git und die übrigen Werkzeuge in einem festen **Arbeitsbereich rechts** neben deinen Dateien.

![Nolphin: links die Orte, in der Mitte die Dateien, rechts der Arbeitsbereich](../../ressourcen/bilder/uebersicht.png)

## Die drei Bereiche

| Bereich | Wo | Wozu |
| ------- | -- | ---- |
| Seitenleiste | links | Orte, Lesezeichen, Laufwerke, Netzwerk, Handy, GID-Projekte |
| Hauptansicht | Mitte | Dateien und Ordner als Symbole, Liste, kompakt oder Galerie |
| Arbeitsbereich | rechts | Vorschau, Eigenschaften, Archive, Git und die Werkzeuge |

Solange du nichts anderes öffnest, zeigt der Arbeitsbereich die **Vorschau** der gewählten Datei. Rufst du eine Funktion auf, wechselt er zu deren Panel. „Zur Vorschau“ oben bringt dich zurück.

> **Tipp:** **F11** blendet den Arbeitsbereich ein und aus, **F4** öffnet das Terminal in einem eigenen Fenster im aktuellen Ordner.

## Das Registerband

Oben im Fenster, unter der Titelleiste, liegt das **Registerband** mit den Reitern **Start**, **Teilen**, **Ansicht** und **Werkzeuge**. Titelleiste, Fensterknöpfe, Farben und Symbole übernimmt Nolphin aus deinem Theme in den Systemeinstellungen.

- Ein Abschnitt wie **Zwischenablage** steht als ein Knopf im Band. Ein Klick darauf zeigt seine Befehle, **‹ Zurück** bringt dich wieder zur Übersicht.
- Die Reiter **Archiv** und **Git** erscheinen nur, wenn du ein Archiv ausgewählt hast oder in einem Git-Repository bist.
- Was gerade nicht geht, ist ausgegraut, aber immer an derselben Stelle.
- **☰ Menü** links enthält das Seltene und die zuletzt besuchten Orte.
- Die klassische Menüleiste zeigt **Alt** kurz an. Steht in der Hilfe „Menüleiste (Alt)“, findest du den Befehl dort.

Am **rechten Fensterrand** steht eine schmale Symbolleiste: Vorschau, Eigenschaften, Komprimieren, Handy, Git und hinter **⋮** die weiteren Werkzeuge. Ein Klick öffnet das Werkzeug im Arbeitsbereich, ein zweiter Klick auf dasselbe Symbol schließt ihn wieder.

## Was Nolphin zusätzlich kann

- **Vorschau und Metadaten:** PDF, Audio, Video, CAD, dazu Sterne, Tags und Kommentar für jede Datei
- **Git:** Symbole an den Dateien und eine eigene Git-Seite, vom schnellen Commit bis zu Branches, Konflikten und GitHub
- **Archive:** packen, entpacken und im Archiv-Manager direkt ändern
- **Werkzeuge:** Ordner abgleichen, Regeln anwenden, Duplikate finden, Versionen sichern, Massenumbenennung
- **Handy-Austausch:** Dateien und Bilder verschlüsselt über das WLAN in beide Richtungen schicken. Ein Klick auf „Handy“ zeigt einen QR-Code, die Android-App scannt ihn und verbindet sich.
- **Suche** mit UND, ODER, NICHT und exakten Namen
- **Mehrere Bereiche** nebeneinander und speicherbare **Arbeitsbereiche**
- **GID-Projekte:** die README deiner Projekte direkt im Arbeitsbereich
- **Diagnose** mit Fehlerbericht

## Nichts wird vorgetäuscht

Fehlt ein Hilfsprogramm, etwa für die PDF-Vorschau oder ein Archivformat, sagt Nolphin das, statt so zu tun, als ginge es. Unter **Werkzeuge → System → Diagnose**, Reiter **Systeminformationen**, siehst du, welche Werkzeuge gefunden wurden.

## Wenige Dialoge

Eigene Fenster gibt es nur für die Dateiauswahl, Rückfragen vor dem Löschen oder Überschreiben, Fehlermeldungen, Zugangsdaten für Netzlaufwerke und „Über Nolphin“. Alles andere bleibt im Hauptfenster.

## So benutzt du die Hilfe

Links wählst du ein Thema, das Suchfeld filtert die Liste nach einem Stichwort. **Esc** oder „Schließen“ bringt dich zurück zu deinen Dateien.

## Alle Themen

| Thema | Inhalt |
| ----- | ------ |
| [Dateien verwalten](02-dateien.md) | Ansichten, Kopieren, Papierkorb, Gehe zu |
| [Vorschau und Metadaten](03-vorschau-metadaten.md) | PDF, Video, Sterne, Tags, Kommentar |
| [Suche](04-suche.md) | UND, ODER, NICHT, exakt, Platzhalter |
| [Archive](05-archive.md) | packen, entpacken, Archiv-Manager |
| [Git](06-git.md) | Symbole und Git-Seite |
| [Werkzeuge](07-werkzeuge.md) | Überblick über die Werkzeuge |
| [Ordner synchronisieren](08-synchronisation.md) | zwei Ordner vergleichen und abgleichen |
| [Regeln und Stapelverarbeitung](09-regeln.md) | viele Dateien auf einmal bearbeiten |
| [Duplikate](10-duplikate.md) | gleiche Dateien finden |
| [Versionen](11-versionen.md) | Stände einer Datei sichern und zurückholen |
| [Massenumbenennung](12-massenumbenennung.md) | viele Dateien umbenennen |
| [Fenster und Arbeitsbereiche](13-fenster-arbeitsbereiche.md) | Reiter, geteilte Ansicht, Layouts speichern |
| [DEB-Pakete](14-deb-pakete.md) | eigene Pakete bauen |
| [Terminal](15-terminal.md) | Terminal im eigenen Fenster |
| [Sicherheit](16-sicherheit.md) | Prüfsummen, GPG, Rechte, ACL |
| [Einstellungen](17-einstellungen.md) | Seiten, Export, Layout-Editor |
| [Diagnose](18-diagnose.md) | Protokoll, Systeminformationen, Fehlerbericht |
| [Tastenkürzel](19-tastenkuerzel.md) | die wichtigsten Kürzel |
| [Bekannte Grenzen](20-grenzen.md) | was noch fehlt, häufige Fragen |
| [Handy-Austausch](21-handy-austausch.md) | Dateien zwischen PC und Handy |

---

[Zurück zur README](../../README.md)
