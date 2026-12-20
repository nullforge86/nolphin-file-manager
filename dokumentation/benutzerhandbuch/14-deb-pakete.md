# DEB-Pakete erstellen

Mit dem DEB-Ersteller packst du eigene Dateien in ein installierbares Debian-Paket (`.deb`). Zusätzliche Werkzeuge brauchst du nicht, Nolphin schreibt das Paket selbst und kommt ohne `dpkg-deb` aus.

**Werkzeuge → System → DEB bauen** öffnet das Panel.

![Der DEB-Ersteller mit ausgefüllten Eingabefeldern](../../ressourcen/bilder/panel-deb-ersteller.png)

## Pflichtangaben

| Feld | Beispiel |
| ---- | -------- |
| Name | `demo-tool` |
| Version | `1.0.0` |
| Beschreibung | Ein kleines Beispielprogramm |
| Ersteller | Max Mustermann |
| Speichern in | Ordner, in dem die `.deb`-Datei entstehen soll |

Unter **Weitere Angaben** findest du Computertyp, E-Mail, Kategorie, Wichtigkeit, **Benötigt** (Programme, die vorher installiert sein müssen), Webseite und einen eigenen Dateinamen.

## Inhalt des Pakets

Mit **Datei** und **Ordner** unter der Liste wählst du aus, was ins Paket kommt. Die Liste zeigt für jeden Eintrag:

| Spalte | Bedeutung |
| ------ | --------- |
| Datei / Ordner | die Quelle auf deinem Rechner |
| Installieren nach | wohin sie auf dem Zielsystem kommt, etwa `/usr/bin/demo-tool` |
| Startbar | ob die Datei ausführbar sein soll |

„Entfernen“ nimmt einen Eintrag wieder heraus. **DEB erstellen** schreibt das Paket.

> **Hinweis:** Im Paket landet nur, was du ausdrücklich hinzufügst. Probier es vor der Weitergabe aus, am besten auf einem Testsystem.

---

[Zurück zur README](../../README.md)
