# Versionen einer Datei

Mit den Versionen sicherst du den Stand einer einzelnen Datei und holst ihn später zurück. Ein Git-Repository brauchst du dafür nicht.

## Version speichern

1. Datei markieren.
2. **Werkzeuge → Ordner → Versionen** öffnet das Panel.
3. Dort drückst du **Version speichern**.

Eine kurze Meldung bestätigt das. Die Sicherung liegt unter `~/.local/share/nolphin/versions`. Ordner und Dateien auf entfernten Orten lassen sich nicht sichern, das meldet Nolphin dann.

## Versionen anzeigen

Im selben Panel siehst du alle gespeicherten Stände der Datei:

![Versionen-Panel mit zwei gespeicherten Versionen und den Unterschieden](../../ressourcen/bilder/panel-versionen.png)

| Schaltfläche | Wirkung |
| ------------ | ------- |
| Version speichern | legt einen neuen Stand an. Im Feld darüber kannst du einen **Kommentar** dazuschreiben. |
| Wiederherstellen | ersetzt die aktuelle Datei durch die gewählte Version |
| Unterschiede | zeigt bei Textdateien, was sich gegenüber dem aktuellen Stand geändert hat |
| Löschen | entfernt die gewählte Version |

In der Ansicht **Unterschiede** stehen entfernte Zeilen mit `-` und hinzugekommene mit `+`.

> **Tipp:** Speicher eine Version, bevor du eine Datei stark umbaust. Willst du den Verlauf ganzer Ordner festhalten, ist Git das bessere Werkzeug.

---

[Zurück zur README](../../README.md)
