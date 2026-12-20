# Regeln anwenden

Eine Regel heißt: **Wenn** Dateien bestimmte Bedingungen erfüllen, **dann** passiert etwas mit ihnen. Du öffnest das Werkzeug mit **Werkzeuge → Ordner → Regeln** und wendest die Regel auf einen Ordner deiner Wahl an.

![Regeln-Panel mit Bedingung, Aktion und Vorschau](../../ressourcen/bilder/panel-regeln.png)

## Wenn …

| Bedingung | Eingabe |
| --------- | ------- |
| Dateityp | Beliebig, Bilder, Videos, Audio, Text, Archive oder Dokumente |
| Name | mit Platzhaltern, etwa `*.jpg` oder `rechnung*` |
| Größe | „größer als“ oder „kleiner als“, in KiB |
| Änderung | „älter als“ oder „neuer als“, in Tagen |

Alle ausgefüllten Bedingungen müssen **gleichzeitig** zutreffen. Leere Felder zählen nicht.

## … dann

| Aktion | Wirkung |
| ------ | ------- |
| Verschieben nach … | verschiebt die Dateien in den Zielordner |
| Kopieren nach … | kopiert sie dorthin |
| In den Papierkorb verschieben | legt sie in den Papierkorb |
| Befehl ausführen | startet für jede Datei einen Befehl, `%f` steht für die Datei, etwa `gzip %f` |

Den Zielordner für Verschieben und Kopieren wählst du über **Zielordner …**. Befehle laufen **ohne Shell**, für jede Datei einzeln.

## Ablauf

1. Ordner wählen („Ordner wählen …“). Mit „Unterordner einbeziehen“ geht es auch in tiefere Ebenen.
2. Bedingungen und Aktion einstellen.
3. **Vorschau** drücken. Die Liste zeigt die betroffenen Dateien mit ihrer Größe. Nimm die Haken bei allem weg, was nicht dazugehört.
4. **Anwenden**.

> **Wichtig:** Regeln laufen **nur, wenn du sie startest**, nie von selbst im Hintergrund. Gespeichert werden sie im Moment auch nicht.

## Stapelverarbeitung

**Werkzeuge → Mehrere Dateien → Stapelverarbeitung** öffnet dasselbe Panel. Es wirkt aber nicht auf einen ganzen Ordner, sondern nur auf die **aktuelle Auswahl**. Damit bearbeitest du gezielt eine Handvoll Dateien, etwa mit `gzip %f`.

## Beispiel

Alle `*.bak`-Dateien eines Ordners sollen in einen Sicherungsordner:

- Name: `*.bak`
- dann: Verschieben nach … → `~/Sicherung`
- Vorschau ansehen, dann Anwenden.

---

[Zurück zur README](../../README.md)
