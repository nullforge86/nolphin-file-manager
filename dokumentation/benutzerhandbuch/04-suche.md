# Suche

**Strg+F** öffnet die Suche im Arbeitsbereich. Gib einen Dateinamen ein und drück **Eingabe**. Die Treffer erscheinen in der Hauptansicht, mit Speicherort und Änderungsdatum.

## Die Suchleiste

| Element | Bedeutung |
| ------- | --------- |
| Dateiname | Text, der im Namen vorkommen soll |
| **Aa** | Groß- und Kleinschreibung beachten |
| **.\*** | den Text als regulären Ausdruck lesen |
| Inhalt | Text, der **in** der Datei stehen soll (nur bei lokalen Dateien) |
| Pfeil-Schalter | auch in Unterordnern suchen |

Gesucht wird ab dem Ordner, der gerade offen ist.

## Operatoren im Dateinamen

Im Namensfeld kannst du Begriffe verknüpfen:

| Eingabe | Bedeutung |
| ------- | --------- |
| `jahr bericht` | **UND**: beide Begriffe stehen im Namen (Leerzeichen dazwischen) |
| `foto ODER bericht` | **ODER**, auch `OR` oder `\|` |
| `bericht NICHT entwurf` | **NICHT**, auch `NOT` oder ein Minus: `bericht -entwurf` |
| `"mein bericht.txt"` | **exakt**: der ganze Name muss genau so lauten |
| `*.txt` | **Platzhalter**: `*` steht für beliebig viele Zeichen, `?` für genau eines |

UND bindet stärker als ODER. `foto ODER bericht NICHT entwurf` heißt also: „foto“ **oder** („bericht“ und nicht „entwurf“).

> **Hinweis:** Bei den Schlüsselwörtern ist die Schreibweise egal. Suchst du eine Datei, die selbst „nicht“ oder „oder“ heißt, setz den Namen in Anführungszeichen.

### Beispiele

| Eingabe | findet |
| ------- | ------ |
| `rechnung 2026` | Namen mit „rechnung“ **und** „2026“ |
| `jpg ODER png` | Bilder in beiden Formaten |
| `bericht -entwurf -alt` | Berichte, in deren Namen weder „entwurf“ noch „alt“ vorkommt |
| `"README"` | nur eine Datei, die genau so heißt |

## Reguläre Ausdrücke

Mit dem Schalter **.\*** liest Nolphin den Text als regulären Ausdruck, zum Beispiel `^IMG_\d{4}\.jpg$`. Ist der Ausdruck ungültig, bekommst du eine Meldung und keine leere Trefferliste.

## Gespeicherte Auswahlen

Manchmal willst du gar nicht suchen, sondern eine frühere Auswahl wiederhaben. **Auswahl speichern …** (Menüleiste, **Alt** → Bearbeiten) merkt sich die markierten Dateien eines Ordners, **Gespeicherte Auswahl wiederherstellen …** markiert sie wieder.

## Noch nicht möglich

Nach Besitzer, Gruppe und Berechtigungen kannst du noch nicht suchen, und Tags und Kommentare werden bei der Suche noch nicht berücksichtigt.

---

[Zurück zur README](../../README.md)
