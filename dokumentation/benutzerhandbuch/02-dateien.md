# Dateien verwalten

Die Grundfunktionen sind die, die du von einem Dateimanager erwartest. Was Nolphin darüber hinaus kann, steht in den anderen Themen.

## Ansichten

| Ansicht | Tastenkürzel |
| ------- | ------------ |
| Symbolansicht | Strg+1 |
| Listenansicht | Strg+2 |
| Kompaktansicht | Strg+3 |
| Galerieansicht | Strg+4 |

**Strg++** und **Strg+-** vergrößern und verkleinern die Darstellung, **Strg+0** setzt sie zurück. **Strg+H** blendet versteckte Dateien ein. Welche Spalten die Listenansicht zeigt, legst du unter Einstellungen → Listenspalten fest.

## Gruppieren nach

Im Band unter **Ansicht → Gruppieren** teilst du die Dateien in Gruppen auf, so wie im Windows-Explorer. Jede Gruppe beginnt mit einer fetten Überschrift samt Anzahl, zum Beispiel „Heute (4)“. Das geht in der Listen-, Symbol- und Kompaktansicht. Du findest die Wahl auch im Rechtsklick-Menü auf einer freien Stelle.

| Gruppieren nach | Gruppen |
| --------------- | ------- |
| Änderungsdatum | Heute, Gestern, Diese Woche, Letzte Woche, Diesen Monat, Letzten Monat, Dieses Jahr, Letztes Jahr, Älter |
| Anfangsbuchstabe | A bis Z, 0-9 und # |
| Größe | Ordner, Leer, Sehr klein (unter 16 KB), Klein (bis 1 MB), Mittel (bis 128 MB), Groß (bis 1 GB), Sehr groß (bis 4 GB), Riesig |
| Typ | Ordner, danach je Dateityp |

- Ein Klick auf den **Pfeil** vor einer Überschrift klappt die Gruppe ein oder aus. Eingeklappte Gruppen zeigen nur noch ihre Überschrift.
- Ein Klick auf den **Namen** der Gruppe wählt alle ihre Dateien aus, mit Strg kommen sie zur bisherigen Auswahl dazu.
- Mit der Tastatur klappen **Links** und **Rechts** die Gruppe ein und aus, auf der die Markierung steht.
- **Alle Gruppen einklappen** und **Alle Gruppen ausklappen** stehen unter Ansicht → Gruppieren.

Innerhalb einer Gruppe sortierst du wie gewohnt. Nolphin merkt sich die Gruppierung für jeden Ordner einzeln. Der Ordner **Downloads** ist von Anfang an nach Datum gruppiert. **Keine Gruppierung** oder „Ansicht auf Vorgaben zurücksetzen“ schaltet sie wieder aus.

## Kopieren, Verschieben, Löschen

- **Kopieren** (Strg+C), **Ausschneiden** (Strg+X) und **Einfügen** (Strg+V) funktionieren auch zwischen Reitern und Bereichen.
- Mit der Maus ziehst du Dateien in einen anderen Ordner oder Bereich.
- Längere Vorgänge zeigen ihren Fortschritt und lassen sich anhalten oder abbrechen. Das gilt auch für Archiv- und Git-Vorgänge.
- **Rückgängig** und **Wiederholen** stehen im Menü Bearbeiten.
- Normalerweise wandern Dateien **in den Papierkorb**. „Löschen“ entfernt sie endgültig und fragt vorher nach.

> **Hinweis:** Der Papierkorb wird nach einer einstellbaren Zeit geleert. Wird er größer als ein festgelegtes Limit, warnt Nolphin.

## Umbenennen und Auswählen

- **F2** benennt um. Bei mehreren Dateien öffnet sich die **Massenumbenennung** mit Vorschau (siehe Thema „Massenumbenennung“).
- **Strg+A** wählt alles aus, **Strg+S** wählt nach einem Muster wie `*.jpg`. Im Menü Bearbeiten gibt es außerdem „Nach Typ auswählen …“ und „Nach Größe und Datum auswählen …“.
- **„Auswahl speichern …“** merkt sich die aktuelle Auswahl in einem Ordner unter einem Namen, „Gespeicherte Auswahl wiederherstellen …“ holt sie zurück.

## Zwischenablage als Datei

**Zwischenablage als Datei einfügen** (Menüleiste, **Alt** → Bearbeiten) speichert, was gerade in der Zwischenablage liegt (Text oder Bild), als neue Datei im aktuellen Ordner.

## Netzwerk

Über **Teilen → Mit Server verbinden** im Band (oder ☰ Menü → Mit Server verbinden …) bindest du Netzwerkorte ein. Das Formular öffnet sich rechts im Arbeitsbereich, der Server danach im selben Fenster. Nolphin nutzt dafür GVfs. Welche Dienste auf deinem System zur Verfügung stehen, etwa SMB, SFTP, FTP oder WebDAV, zeigt die Diagnose (**Werkzeuge → System → Diagnose**) unter **Systeminformationen**.

## Gehe zu

Die zuletzt besuchten Orte stehen rechts im **☰ Menü** unter „Zuletzt besucht“. Das vollständige Menü **Gehe zu** zeigt die Menüleiste (**Alt**): Neben „Zurück“, „Vorwärts“ und „Übergeordneter Ordner“ findest du dort auch **Verlauf**, **Häufig verwendet** und **Reiter**.

![Das ☰ Menü: links die Befehle, rechts die zuletzt besuchten Orte](../../ressourcen/bilder/band-menue.png)

- **Verlauf** zeigt die zuletzt besuchten Orte.
- **Häufig verwendet** zeigt die Orte, die du am öftesten öffnest.
- **Reiter** listet alle Reiter des Fensters, ein Klick wechselt dorthin.

---

[Zurück zur README](../../README.md)
