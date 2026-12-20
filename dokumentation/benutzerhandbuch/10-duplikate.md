# Duplikate finden

**Werkzeuge → Ordner → Duplikate** im Registerband sucht in einem Ordner samt Unterordnern nach Dateien, die mehrfach vorhanden sind.

![Duplikate-Panel mit einer Gruppe gleicher Dateien](../../ressourcen/bilder/panel-duplikate.png)

## Wie verglichen wird

| Art | Wann sinnvoll |
| --- | ------------- |
| Gleicher Inhalt (Prüfsumme) | die zuverlässige Wahl und der Standard. Verglichen wird die SHA-256-Prüfsumme. |
| Gleicher Name | schnell, aber ungenau |
| Gleiche Größe | als grober Vorfilter bei sehr vielen Dateien |

„Versteckte Dateien“ bezieht verborgene Dateien mit ein. **Abbrechen** stoppt eine laufende Suche.

## Aufräumen

1. **Suchen.** Die Treffer erscheinen **in Gruppen**, etwa „2 Dateien, je 100 Bytes“.
2. **Alle außer der ersten markieren** setzt in jeder Gruppe bei allen Dateien bis auf eine einen Haken. So bleibt von jeder Gruppe ein Original übrig.
3. Schau die Haken durch und änder sie, wo nötig.
4. **Markierte in den Papierkorb**.

Unter der Liste steht, wie viele Gruppen es gibt und wie viel Platz du gewinnen kannst.

> **Sicherheit:** Gelöscht wird **nur in den Papierkorb** und erst, wenn du bestätigst. Welche Kopie die richtige ist, entscheidet Nolphin nie selbst.

---

[Zurück zur README](../../README.md)
