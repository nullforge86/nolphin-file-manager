# Der rechte Arbeitsbereich

```text
┌──────────────────────────────────────────────────────────────────┐
│ Titelleiste des Systems                                 – + ×    │
│ ☰ Menü  Start Teilen Ansicht Werkzeuge                           │
│ Registerband / Adresse                                           │
├──────────────┬──────────────────────────┬────────────────────────┤
│ Seitenleiste │ Hauptansicht             │ Arbeitsbereich         │
│ Orte         │ Dateien und Ordner       │   Vorschau (Ruhelage)  │
│              │                          │   Eigenschaften        │
│              │                          │   Archiv               │
│ GID-Projekte │                          │   Suche                │
│              │                          │   Git                  │
│              │                          │   DEB-Ersteller        │
│              │                          │   Massenumbenennung    │
│              │                          │   Archiv-Manager       │
│              │                          │   Arbeitsbereiche      │
│              │                          │   Diagnose             │
│              │                          │   Duplikate, Versionen │
│              │                          │   Synchronisation      │
│              │                          │   Regeln               │
│              │                          │   GID-Projekt (README) │
├──────────────┴──────────────────────────┴────────────────────────┤
│ Statusleiste                                                     │
└──────────────────────────────────────────────────────────────────┘
```

Der Arbeitsbereich ist ein fester Platz rechts neben der Dateiansicht. Jedes Werkzeug öffnet sich dort, keines bringt ein eigenes Fenster mit, auch „Mit Server verbinden“ nicht mehr. Ganz rechts am Fensterrand steht eine schmale Symbolleiste mit Vorschau, Eigenschaften, Komprimieren, Handy und Git, die selteneren Werkzeuge liegen hinter ⋮. Ein Klick öffnet das Werkzeug, ein zweiter Klick auf dasselbe Symbol schließt den Arbeitsbereich. Das Handy-Symbol öffnet nur die Seite, der Austausch startet erst mit „Starten“. Wenn du ein Panel schließt, kehrt der Bereich zur Vorschau zurück. Die einzige Ausnahme ist das Terminal (F4): Es hat ein eigenes Fenster, damit der Arbeitsbereich daneben frei bleibt (siehe [Funktionen im Detail](funktionen.md#terminal)).

## Gleiche Breite für alle Seiten

Der Arbeitsbereich ist für alle Werkzeuge gleich breit. Du musst ihn nicht mehr bei jedem Werkzeug neu aufziehen. Die Breite richtet sich nach dem Fenster: ein Viertel der Fensterbreite, mindestens 360 und höchstens 640 Bildpunkte. Ziehst du den Teiler selbst, merkt sich Nolphin deinen Anteil am Fenster und nimmt ihn für alle Seiten.

Der Inhalt passt sich dieser Breite an, nicht umgekehrt:

- Beschriftung und Eingabefeld stehen nebeneinander. Wird es eng, rückt die Beschriftung über das Feld.
- Knopfreihen brechen in die nächste Zeile um. Hat eine Reihe nur eine Zeile, wandern Knöpfe, die nicht mehr passen, ins Menü **⋮** am Ende der Reihe.
- Reiter, die nicht nebeneinander passen, werden zu einer Auswahlliste über der Seite.
- Erklärungen sind kurz gehalten. Mehr steht im Tooltip, wenn du mit der Maus über ein Feld fährst.
- Zusatzfelder erscheinen erst, wenn du sie brauchst, etwa die Einstellungen zur Nummer bei der Massenumbenennung.

Die README-Ansicht der GID-Projekte ist ausgenommen. Sie behält ihre eigene Breite, die du mit dem Teiler einstellst.

> **Hinweis:** Ist das Fenster sehr schmal, hat die Dateiansicht Vorrang. Der Arbeitsbereich wird dann schmaler, und du kannst seinen Inhalt waagerecht verschieben.

| Panel | So öffnest du es | Was es zeigt |
| ----- | ---------------- | ------------ |
| Vorschau und Information | **F11** | Vorschau und Dateiinformationen. Hierhin kehrt der Arbeitsbereich zurück. |
| Eigenschaften | Symbolleiste rechts, Start → Öffnen → Eigenschaften, Rechtsklick | Zugriffsrechte, Besitzer, Gruppe, ACL |
| Archiv | Symbolleiste rechts, Teilen → Komprimieren, Rechtsklick | Dateien packen |
| Archiv-Manager | Reiter Archiv → Inhalt ansehen, Rechtsklick „Archiv öffnen …“ | Inhalt eines Archivs, Hinzufügen, Ersetzen, Entfernen, Prüfen, Entpacken |
| Suche | Suchaktion | Such- und Filterleiste |
| Git | Symbolleiste rechts, Werkzeuge → Projekte → Git, Rechtsklick „Git“ | Git-Seite mit Reitern von Schnellstart bis GitHub |
| DEB-Ersteller | Werkzeuge → System → DEB bauen | `.deb`-Paket aus Dateien und Ordnern |
| Massenumbenennung | Menü | Umbenennen mit Vorschau |
| Arbeitsbereiche | ☰ Menü → Arbeitsbereiche …, ⋮ | Layout speichern, laden, duplizieren, löschen |
| Diagnose | Werkzeuge → System → Diagnose, ⋮ | Protokoll, Systeminformationen, Plugin-Status, Fehlerbericht |
| Duplikate | Werkzeuge → Ordner → Duplikate, ⋮ | gleiche Dateien finden und in den Papierkorb legen |
| Versionen | Werkzeuge → Ordner → Versionen, ⋮ | Versionen einer Datei sichern, vergleichen, zurückholen |
| Synchronisation | Werkzeuge → Ordner → Abgleichen, ⋮ | zwei Ordner vergleichen und abgleichen |
| Regeln | Werkzeuge → Ordner → Regeln, ⋮ | Bedingung und Aktion auf einen Ordner anwenden, mit Vorschau |
| Handy-Austausch | Teilen → Handy-Austausch, Handy-Symbol rechts | QR-Code, Link und die Liste der empfangenen Dateien. Aufs Handy schickst du Dateien, indem du sie auf „Handy“ ziehst oder Rechtsklick → An Handy senden wählst. Die App holt sie dann von selbst ab. |
| GID-Projekt | Seitenleiste „GID-Projekte“, ⋮ → GID-Projekte | `README.md` des Projekts in der Darstellung von GitHub, mit Navigation durch verlinkte Markdown-Dateien |

Klassische Dialoge gibt es nur noch dort, wo sie hingehören: Dateiauswahl, Rückfragen vor dem Löschen oder Überschreiben, Fehlermeldungen, Zugangsdaten beim Einhängen und „Über Nolphin“.

## So sehen die Panels aus

### Eigenschaften

Zugriffsrechte, Besitzer und Gruppe, dazu weitere Benutzer und Gruppen über ACL. Das Hauptfenster bleibt dabei offen.

![Eigenschaften-Panel für den Ordner „Bilder“ mit Zugriffsrechten und ACL-Bereich](../../ressourcen/bilder/panel-eigenschaften.png)

### Symbol auswählen

Ein neues Symbol für einen Ordner oder eine Datei. Die Kategorie wählst du oben aus einer Liste, die Suche läuft beim Tippen über alle Symbole.

![Panel zur Symbolauswahl mit Kategorien und Suchfeld](../../ressourcen/bilder/panel-symbol-waehlen.png)

### Git

Rechtsklick → **Git** öffnet die Git-Seite. Sie startet im Reiter **Schnell**, der den Alltag in drei Schritten abdeckt: Änderungen ansehen und vormerken, committen, mit dem Server abgleichen. Die übrigen Reiter (Änderungen, Verlauf, Branches, Server, Tags, Konflikte, GitHub) sind für alles, was darüber hinausgeht. Oben steht immer eine Leiste mit Fetch, Pull, Push und Status. Liegt der Ordner in keinem Repository, sagt die Seite das und bietet an, eines anzulegen oder zu klonen.

![Git-Panel mit den Schritten Änderungen, Speichern und Server sowie der Statusliste](../../ressourcen/bilder/panel-git.png)

Im Ordner selbst zeigen kleine Symbole an den Dateien den Git-Status: Häkchen für hinzugefügt, Ausrufezeichen für geändert, Plus für noch nicht versioniert.

![Dateien eines Git-Ordners mit Overlay-Symbolen](../../ressourcen/bilder/git-overlays.png)

### Archiv

Name, Format und Zielort wählen. Passwort und Aufteilung in Teilarchive findest du unter „Passwort und Teilarchive“.

![Archiv-Panel mit Dateiname, Format ZIP, Ort und erweiterten Optionen](../../ressourcen/bilder/panel-archiv.png)

### Archiv-Manager

Bei einem vorhandenen Archiv zeigt „Archiv öffnen …“ den Inhalt. Von dort aus kannst du entpacken, Dateien hinzufügen, ersetzen, entfernen oder das Archiv prüfen.

| Kontextmenü eines Archivs | Archiv-Manager |
| --- | --- |
| ![Kontextmenü einer ZIP-Datei mit Archiv-Einträgen](../../ressourcen/bilder/kontextmenue-archiv.png) | ![Archiv-Manager mit Inhaltsliste einer ZIP-Datei](../../ressourcen/bilder/panel-archiv-manager.png) |

### DEB-Ersteller

Paketname, Version, Beschreibung und Ersteller eintragen, Dateien und Ordner mit ihrem Zielpfad hinzufügen, Paket bauen.

![DEB-Ersteller-Panel mit ausgefüllten Eingabefeldern und leerer Dateiliste](../../ressourcen/bilder/panel-deb-ersteller.png)

### Terminal (F4)

Das Terminal ist kein Panel mehr, sondern hat ein eigenes Fenster. Es startet im aktuellen Ordner, lässt sich frei verschieben und vergrößern und lässt den Arbeitsbereich frei. Über das Menü „Terminal“ öffnest du weitere Reiter oder schließt sie. „Leeren“ und „Zurücksetzen und leeren“ räumen die Ausgabe weg und zeichnen den Prompt neu. Mehr dazu unter [Funktionen im Detail](funktionen.md#terminal).

### Vorschau und Metadaten

PDF und Video bekommen eine Vorschau mit ihren Eckdaten. Zu jeder Datei kannst du Sterne, Tags und einen Kommentar festhalten.

| PDF | Video |
| --- | --- |
| ![Vorschau einer PDF-Datei mit Titel, Autor, Seiten und Seitengröße](../../ressourcen/bilder/vorschau-pdf.png) | ![Vorschau eines Videos mit Dauer, Codec, Auflösung und Bildrate](../../ressourcen/bilder/vorschau-video.png) |

![Info-Panel eines Bildes mit vier Sternen, Tags und Kommentar](../../ressourcen/bilder/info-bewertung.png)

### Werkzeuge

Die Werkzeuge liegen im Registerband unter **Werkzeuge**. Jedes zeigt erst eine Vorschau und ändert erst etwas, wenn du es bestätigst.

![Reiter Werkzeuge mit den Abschnitten Projekte, Ordner, Mehrere Dateien und System](../../ressourcen/bilder/band-werkzeuge.png)

| Duplikate | Versionen |
| --- | --- |
| ![Duplikate-Panel mit einer Gruppe gleicher Dateien](../../ressourcen/bilder/panel-duplikate.png) | ![Versionen-Panel mit zwei gespeicherten Versionen und Unterschieden](../../ressourcen/bilder/panel-versionen.png) |
| **Synchronisation** | **Regeln** |
| ![Synchronisations-Panel mit Neu, Geändert und Konflikt](../../ressourcen/bilder/panel-sync.png) | ![Regeln-Panel mit Bedingung, Aktion und Vorschau](../../ressourcen/bilder/panel-regeln.png) |

### Massenumbenennung

Suchen und Ersetzen, Nummerieren, und daneben siehst du gleich, wie die neuen Namen aussehen.

![Massenumbenennung mit Suchen, Ersetzen und Nummerierung](../../ressourcen/bilder/panel-massenumbenennung.png)

### Geteilte Ansicht und Arbeitsbereiche

Ein Fenster kann bis zu vier Bereiche haben, jeder mit eigenem Ort und eigenen Reitern. Ein fertiges Layout wählst du über den Pfeil neben dem Split-Knopf oder in der Menüleiste (**Alt**) unter *Ansicht → Geteilte Ansicht → Layout*: zwei oder drei Spalten, 2×2, ein großer Bereich mit zwei kleinen oder zwei Zeilen. Vorhandene Bereiche und ihre Reiter bleiben beim Wechsel erhalten.

Mit Strg+Alt+1 bis 4 springst du in einen bestimmten Bereich, mit Alt+Umschalt+Links zurück in den zuletzt aktiven. Strg+Alt+0 blendet kurz die Nummern der Bereiche ein, Strg+Alt+X tauscht den aktiven Bereich mit dem nächsten. Ist in den Einstellungen „Reiter des letzten Fensters beim Start wiederherstellen“ eingeschaltet, kommt das zuletzt gewählte Layout nach einem Neustart wieder. Wer ein Layout öfter braucht, speichert es als Arbeitsbereich.

| Layout-Auswahl | Geteilte Ansicht |
| --- | --- |
| ![Layout-Auswahl mit fünf Kacheln: zwei Spalten, drei Spalten, 2×2, ein großer Bereich plus zwei, zwei Zeilen](../../ressourcen/bilder/layout-auswahl.png) | ![Reiter Ansicht mit dem geöffneten Abschnitt Bereiche](../../ressourcen/bilder/band-ansicht-bereiche.png) |
| ![Vier Bereiche im Raster mit verschiedenen Ordnern und sichtbarem Abstand](../../ressourcen/bilder/ansicht-vier-bereiche.png) | |
| ![Das ☰ Menü mit Arbeitsbereiche … und den zuletzt besuchten Orten](../../ressourcen/bilder/band-menue.png) | ![Arbeitsbereiche-Panel mit einem gespeicherten Arbeitsbereich](../../ressourcen/bilder/panel-arbeitsbereiche.png) |

### ☰ Menü und Symbolleiste rechts

Das **☰ Menü** links vor den Reitern enthält, was du selten brauchst: neue Fenster und Reiter, Arbeitsbereiche, Lesezeichen, Einstellungen, Hilfe und Tastenkürzel. Rechts daneben stehen die zuletzt besuchten Orte. Am **rechten Fensterrand** öffnet eine schmale Symbolleiste die häufigen Werkzeuge mit einem Klick, hinter **⋮** liegen die übrigen.

| ☰ Menü | ⋮ Weitere Werkzeuge |
| --- | --- |
| ![Das ☰ Menü mit den Befehlen links und den zuletzt besuchten Orten rechts](../../ressourcen/bilder/band-menue.png) | ![Die Symbolleiste am rechten Rand mit aufgeklappten weiteren Werkzeugen](../../ressourcen/bilder/leiste-weitere.png) |

### Diagnose

Protokoll, Systeminformationen samt gefundener Werkzeuge, Plugin-Status und Fehlerbericht an einem Ort.

![Diagnose-Panel mit Systeminformationen und gefundenen Werkzeugen](../../ressourcen/bilder/panel-diagnose.png)

### GID-Projekte

Deine lokalen Projektordner stehen unten in der Seitenleiste, bei Git-Repositories mit dem aktuellen Branch. Rechts erscheint die `README.md` des gewählten Projekts so, wie GitHub sie zeigt: Überschriften mit Linie, Tabellen, Aufgabenlisten, Zitate, Bilder, Codeblöcke und aufklappbare Abschnitte. Links auf andere Markdown-Dateien öffnen sich im selben Panel, eine Leiste oben bringt dich zurück, vor oder zur Projekt-README.

![Seitenleiste mit drei GID-Projekten und rechts die README des Projekts „webseite“ mit Tabelle, Aufgabenliste, Bild und Codeblock](../../ressourcen/bilder/gid-projekte.png)

Ein Projekt fügst du über die letzte Zeile „Projekt hinzufügen …“ oder über **Werkzeuge → Projekte → Als GID-Projekt** hinzu. Ein Rechtsklick auf ein Projekt zeigt, was du damit machen kannst:

| Kontextmenü eines Projekts |
| --- |
| ![Kontextmenü eines GID-Projekts: README anzeigen, Im Dateimanager öffnen, Aus GID-Projekten entfernen, Projekt hinzufügen](../../ressourcen/bilder/gid-kontextmenue.png) |

---

[Zurück zur README](../../README.md)
