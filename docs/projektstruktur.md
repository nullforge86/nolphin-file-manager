[Startseite](../README.md) | [← Entwicklungsstand](entwicklungsstand.md) | [Fehler melden →](fehler-melden.md)

# Projektstruktur

```text
src/                    Hauptquellcode: Fenster, Ansichten, Panels, Git-Seite
libnolphin-private/     interne Bibliothek: Archive, Prüfsummen, ACL, GPG, Schemas
libnolphin-extension/   Schnittstelle für Erweiterungen
gresources/             Beschreibungen der Oberfläche
test/                   Tests
docs/                   Dokumentation, Hilfetexte (docs/hilfe/), Bilder (docs/bilder/)
debian/                 Debian-Paket
utils/                  Hilfsskripte, etwa paket-pruefen.sh
po/                     Übersetzungen
```

Die Einstellungen liegen im GSettings-Schema `org.nolphin` (`libnolphin-private/org.nolphin.gschema.xml`).

## Weitere Dokumente

Diese drei stammen aus Nemo und sind englisch. Sie beschreiben Innereien, die Nolphin unverändert übernommen hat.

| Thema | Dokument |
| ----- | -------- |
| Ziehen und Ablegen | [dnd.txt](dnd.txt) |
| Tastatur und Maus in den Ansichten | [key_mouse_navigation.txt](key_mouse_navigation.txt) |
| Ein- und Ausgabe | [nolphin-io.txt](nolphin-io.txt) |

Was sich wann warum geändert hat, steht im [Änderungsprotokoll](AENDERUNGSPROTOKOLL.md). Die Pakete, die Nolphin braucht, listet [Abhängigkeiten](DEPENDENCIES.md).

---

[Weiter: Fehler melden →](fehler-melden.md)
