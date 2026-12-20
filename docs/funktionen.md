[Startseite](../README.md) | [← Der rechte Arbeitsbereich](arbeitsbereich.md) | [Einstellungen und Anpassung →](einstellungen.md)

# Funktionen im Detail

## Dateiverwaltung

Das meiste hier kommt aus Nemo: Reiter, geteilte Ansicht (F3), Symbol-, Listen- und Kompaktansicht, Kopieren und Verschieben mit Pause und Abbruch, Rückgängig und Wiederholen, Papierkorb, Ziehen und Ablegen, Zugriffsrechte und Netzwerkzugriff über GVfs (SMB, NFS, HTTP, HTTPS). Archiv- und Git-Vorgänge erscheinen im selben Fortschrittsfenster wie Kopiervorgänge.

**Gruppieren nach.** Im Band unter **Ansicht ▸ Gruppieren** (auch Ansicht ▸ Gruppieren nach in der Menüleiste und im Rechtsklick-Menü auf freier Fläche) teilt Nolphin die Dateien in Gruppen mit fetter Überschrift und Anzahl auf, in der Listen-, Symbol- und Kompaktansicht. Die Einteilung folgt dem Windows-Explorer:

| Gruppieren nach | Gruppen |
| --------------- | ------- |
| Änderungsdatum | Heute, Gestern, Diese Woche, Letzte Woche, Diesen Monat, Letzten Monat, Dieses Jahr, Letztes Jahr, Älter |
| Anfangsbuchstabe | A bis Z, 0-9, # für alles andere |
| Größe | Ordner, Leer, Sehr klein (unter 16 KB), Klein (bis 1 MB), Mittel (bis 128 MB), Groß (bis 1 GB), Sehr groß (bis 4 GB), Riesig |
| Typ | Ordner, danach je Dateityp |

Der Pfeil vor einer Überschrift klappt die Gruppe ein und aus, ein Klick auf ihren Namen wählt alle ihre Dateien aus (mit Strg zusätzlich zur Auswahl). In der Listenansicht klappen Links und Rechts die markierte Gruppe ein und aus. „Alle Gruppen einklappen/ausklappen“ stehen im selben Menü. Innerhalb einer Gruppe gilt die normale Sortierung. Die Wahl gilt pro Ordner und bleibt gespeichert, der Ordner Downloads ist von Anfang an nach Datum gruppiert. „Ansicht auf Vorgaben zurücksetzen“ schaltet sie wieder aus. Neue, gelöschte und geänderte Dateien landen sofort in der richtigen Gruppe, auch in eingeklappten Gruppen.

## Registerband

Statt langer Menüs liegen die Befehle in einem **Registerband** mit vier Reitern direkt unter der Titelleiste. Titelleiste und Fensterknöpfe zeichnet die Fensterverwaltung (Muffin) wie bei jedem anderen Fenster, also nach dem Theme und der Knopfanordnung aus den Systemeinstellungen. Reiterzeile, Band und Pfadleiste haben die Farbe der Werkzeugleiste des Themes. Alle Farben im Band sind benannte Farben des Themes, Symbole kommen aus dem Symbolthema (zuerst Mints XApp-Symbole, wie im übrigen Nolphin). Wer das Theme wechselt, sieht das Band sofort im neuen Aussehen.

| Reiter | Inhalt |
| ------ | ------ |
| Start | Abschnitte Zwischenablage, Organisieren, Neu, Öffnen, Auswählen |
| Teilen | An Handy, Handy-Austausch, Komprimieren, Mit Server verbinden, Netzwerk |
| Ansicht | Abschnitte Bereiche und Layout, Sortieren ▾, Gruppieren ▾, Abschnitte Größe und Anzeigen |
| Werkzeuge | Abschnitte Projekte, Ordner, Mehrere Dateien, System |
| Archiv | erscheint nur, wenn ein Archiv ausgewählt ist: Entpacken, Inhalt ansehen, Testen, Prüfsumme |
| Git | erscheint nur in einem Git-Repository: Status, Änderungen, Commit, Verlauf, Holen, Hochladen |

Ein **Abschnitt** steht im Band als ein Knopf. Ein Klick darauf zeigt seine Befehle an derselben Stelle, mit „‹ Zurück“ und dem Namen des Abschnitts davor, ein Klick auf den schon gewählten Reiter führt ebenfalls zurück. Was gerade nicht geht, ist ausgegraut statt zu verschwinden. Ein Doppelklick auf einen Reiter oder der Pfeil rechts klappt das Band auf die Reiterzeile ein. **☰ Menü** enthält das Seltene (neues Fenster, neuer Reiter, Arbeitsbereiche, Lesezeichen, Einstellungen, Hilfe, Schließen) und rechts die zuletzt besuchten Orte. Die alte Menüleiste ist ausgeblendet. **Alt** zeigt sie kurz, Ansicht ▸ Anzeigen ▸ Menüleiste blendet sie dauerhaft ein.

## Archive

| Packen und Entpacken | Nur Auslesen und Entpacken (über `7z`) |
| -------------------- | -------------------------------------- |
| ZIP, TAR, TAR.GZ, TAR.BZ2, TAR.XZ, TAR.ZST, TAR.LZ4, 7Z | CAB, ARJ, LZH, ISO, CPIO, RPM, DEB |
| Einzeldateien: XZ, ZST, LZ4 | |

Nolphin benutzt dafür die Werkzeuge, die auf dem System installiert sind. Fehlt eines, siehst du das, bevor du es brauchst. Der **Archiv-Manager** liest den Inhalt eines Archivs aus und ändert es gezielt, indem er Dateien hinzufügt, ersetzt oder entfernt. Er arbeitet mit denselben Werkzeugen.

## Vorschau und Metadaten

Bei **PDF-Dateien** liest `pdfinfo` Titel, Autor, Seitenzahl, Seitengröße und PDF-Version, `pdftocairo` erzeugt das Vorschaubild. Beide kommen aus dem Paket `poppler-utils`.

Bei **Audio und Video** liefert `gst-discoverer-1.0` aus `gstreamer1.0-tools` Dauer, Container, Codecs, Auflösung, Bildrate, Kanäle und Abtastrate.

**Sterne, Tags und Kommentar** speichert Nolphin als Metadaten der Datei über GIO und zeigt sie im Info-Panel.

Fehlt eines der Werkzeuge, steht im Panel ein Hinweis, und es werden keine erfundenen Werte angezeigt.

## Git

In einem Repository trägt jede Datei ein kleines Symbol mit ihrem Git-Status. Nolphin holt den Status im Hintergrund und hält ihn aktuell.

Rechtsklick ▸ **Git** öffnet die Git-Seite im Arbeitsbereich. Sie startet im Reiter **Schnell**, der für die meisten Tage reicht: Änderungen ansehen und vormerken, mit einer kurzen Nachricht committen (auf Wunsch gleich mit Push) und mit dem Server synchronisieren, abgleichen, pullen oder pushen. Ist nichts vorgemerkt, merkt der Commit alle Änderungen selbst vor.

Die weiteren Reiter gehen tiefer:

| Reiter | Was du dort machst |
| ------ | ------------------ |
| Änderungen | vormerken und zurücknehmen, Unterschiede ansehen, verschieben, löschen, verwerfen, Reset, Stash, nicht versionierte Dateien bereinigen, Repository anlegen oder klonen |
| Verlauf | Commits ansehen, als Graph oder pro Datei, Revert und Cherry-pick |
| Branches | anlegen, wechseln, umbenennen, löschen, zusammenführen, Rebase, Branches vergleichen, Standard-Branch festlegen |
| Server | Remotes verwalten, Fetch und Pull (Merge, Rebase, nur Fast-Forward), alle Spielarten von Push bis `--force-with-lease`, Testlauf, atomarer Push, Push-Verlauf |
| Tags | leichte und annotierte Tags, Versionsvorschlag, Tags hoch- und herunterladen |
| Konflikte | lokale und entfernte Fassung nebeneinander, farbig markiert, Bereiche einzeln oder die ganze Datei übernehmen, Merge abschließen |
| GitHub | über die GitHub-CLI `gh`: Repositories anlegen und veröffentlichen, Dateien, Collaborators, Pull Requests mit Reviews, Issues mit Labels und Meilensteinen, Actions, Releases |

Alle Befehle laufen mit sichtbarem Fortschritt und lassen sich abbrechen. Vor gefährlichen Aktionen fragt die Seite nach. Für den Reiter GitHub muss `gh` installiert und mit `gh auth login` angemeldet sein. Zugangsdaten verwalten Git und `gh` selbst, Nolphin speichert keine Passwörter.

## Werkzeuge

**Ordner vergleichen und synchronisieren.** Nolphin vergleicht zwei Ordner mit `rsync -n` und zeigt, was neu, geändert oder in Konflikt ist. Abgeglichen wird in eine Richtung, und im Ziel wird nie etwas gelöscht.

**Regeln anwenden.** Du legst Bedingungen fest (Dateityp, Name mit Platzhaltern, Größe, Änderungsdatum) und eine Aktion. Erst kommt die Vorschau, dann „Anwenden“. Regeln werden im Moment nicht dauerhaft gespeichert.

**Duplikate finden.** Gesucht wird nach Name, Größe oder Inhalt (über eine Prüfsumme), im gewählten Ordner samt Unterordnern. Gelöscht wird nur in den Papierkorb und erst nach deiner Bestätigung.

**Versionen.** Nolphin sichert Fassungen einer Datei in `~/.local/share/nolphin/versions`. Du kannst sie zurückholen, löschen und bei Textdateien mit der aktuellen Fassung vergleichen.

## Suche

Die Suche nach Dateinamen kennt Platzhalter (`*`, `?`), reguläre Ausdrücke (Schalter `.*`) und diese Operatoren:

| Eingabe | Bedeutung |
| ------- | --------- |
| `jahr bericht` | UND: beide Begriffe im Namen |
| `foto ODER bericht` | ODER, auch `OR` oder `\|`. UND bindet stärker als ODER. |
| `bericht NICHT entwurf` | NICHT, auch `NOT` oder `-entwurf` |
| `"mein bericht.txt"` | exakt: der ganze Name muss passen |

Groß- und Kleinschreibung spielt bei den Schlüsselwörtern keine Rolle. Willst du nach einem Wort suchen, das selbst „nicht“ oder „oder“ heißt, setz es in Anführungszeichen.

## Fenster, Reiter und Orte

Die **geteilte Ansicht** hat bis zu vier Bereiche, waagerecht oder senkrecht angeordnet. Bereiche lassen sich duplizieren, maximieren und schließen.

**Arbeitsbereiche** speichern Reiter, Teilung, Fenstergröße und Panels unter einem Namen. Laden, duplizieren und löschen kannst du sie im Panel. Beim Beenden merkt sich Nolphin außerdem die letzte Sitzung.

Unter **Gehe zu** findest du Verlauf, häufig besuchte Orte und die offenen Reiter. Im Menü Bearbeiten gibt es „Zwischenablage als Datei einfügen“.

## Terminal

Das Terminal (F4 oder Ansicht ▸ Terminal) öffnet sich in einem eigenen Fenster im aktuellen Ordner. Du kannst es frei verschieben und groß ziehen, der Arbeitsbereich rechts bleibt dabei für Vorschau, Git und Co. frei. Schließt du das Fenster, bleiben Shell, Reiter und Verlauf erhalten: F4 holt es an derselben Stelle zurück. Erst mit dem Dateifenster endet auch das Terminal.

Über sein Menü „Terminal“ legst du weitere Reiter an und schließt sie wieder. „Leeren“ (Strg+L) und „Zurücksetzen und leeren“ zeichnen danach den Prompt neu. Bearbeiten ▸ Einstellungen … öffnet die Terminal-Einstellungen im selben Fenster.

## Handy-Austausch

Der Austausch läuft **nur verschlüsselt** und braucht die Handy-App [Nolphin Handy](https://github.com/kaysiebke-cell/nolphin-handy). Sie ist ein eigenes Projekt, kommt mit dem reinen Android-Framework aus und braucht keine fremden Bibliotheken. Für Nolphin ist sie eine Erweiterung: Wer sie nicht nutzt, verliert nur den Handy-Austausch.

**Starten.** Wähl **Datei ▸ Handy ▸ Austausch öffnen …**. Nolphin startet den Austausch, zeigt rechts einen QR-Code und öffnet in der Hauptansicht den Ordner `~/Handy`. Einstellen musst du nichts. Der Eintrag **Handy** in der Seitenleiste unter „Mein Rechner“ öffnet nur diesen Ordner, darunter steht „Vom Handy“ für den Eingang. Ist die App verbunden, bekommt „Handy“ einen grünen Punkt.

**Verbinden.** In der App auf **„QR-Code scannen und verbinden“** tippen und den Code mit der Kamera der App erfassen. Die App verbindet sich sofort verschlüsselt und prüft über den Fingerabdruck im QR-Code, dass sie wirklich mit diesem PC spricht. Am besten hältst du das Handy ruhig und gerade vor den Bildschirm, etwa 15 bis 30 Zentimeter entfernt. Ein großer, heller QR-Code hilft.

**Vom Handy zum PC.** Die App schickt Dateien und ganze Ordner mit Unterordnern. Alles landet in `~/Handy/Vom Handy`, überschrieben wird nichts.

**Vom PC zum Handy.** Zieh Dateien auf **Handy** in der Seitenleiste oder wähl Rechtsklick ▸ **An Handy senden**. Beides kopiert die Dateien nach `~/Handy`. Alles, was direkt in diesem Ordner liegt (ohne Unterordner), kann das Handy laden. Die App holt neue Dateien von selbst nach `Download/Nolphin`.

**Dateimanager auf dem Handy.** Die App ist zugleich ein Dateimanager fürs Handy, mit Kopieren, Verschieben, Umbenennen, ZIP, Papierkorb und Speicheranalyse. Mehr dazu in der README des App-Projekts.

**Was der PC braucht.** `openssl` und `glib-networking` (siehe [Abhängigkeiten](DEPENDENCIES.md)). Fehlt eines davon, startet der Austausch nicht und sagt warum. Eine unverschlüsselte Ausweichlösung gibt es nicht. Die App kommt beim ersten Mal von Hand aufs Handy, etwa per USB. Danach aktualisiert sie sich selbst.

**Sicherheit.** Die Verbindung läuft über TLS mit einem selbst erstellten Zertifikat, das zu jedem Schlüssel neu entsteht. Die App nimmt nur genau dieses Zertifikat an, weil sein Fingerabdruck im Link steht. Dazu kommen ein 128-Bit-Schlüssel und weitere Grenzen: Verbindungen nur aus privaten Netzen, nichts wird überschrieben, nach 15 Minuten ohne Anfrage schaltet sich der Austausch ab, und ein Schlüsselwechsel oder „Beenden“ macht alle bisherigen Zugänge ungültig. Zeig den QR-Code nur deinem eigenen Handy, denn er enthält den Schlüssel. Wer im WLAN mitliest, kann mit dem verschlüsselten Verkehr nichts anfangen.

## GID-Projekte

**Projektliste.** Der Bereich „GID-Projekte“ sitzt in der Seitenleiste unter den Orten oder dem Ordnerbaum. Ein- und ausblenden lässt er sich über Ansicht ▸ Seitenleiste ▸ „GID-Projekte anzeigen“. Jedes Projekt ist ein lokaler Ordner. Bei Git-Repositories steht der aktuelle Branch daneben, den Nolphin direkt aus `.git/HEAD` liest, ohne `git` aufzurufen.

**Hinzufügen und Entfernen.** Neue Projekte kommen über die letzte Zeile „Projekt hinzufügen …“ in der Seitenleiste, über Gehe zu ▸ GID-Projekte oder über „Als GID-Projekt hinzufügen“ im Kontextmenü eines Ordners dazu. Entfernen nimmt nur den Eintrag aus der Liste, Dateien werden nie gelöscht. Gibt es einen Ordner nicht mehr, wird er markiert und bleibt stehen.

**README im Arbeitsbereich.** Ein Klick auf ein Projekt zeigt seine `README.md` (oder `README.markdown`) als fertig gesetzten Text, den du markieren und kopieren kannst. Fehlt die README, steht dort ein klarer Hinweis.

**Durch das Projekt klicken.** Links auf andere `.md`-Dateien öffnen diese im selben Panel, relativ zur gerade angezeigten Datei. Sprunglinks wie `#abschnitt` oder `datei.md#abschnitt` scrollen zur passenden Überschrift. Oben gibt es eine Leiste mit Zurück, Vor, der README des übergeordneten Ordners, der README des Projekts und Brotkrumen für den aktuellen Pfad. Links auf Ordner öffnen den Ordner in der Hauptansicht, Weblinks den Browser. Wählst du im Dateimanager eine `.md`-Datei aus, erscheint sie ebenfalls im Panel. Die Navigation endet an der Git-Wurzel des Projekts, Links nach außerhalb werden nicht geöffnet.

**Darstellung wie bei GitHub.** Überschriften mit Linie, Tabellen mit Ausrichtung und Streifen (zu breite scrollen waagerecht), Aufgabenlisten mit Kästchen, Zitate, Code, Trennlinien, fett, kursiv und durchgestrichen. Die Farben kommen aus dem aktiven GTK-Thema, hell wie dunkel.

**HTML wie bei GitHub.** Unterstützt werden `<p>`, `<div>` und `<center>` mit Ausrichtung, `<h1>` bis `<h6>`, `<details>` mit `<summary>` (zugeklappt, per Klick aufklappbar), `<kbd>`, `<sub>`, `<sup>`, `<br>` und `<img>` mit Breitenangabe.

**Bilder nur lokal.** Bilder aus dem Projektordner werden angezeigt und an die Breite des Panels angepasst. Bilder aus dem Netz lädt Nolphin absichtlich nie, an ihrer Stelle steht der Alternativtext. Die GID-Seite greift überhaupt nicht aufs Netz zu.

## Diagnose

Unter Hilfe ▸ Diagnose findest du das Protokoll, Systeminformationen mit den gefundenen Hilfswerkzeugen und den Status der geladenen Plugins. Von dort aus lässt sich auch ein Fehlerbericht erstellen.

## DEB-Paket erstellen

Der Ersteller (`src/nolphin-deb-builder.c`) setzt das Paket aus `debian-binary`, `control.tar.gz` und `data.tar.gz` selbst als `ar`-Archiv zusammen. Pflicht sind Paketname, Version, Architektur, Maintainer und Beschreibung. Sektion, Priorität, Abhängigkeiten und Homepage kannst du weglassen.

## CAD- und 3D-Dateien

| Format | Was Nolphin zeigt |
| ------ | ----------------- |
| STL | ASCII oder binär, bei binären Dateien die Zahl der Dreiecke |
| STEP/STP | Angaben aus dem Header: Beschreibung, Dateiname, Zeitstempel, Autor, Schema |
| FreeCAD `.FCStd` | Dokumentinformationen und das eingebettete Vorschaubild |
| IGES, OBJ, 3MF, DXF, DWG | Nolphin erkennt das Format. Wo es noch keine echte Vorschau gibt, steht das ausdrücklich da. |

## Prüfsummen, Verschlüsselung, ACL

Prüfsummen gibt es als MD5, SHA-1, SHA-256, SHA-512 und BLAKE2. Verschlüsselt wird mit GPG. Die ACL-Verwaltung läuft über `getfacl` und `setfacl`.

## Papierkorb und Auswahlen

Der Papierkorb wird nach einer einstellbaren Zeit geleert. Wird er größer als ein festgelegtes Limit, warnt Nolphin. Dateiauswahlen kannst du unter einem Namen speichern und später wiederherstellen.

---

[Weiter: Einstellungen und Anpassung →](einstellungen.md)
