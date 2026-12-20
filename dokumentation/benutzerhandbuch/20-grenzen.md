# Bekannte Grenzen und häufige Fragen

Nolphin ist noch in Entwicklung. Diese Seite sagt offen, was noch nicht geht.

## Was fehlt noch?

- **Suche:** Nach Besitzer, Gruppe und Berechtigungen lässt sich nicht suchen, Tags und Kommentare werden nicht durchsucht.
- **PDF und Medien:** Die Angaben kommen über die Programme `pdfinfo`, `pdftocairo` und `gst-discoverer-1.0`, nicht über eingebaute Bibliotheken. Ohne diese Programme gibt es nur einen Hinweis.
- **Regeln:** laufen nur, wenn du sie startest, und werden nicht gespeichert.
- **Versionskontrolle:** Symbole an den Dateien gibt es nur für Git, nicht für SVN oder Mercurial.
- **Handy-Austausch:** Die App gibt es nur für Android und nicht im Play Store. Sie ist ein eigenes Projekt und muss einmal von Hand aufs Handy (siehe Thema „Handy-Austausch“). Die Ordner sind fest vorgegeben: `~/Handy` für den Weg zum Handy, `~/Handy/Vom Handy` für den Weg zum PC. Einen anderen Basisordner kannst du nur über GSettings einstellen. Vom PC aus kannst du das Handy nicht durchsuchen.
- **Netzwerk:** SFTP, FTP und WebDAV hängen von den GVfs-Diensten deines Systems ab und sind nicht mit jedem Server geprüft.

## Häufige Fragen

### Eine Funktion zeigt „nicht installiert“ oder einen Hinweis.

Nolphin benutzt Programme, die auf dem System installiert sind. Unter **Werkzeuge → System → Diagnose**, Reiter **Systeminformationen**, siehst du, was fehlt. Unter Linux Mint installierst du es meist mit `sudo apt install <Paket>`:

| Funktion | Paket |
| -------- | ----- |
| PDF-Vorschau | `poppler-utils` |
| Audio- und Video-Angaben | `gstreamer1.0-tools` |
| Synchronisation | `rsync` |
| ZIP | `zip`, `unzip` |
| 7Z und weitere Archive | `p7zip-full` |
| ACL | `acl` |
| Verschlüsselung | `gnupg` |
| Git | `git` |
| GitHub auf der Git-Seite | `gh` |
| Handy-Austausch | `openssl`, `glib-networking` |

### Wo sind meine Tags und Sterne gespeichert?

Als Metadaten der Datei in deinem Benutzerkonto, über GVfs. Sie gehören zu der Datei auf diesem Rechner. Kopierst du sie auf ein anderes System, kommen die Angaben nicht mit.

### Kann ich eine gelöschte Datei zurückholen?

Was du **in den Papierkorb** verschiebst, liegt dort und lässt sich wiederherstellen. „Löschen“ entfernt Dateien endgültig.

### Das Programm verhält sich seltsam.

Öffne **Werkzeuge → System → Diagnose**, erstell bei Bedarf einen **Fehlerbericht** und beschreib, was passiert ist.

### Wie melde ich einen Fehler?

Nenn die Version von Nolphin und Linux Mint, beschreib das Problem und die Schritte, mit denen es sich nachstellen lässt, was du erwartet hast und was stattdessen passiert ist, und häng Fehlermeldungen an. Den Fehlerbericht aus der Diagnose kannst du gleich mitschicken.

### Läuft gerade die installierte Version oder ein Entwicklungsstand?

Startest du Nolphin aus dem Build-Ordner und nicht aus `/usr/…`, kennzeichnet es sich selbst:

- Im **Fenstertitel** steht **[Entwicklung]**.
- Unter **☰ Menü → Über Nolphin** und in der Diagnose unter **Systeminformationen** steht „Entwicklungsstand“. Die Diagnose nennt außerdem den Pfad, aus dem Nolphin gestartet wurde.
- Der Entwicklungsstand läuft unter einer eigenen Kennung. Er kann also **neben** der installierten Version offen sein, ohne in deren Fenster zu landen.

Die installierte Version hat keinen Zusatz im Titel.

---

[Zurück zur README](../../README.md)
