# Archive

## Archiv erstellen

Markier Dateien oder Ordner und wähl im Kontextmenü **Komprimieren …**. Das Panel fragt nach Name, Format und Zielort.

![Archiv-Panel mit Dateiname, Format und Zielort](../../ressourcen/bilder/panel-archiv.png)

| Format | Erstellen | Entpacken |
| ------ | :-------: | :-------: |
| ZIP, 7Z | ✓ | ✓ |
| TAR, TAR.GZ, TAR.BZ2, TAR.XZ, TAR.ZST, TAR.LZ4 | ✓ | ✓ |
| Einzeldateien: XZ, ZST, LZ4 | ✓ | ✓ |
| CAB, ARJ, LZH, ISO, CPIO, RPM, DEB | – | ✓ (über `7z`) |

Unter **Passwort und Teilarchive** (zum Aufklappen) findest du beides.

Während Nolphin packt, siehst du den Fortschritt im Fenster für Dateivorgänge. Dort kannst du anhalten oder abbrechen. Brichst du ab, löscht Nolphin das halb fertige Archiv wieder.

## Archiv entpacken

Im Kontextmenü eines Archivs stehen drei Einträge:

| Eintrag | Wirkung |
| ------- | ------- |
| **Hier entpacken** | in einen neuen Ordner neben dem Archiv |
| **Entpacken nach …** | in einen Ordner deiner Wahl |
| **Archiv prüfen** | testet, ob das Archiv in Ordnung ist |

![Kontextmenü einer ZIP-Datei mit den Archiv-Einträgen](../../ressourcen/bilder/kontextmenue-archiv.png)

## Archiv-Manager

**Archiv öffnen …** zeigt den Inhalt eines Archivs im Panel, ohne es zu entpacken.

![Archiv-Manager mit der Inhaltsliste einer ZIP-Datei](../../ressourcen/bilder/panel-archiv-manager.png)

Die Schaltflächen stehen in einer Zeile. Was nicht hineinpasst, findest du im Menü **⋮** am Ende der Zeile. **Entpacken …** bleibt immer sichtbar.

| Schaltfläche | Wirkung |
| ------------ | ------- |
| Entpacken … | markierte Einträge in einen Ordner entpacken |
| Dateien hinzufügen … | Dateien ins Archiv aufnehmen |
| Ordner hinzufügen … | einen Ordner samt Inhalt aufnehmen |
| Ersetzen … | einen Eintrag durch eine andere Datei ersetzen |
| Entfernen | markierte Einträge aus dem Archiv löschen |
| Prüfen | Archiv auf Fehler testen |
| Neu laden | Inhaltsliste auffrischen |

> **Hinweis:** Formate wie TAR.GZ lassen sich nur ändern, indem das ganze Archiv neu gepackt wird. Das erledigt Nolphin von selbst, bei großen Archiven dauert es aber entsprechend.

## Wenn etwas fehlt

Nolphin arbeitet mit den installierten Programmen `zip`, `unzip`, `tar`, `7z`, `zstd`, `lz4` und `xz`. Fehlt eines, steht das im Panel. Die Diagnose (**Werkzeuge → System → Diagnose**) zeigt auf dem Reiter **System**, welche Werkzeuge gefunden wurden. Nolphin übergibt Argumente nie über eine Shell, Dateinamen mit Sonderzeichen machen also keine Probleme.

---

[Zurück zur README](../../README.md)
