# Ordner vergleichen und synchronisieren

Mit **Werkzeuge → Ordner → Abgleichen** gleichst du zwei Ordner ab, etwa einen Arbeitsordner mit einer Sicherung oder einem Netzlaufwerk.

![Synchronisations-Panel mit Neu, Geändert und Konflikt](../../ressourcen/bilder/panel-sync.png)

## So gehst du vor

1. Öffne den **Quellordner** in der Hauptansicht, bevor du das Werkzeug startest. Er erscheint dann als „Lokaler Ordner“.
2. Wähl über **Wählen …** den **Zielordner**. Das kann auch ein eingebundener Netzwerkordner sein.
3. Leg die Richtung fest: **Lokal → Ziel** oder **Ziel → Lokal**.
4. Drück **Vergleichen**. Die Liste zeigt jeden Unterschied, geändert wird dabei noch nichts.
5. Nimm die Häkchen bei allem weg, was du nicht übernehmen willst, und drück **Synchronisieren**.

## Die Liste

| Spalte | Bedeutung |
| ------ | --------- |
| Übernehmen | mit Häkchen wird die Datei beim Synchronisieren übertragen |
| Datei | Pfad innerhalb des Ordners |
| Art | **Neu** (nur in der Quelle), **Geändert** (unterschiedlich), **Konflikt** (das Ziel ist neuer als die Quelle) |
| Entscheidung | was mit der Datei passiert (siehe unten) |

Konflikte sind am Anfang **nicht** angehakt. So überschreibst du nicht aus Versehen etwas, das im Ziel neuer ist.

## Konflikte entscheiden

Bei einem Konflikt wählst du in der Spalte **Entscheidung** per Klick:

| Entscheidung | Wirkung |
| ------------ | ------- |
| Quelle behalten | die Datei im Ziel wird durch die aus der Quelle ersetzt |
| Ziel behalten | die Datei im Ziel bleibt, wie sie ist |
| Beide behalten | die Quelle wird übernommen, die bisherige Fassung im Ziel bleibt als Kopie mit der Endung `.nolphin-ziel` erhalten |

## Zusätzliche Option

**Inhalt vergleichen (langsamer)** vergleicht nicht nur Größe und Zeitstempel, sondern den Inhalt der Dateien über eine Prüfsumme.

## Darauf kannst du dich verlassen

- Abgeglichen wird immer nur **in eine Richtung**.
- Im Ziel wird **nie etwas gelöscht**, auch wenn eine Datei in der Quelle fehlt.
- Vor jedem Abgleich kommt die Vorschau.

> **Voraussetzung:** das Programm **rsync**. Fehlt es, sagt Nolphin Bescheid.

Ersetzte Dateien im Ziel landen **nicht** im Papierkorb. Entscheide bei „Geändert“ und „Konflikt“ also bewusst, oder nimm „Beide behalten“, wenn du auf Nummer sicher gehen willst.

---

[Zurück zur README](../../README.md)
