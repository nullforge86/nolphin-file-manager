# Änderungsprotokoll

Format: REQUIREMENT, DATEI, ÄNDERUNG, WARUM, TEST. Stand: 20. Dezember 2026.
Unter TEST steht nur, was tatsächlich ausgeführt wurde: **Meson** = automatischer Test in `test/`, **GUI** = von Hand in der laufenden Anwendung geprüft.

## Arbeitsbereich: feste Breite und Raster
- REQUIREMENT: Die rechte Leiste soll eine einheitliche Breite haben und der Inhalt sich an die Fensterbreite anpassen. Was zu breit oder überladen ist, kommt in ein Auswahlmenü. Die README-Anzeige ist ausgenommen.
- DATEI: `src/nolphin-panel-layout.{c,h}` (neu), `src/nolphin-window.c`, `src/nolphin-window-private.h`, `libnolphin-private/org.nolphin.gschema.xml`, `libnolphin-private/nolphin-global-preferences.h`, `src/nolphin-workspace-panel.c`, `src/nolphin-git-page.c`, `src/nolphin-diagnostics.c`, `src/nolphin-duplicates.c`, `src/nolphin-versions.c`, `src/nolphin-sync.c`, `src/nolphin-rules.c`, `src/nolphin-phone.c`, `src/nolphin-connect-server-dialog.c`, `src/nolphin-properties-panel.c`, `src/meson.build`, `test/test-nolphin-panel-layout.c`.
- ÄNDERUNG: Breite = Anteil an der Fensterbreite (neuer Schlüssel `workspace-share`, Standard 25 %), mindestens 360, höchstens 640 Bildpunkte; gespeichert wird nur, wenn der Benutzer den Teiler zieht. Neue Bausteine: Formular (Beschriftung neben oder über dem Feld), Knopfreihe (Umbruch oder „⋮“-Menü), Reiter mit Auswahlliste. Alle Werkzeugseiten darauf umgebaut, einheitlicher Rand von 10 Bildpunkten, Beschriftungen gekürzt, Details in Tooltips. Die Seite „gid“ (README) behält ihre gespeicherte Breite (`preview-width`).
- WARUM: Vorher bestimmte die breiteste Seite die Leiste (Git 642 Bildpunkte), und jede Änderung wurde als neue Breite gespeichert. Die Leiste wanderte, man musste sie immer wieder von Hand ziehen.
- TEST: Meson „Panel layout test“ (Formular, Umbruch, „⋯“-Menü, Reiter-Auswahlliste bleibt stehen, Rand); alle 28 Meson-Tests grün. GUI unter Xvfb: Mindestbreite aller Seiten gemessen (alle ≤ 336, Git 289), Vorschau, Git, Server verbinden, Duplikate, Abgleichen, Diagnose, Regeln, Massenumbenennung, Versionen und Archiv bei 1600 Bildpunkten Fensterbreite angesehen.
  Nicht in der Oberfläche angesehen: DEB-Ersteller, Archiv-Manager, Arbeitsbereiche, Handy (nur gemessen).

## Eigenschaften und Terminal-Knopf
- REQUIREMENT: Die Eigenschaften-Seite soll wie die anderen Seiten im Raster stehen. Die Kategorien der Symbolauswahl sollen in eine Auswahlliste. Das Terminal soll im Registerband mit einem Klick erreichbar sein, ohne doppelte Einträge.
- DATEI: `src/nolphin-properties-panel.c`, `src/nolphin-ribbon.c`, `src/nolphin-view.c`, Benutzerhandbuch (`15-terminal.md`, `16-sicherheit.md`, `arbeitsbereich.md`, `funktionen.md`).
- ÄNDERUNG: Eigenschaften: alle Beschriftungen in einer gemeinsamen Spalte (GtkSizeGroup), Formular statt fester Tabelle, Haken und Knöpfe in umbrechenden Reihen, Rand 10 Bildpunkte; „Lesen/Schreiben auf Inhalt anwenden“ heißt „Auf Inhalt übertragen“. Symbolauswahl: Kategorien als Auswahlliste über dem Raster, Spaltenzahl nach Breite, Knopf „Durchsuchen“ entfällt (die Suche läuft beim Tippen); die Spaltenbreite wird nach dem Einteilen gesetzt. Registerband: „Terminal“ steht direkt unter „Werkzeuge“; „Terminal hier“ unter „System“ und „Terminal“ unter „Ansicht → Bereiche“ entfallen; „System“ hat ein Zahnrad statt des Terminal-Symbols. Tooltip „im gewähltem Ordner“ korrigiert.
- WARUM: Die ACL-Reihe und die nicht sichtbare Symbolauswahl machten die Seite breiter als die Leiste, rechts fehlte der Rand. Das Symbolraster blieb beim ersten Öffnen leer, weil GTK eine Breitenänderung mitten im Einteilen verwirft. Die Gruppe „System“ sah aus wie der Terminal-Knopf, öffnete aber nur die Gruppe.
- TEST: alle 28 Meson-Tests grün. GUI unter Xvfb: Eigenschaften eines Ordners, Symbolauswahl (Kategorie wechseln, Suche „folder“), Registerband „Werkzeuge“, „System“ und „Ansicht → Bereiche“, Klick auf „Terminal“ öffnet das Terminal-Fenster. Auf dem Cinnamon-Desktop des Benutzers: „Terminal hier“ der installierten Version öffnet das Terminal.

## Vorschau und Metadaten
- REQUIREMENT: Erweiterte Vorschau (PDF, Video, Audio); Bewertung, Tags, Kommentar.
- DATEI: `libnolphin-private/nolphin-media.{c,h}`, `src/nolphin-preview.c`.
- ÄNDERUNG: Eckdaten über `pdfinfo`, Vorschaubild über `pdftocairo`, Audio/Video über `gst-discoverer-1.0` (GSubprocess, keine Shell). Bewertung, Tags und Kommentar im Info-Panel, gespeichert als GIO-Metadaten. Fehlt ein Werkzeug, erscheint ein Hinweis.
- WARUM: Poppler-GLib- und GStreamer-Entwicklungspakete sind nicht installiert (würde `sudo` brauchen).
- TEST: Meson „Media info test“ (MIME-Typen, PDF-Seitenzahl); GUI: PDF, MP4, Bewertung/Tags/Kommentar.

## Git-Overlays
- REQUIREMENT: Git-Status als Symbol an Dateien.
- DATEI: `libnolphin-private/nolphin-git-overlay.{c,h}`, `libnolphin-private/nolphin-file.c`.
- ÄNDERUNG: Status je Repository asynchron geladen und zwischengespeichert, Emblem je Status.
- WARUM: Git-Zustand im Ordner sichtbar machen, ohne Panel zu öffnen.
- TEST: Meson „Git overlay test“; GUI: Ordner mit hinzugefügter, geänderter, unversionierter Datei.

## Archiv-Manager
- REQUIREMENT: Archive auflisten und gezielt ändern.
- DATEI: `libnolphin-private/nolphin-archive-manage.{c,h}`, `src/nolphin-workspace-panel.c`.
- ÄNDERUNG: Auflisten, Hinzufügen, Ersetzen, Entfernen, Extrahieren über die Systemwerkzeuge; Panel „Archiv-Manager“.
- WARUM: Archive sollen im Arbeitsbereich bearbeitbar sein (Abschnitt 58.1, Panel statt Dialog).
- TEST: Meson „Archive manager test“ (ZIP: auflisten, hinzufügen, entfernen, extrahieren); GUI: Auflisten und Panel bei ZIP.
  Nicht in der Oberfläche getestet: Hinzufügen/Entfernen über die Knöpfe.

## Werkzeuge: Synchronisation, Regeln, Duplikate, Versionen
- REQUIREMENT: Ordner abgleichen, Regeln anwenden, Duplikate finden, Versionen.
- DATEI: `src/nolphin-sync.c`, `nolphin-rules.c`, `nolphin-duplicates.c`, `nolphin-versions.c`, `nolphin-tools.{c,h}`, `src/nolphin-workspace-panel.c`.
- ÄNDERUNG: Vier Panels mit Vorschau vor jeder Änderung; Sync über `rsync` nur einseitig und ohne Löschen im Ziel; Duplikate nur in den Papierkorb; Versionen unter `~/.local/share/nolphin/versions`. Regeln werden nicht dauerhaft gespeichert.
- WARUM: geplante Funktionen aus Phase 3.
- TEST: GUI: Vergleich mit Neu/Geändert/Konflikt, Regelvorschau, Duplikatgruppe, zwei Versionen mit Unterschieden. Keine Meson-Tests.

## Fenster, Arbeitsbereiche, Gehe zu
- REQUIREMENT: Geteilte Ansicht bis vier Bereiche, Arbeitsbereiche, Verlauf/Häufig/Reiter.
- DATEI: `src/nolphin-window.c`, `nolphin-window-pane.c`, `nolphin-window-slot.{c,h}`, `nolphin-notebook.{c,h}`, `nolphin-window-menus.c`, `nolphin-window-bookmarks.c`.
- ÄNDERUNG: Layoutbaum für die Teilung, Speichern/Laden/Duplizieren/Löschen von Arbeitsbereichen (`~/.config/nolphin/workspaces`), letzte Sitzung.
- WARUM: geplante Funktionen aus Phase 2/3.
- TEST: GUI: Vier Bereiche, Arbeitsbereich speichern. Layout-Speichern beim Schließen mit drei oder vier Bereichen nicht geprüft.

## Diagnose und Einstellungen
- REQUIREMENT: Diagnose mit Fehlerbericht; Einstellungen exportieren, importieren, zurücksetzen.
- DATEI: `src/nolphin-diagnostics.{c,h}`, `src/nolphin-file-management-properties.c`, `src/nolphin-main.c`.
- ÄNDERUNG: Panel mit Protokoll, Systeminformationen, Plugin-Status, Fehlerbericht; drei Knöpfe auf den Einstellungsseiten.
- TEST: GUI: Systeminformationen. Export/Import/Zurücksetzen nur als dconf-Ablauf geprüft, nicht über die Knöpfe.

## Suche mit Operatoren
- REQUIREMENT: Erweiterte Suche, Abschnitt 33 (UND, ODER, NICHT, exakte Übereinstimmung, Platzhalter).
- DATEI: `libnolphin-private/nolphin-search-expression.{c,h}`, `libnolphin-private/nolphin-search-engine-advanced.c`.
- ÄNDERUNG: Neues Modul parst den Suchtext in ODER-Gruppen aus UND-Begriffen mit optionalem NICHT; die Engine nutzt es statt der festen Liste von Mustern. Ohne Operatoren bleibt das alte Verhalten (Leerzeichen = UND, Begriff = „enthält“).
- WARUM: Die Operatoren fehlten; reguläre Ausdrücke und Platzhalter gab es schon.
- TEST: Meson „Search expression test“ (Ausdrücke) und „Search Engine test“ (Suche in Temp-Ordner); GUI: „notizen ODER tabelle NICHT kopie“.
  Nicht umgesetzt: Suche in Tags und Kommentaren, Kriterien Besitzer/Gruppe/Berechtigungen.

## Tests statt Demo-Programme
- REQUIREMENT: Nur Getestetes gilt als implementiert (Abschnitt „Implementiert“).
- DATEI: `test/test-copy.c`, `test/test-nolphin-search-engine.c`, `test/test-nolphin-directory-async.c`, `test/meson.build`.
- ÄNDERUNG: Die drei Demo-Programme aus dem Nemo-Ursprung (Argumente nötig bzw. Endlosschleife) prüfen jetzt Ergebnisse in einem Temp-Ordner; `test-copy` behält mit Argumenten den manuellen Modus.
- TEST: `meson test -C build`: 20 von 20 bestanden.

## Entscheidung zu Regeln, SVN und Mercurial
- Regeln werden nur manuell auf einen gewählten Ordner angewendet; automatisches Auslösen ist nicht vorgesehen und wird nicht gebaut.
- SVN/Mercurial-Overlays sind nicht geplant, die Programme sind nicht installiert; nicht gebaut.

## Eingebaute Hilfe
- REQUIREMENT: Hilfe zu den Funktionen von Nolphin, geöffnet wie die Einstellungen (im Hauptbereich statt in einem Fenster).
- DATEI: `src/nolphin-help.{c,h}`, `src/nolphin-window-menus.c`, `docs/hilfe/*.md`, `docs/meson.build`, `src/meson.build`, `po/POTFILES.in`.
- ÄNDERUNG: Neue Seite „help“ im Inhalts-Stack des Hauptfensters: Themenliste mit Suchfeld links, rechts das Thema als Markdown (Überschriften, Tabellen, Bilder, Links) in der Markdown-Ansicht der GID-Projekte. 20 Themen unter `docs/hilfe/` mit den Bildern aus `docs/bilder/`; installiert nach `<datadir>/nolphin/help/`. Das Verzeichnis wird über `NOLPHIN_HELPDIR`, die Installation oder `docs/` neben dem Build-Ordner gefunden. Bilder sind auf 720 Pixel Breite begrenzt (`nolphin_markdown_view_set_max_image_width`, neue Option der Markdown-Ansicht; Standard unverändert). Links `hilfe:<thema>` springen zwischen Themen. F1 und Hilfe → Alle Themen öffnen die Seite; Esc oder „Schließen“ führt zurück.
- WARUM: Bisher öffnete F1 die GNOME-Hilfe, die Nolphin-Funktionen nicht kennt.
- TEST: GUI: F1, Themenwechsel, Link in der Themenübersicht, Themensuche („rsync“), Esc. Die Texte habe ich gegen den Code geprüft (Menüeinträge, Auswahllisten, Verhalten); nicht jede Aussage wurde in der Oberfläche ausprobiert.

## Entwicklungsstand erkennbar machen
- REQUIREMENT: Installierte Version und Build-Ordner-Stand sollen sich unterscheiden lassen und nebeneinander laufen.
- DATEI: `src/nolphin-diagnostics.{c,h}`, `src/nolphin-main-application.c`, `src/nolphin-window.c`, `src/nolphin-window-menus.c`, `docs/hilfe/20-grenzen.md`.
- ÄNDERUNG: `nolphin_is_development_build()` prüft, ob das Programm nicht unter `/usr/` liegt. Dann gilt die Anwendungs-ID `org.Nolphin.Dev`, der Fenstertitel trägt „[Entwicklung]“, Über-Dialog und Systeminformationen nennen den Entwicklungsstand und den Startpfad.
- WARUM: Beide Stände teilten sich den D-Bus-Namen; ein Start aus dem Build-Ordner konnte in der installierten Instanz landen und war nicht zu unterscheiden.
- TEST: GUI: Build-Ordner-Stand zeigt „[Entwicklung]“ und meldet `org.Nolphin.Dev` am Session-Bus. Das installierte Paket enthält diese Änderung erst nach einem Neubau.

## Installation als Paket
- Das Paket kollidierte mit `nemo-data` bei zehn Menü-Symbolen (`menu-*.png`); sie werden nicht mehr ins System-Icon-Verzeichnis installiert (sie stecken in der Programm-Ressource).
- Eine ältere Installation unter `/usr/local` (Schema, Programm) überdeckte das Paket und musste entfernt werden.

## Vorschau in der Dateiauswahl
- REQUIREMENT: Auswahldialoge zeigen rechts die Vorschau der markierten Datei, auch beim Hochladen in anderen Programmen.
- DATEI: `libnolphin-private/nolphin-file-chooser-preview.{c,h}`, `gtk-module/`, `src/nolphin-workspace-panel.c`, `src/nolphin-file-management-properties.c`, `src/nolphin-template-config-widget.c`, `src/nolphin-properties-panel.c`, `debian/nolphin.install`.
- ÄNDERUNG: Gemeinsamer Baustein hängt an einen GtkFileChooser ein Vorschau-Widget (Bild, Vorschaubild, Textanfang oder Symbol; Name, Typ, Größe, Datum). Er ist in Nolphins Dialoge zum Dateiauswählen eingebaut. Zusätzlich lädt das GTK-Modul `libnolphin-preview-module.so` (installiert nach `<libdir>/gtk-3.0/modules`) den Baustein in „Datei öffnen“-Dialoge anderer GTK-3-Programme, sofern dort keine eigene Vorschau gesetzt ist. Aktiviert wird es pro Benutzer über die Umgebungsvariable `GTK3_MODULES` (`~/.xsessionrc`, wird in der X11-Sitzung vor dem Mint-Skript `80xapp-gtk3-module` gelesen). Die GTK-Einstellung `gtk-modules` (`settings.ini`) und `enabled-gtk-modules` von Cinnamon haben auf dem Testsystem nicht gewirkt.
- WARUM: Der Hochladen-Dialog gehört dem aufrufenden Programm; ein GTK-Modul ist der Weg, ihn von außen zu ergänzen, ohne einen eigenen Portal-Dienst zu bauen.
- TEST: In einem getrennten Display (Xephyr): Dialog mit Modul über `GTK_MODULES`, `settings.ini` und `GTK3_MODULES` (ohne Hilfsvariablen für den Modulpfad), Vorschau von Bild und Textdatei. Fehler beim ersten Wurf: In C-Programmen lädt GTK das Modul in `gtk_init()` vor der ersten Widget-Klasse, `g_signal_lookup("map")` lieferte 0 und der Haken fehlte (mein Python-Test hatte das verdeckt, `zenity` hat es gezeigt); behoben mit `g_type_class_ref (GTK_TYPE_WIDGET)` und erneut mit `zenity` geprüft. Zweiter Fehler: `xdg-desktop-portal-gtk` setzt selbst ein einfaches `GtkImage` als Vorschau; das Modul überging solche Dialoge. Nun wird ein `GtkImage`-Vorschau-Widget ersetzt, das alte bleibt referenziert (ohne das stürzt der Dienst im eigenen Handler ab, `gtk_image_set_from_pixbuf` auf freigegebenem Widget). Im echten Portal-Dialog geprüft (OpenFile über D-Bus): Vorschau für Ordner und Bild erscheint. Nicht getestet: Chrome selbst (nutzt je nach Einstellung den GTK-Dialog oder den Portal-Dialog) und Nolphins eigene Dialoge in der Oberfläche.

## Handy-Austausch
- REQUIREMENT: Austausch mit dem Handy in beide Richtungen über WLAN ohne Fremdabhängigkeit und ohne Einstellungen (Spezifikation 2.6, Abschnitt 61).
- DATEI: `src/nolphin-qr.c/.h`, `src/nolphin-phone-server.c/.h`, `src/nolphin-phone.c/.h`, `src/nolphin-places-sidebar.c`, `src/nolphin-view.c`, `src/nolphin-actions.h`, `gresources/nolphin-directory-view-ui.xml`, `test/test-nolphin-phone-server.c`, Panel, Menü, Meson, `docs/hilfe/21-handy-austausch.md`, `docs/bilder/panel-handy.png`, `docs/bilder/kontextmenue-handy.png`.
- ÄNDERUNG: Eigener QR-Encoder und HTTP-Server (GIO). Eintrag „Handy“ in der Seitenleiste: Klick startet den Austausch und zeigt `~/Handy`; der Eintrag ist zugleich Ablageziel (kopiert nach `~/Handy/Zum Handy`). Kontextmenü „An Handy senden“. Feste Ordner `Vom Handy` (Eingang) und `Zum Handy` (Ausgang); die Ordnerwahl und der Bereich „Einstellungen“ entfallen. Die Netzwerkadresse erscheint nur bei mehreren Netzen. Die Download-Liste im Handy-Browser aktualisiert sich selbst. Zusätzlich Datei → Handy-Austausch ….
- WARUM: Kein KDE Connect und keine Handy-App; der QR-Code ersetzt die Adresseingabe. Auf Rückmeldung des Benutzers: Einstieg in der Seitenleiste, Dateien in beide Richtungen ohne Umwege, die frei wählbaren Ordner waren unnötig und zeigten keine Wirkung.
- TEST: Meson-Test `Phone exchange test`, QR-Abgleich mit `qrcode`, isolierte Instanz: Klick auf „Handy“ (Ordner `~/Handy`), „An Handy senden“ (Datei kopiert, Original bleibt, Handy-Seite listet und lädt sie, Inhalt identisch), Ziehen auf „Handy“ (kopiert, Original bleibt). Echter Upload von einem Handy (Bild kam an). Nicht getestet: Download und Senden am echten Handy, Kamera-Scan mit anderen Geräten, mehrere Netzwerkschnittstellen, dunkles Theme.

## Handy-App (Android)
- REQUIREMENT: Ein Empfänger auf dem Handy, damit der PC Dateien aufs Handy schicken kann (der Browser holt nur nach einem Tipp). Der erste Scan des QR-Codes installiert die App, weitere Scans verbinden sie (Spezifikation 2.6, Abschnitt 61.7).
- DATEI: `android/` (AndroidManifest.xml, `src/org/nolphin/handy/*.java`, `build.sh`, README), `src/nolphin-phone-server.c` (Wartepunkt `/wait`, `/apk`, Dateien im Schreiben ausblenden, App-Abschnitt und automatischer App-Link in der Seite), `docs/meson.build`, `test/test-nolphin-phone-server.c`, Hilfe und Doku.
- ÄNDERUNG: App nur mit dem Android-Framework (Java, kein Gradle, keine Bibliothek), gebaut mit `aapt2`, `d8`, `apksigner`. Hintergrunddienst wartet am Server, lädt neue Dateien nach `Download/Nolphin`; Teilen-Menü und Dateiauswahl senden an den PC. Die Seite hinter dem QR-Code öffnet die App über einen `intent://`-Link und fällt auf den APK-Download zurück.
- WARUM: Auf Wunsch des Benutzers; ohne Empfänger auf dem Handy ist „PC → Handy“ nur eine Einbahnstraße.
- TEST: Meson-Test (Wartepunkt, `/apk`, frische Dateien); Android-Emulator (Android 14): Installation, Verbinden per `nolphin://`-Link, Datei am PC ablegen kommt von selbst an (Inhalt identisch), Alt-Bestand wird nicht geladen, Senden über das Teilen-Menü kommt am PC an (identisch), Intent-Link der Seite öffnet die App. Nicht geprüft: Chrome auf einem echten Handy (Installation der APK, automatisches Öffnen), Verhalten im Standby, Android-Versionen außer 14.

## Handy-App: QR-Scanner in der App
- REQUIREMENT: Die App muss sich selbst mit dem PC verbinden können. Nach dem Installieren sagte sie nur „Scanne den QR-Code“, hatte aber keine Scan-Funktion (Rückmeldung des Benutzers mit Screenshots vom Handy).
- DATEI: `android/src/org/nolphin/handy/QrDecoder.java` (neu), `ScanActivity.java` (neu), `MainActivity.java`, `AndroidManifest.xml` (Kamera), `android/test.sh`, `android/test/` (neu), Hilfe und Doku.
- ÄNDERUNG: Eigener QR-Leser in reinem Java (Suchmuster, Perspektive über Ausrichtungsmuster, Formatinfo, Reed-Solomon mit Fehlerkorrektur), Scanner-Bildschirm mit der Kamera des Handys (Camera-API des Frameworks, keine Bibliothek, keine Google-Dienste) mit Anzeige „Code erkannt“. Startseite der App: „QR-Code scannen“ zuerst, dazu „Link aus der Zwischenablage einfügen“ und ein Feld zum Eintippen.
- WARUM: Ohne Scanner kam die App nach der Installation nicht mit dem PC in Verbindung. Eine fertige Scan-Bibliothek kam wegen der Vorgabe „keine Fremdabhängigkeit“ nicht in Frage.
- NACHBESSERUNG nach Screenshots vom Handy des Benutzers: (1) Die App zeigte widersprüchliche Angaben (Status doppelt, „Verbindung trennen“ und „Link einfügen“ gleichzeitig, auch ohne Verbindung): Die Startseite zeigt jetzt nur, was im jeweiligen Zustand Sinn ergibt. (2) „Senden fehlgeschlagen“ bei Dateien aus der Galerie von MIUI: Die App brach ab, wenn der Anbieter die Größe nicht nannte oder falsch nannte. Sie speichert die Datei jetzt immer erst zwischen und sendet mit der echten Länge; Fehler nennen ihren Grund. (3) Der Scanner zeigt eine Diagnosezeile (Kameragröße, gelesene Bilder, Suchmuster, Zeit), nutzt die tatsächlich gelieferte Vorschaugröße und fordert das Format NV21 ausdrücklich an.
- TEST: `android/test.sh`: 154 Prüfungen auf dem PC (Codes vom C-Encoder, gedreht, verzerrt, unscharf, verrauscht; Rauschen und leeres Bild liefern nichts; Screenshot aus der Doku; ein echtes dunkles, unscharfes Handyfoto des Codes, das der Benutzer geschickt hat, wird korrekt gelesen, auch im ganzen Bild 1080×2400 in 0,4 s). Emulator: Startseite, Scanner-Bildschirm mit laufender Kamera und richtigem Seitenverhältnis. Nicht geprüft: Lesen mit der Live-Kamera eines echten Handys (im Emulator ohne Fenster lässt sich die virtuelle Kamera nicht auf das Plakat richten), Lesegeschwindigkeit auf dem Handy, Warnungen anderer Hersteller bei der Installation.

## Handy-Austausch: Schnittstelle Version 1 (Analyse nach dem Entwicklungsplan)
- REQUIREMENT: Entwicklungsplan „Nolphin + Android-App“: Ist-Zustand dokumentieren, Referenzprojekte vergleichen, Schnittstelle und QR-Format festlegen, Token begrenzen und widerrufen, Verbindung validieren, Fortschritt und Abbruch, Fehlerfälle testen.
- DATEI: `docs/handy-austausch-analyse.md`, `docs/handy-austausch-api.md` (neu); `src/nolphin-phone-server.c/.h` (`/info`, Ablauf, Widerruf), `src/nolphin-phone.c` (Linkformat Version 1, Knopf „Neuen QR-Code erzeugen“), `test/test-nolphin-phone-server.c`; `android/src/org/nolphin/handy/Link.java`, `PcCheck.java`, `Connector.java` (neu), `Conn.java`, `ScanActivity.java`, `MainActivity.java`, `SyncService.java`; `android/test/org/nolphin/handy/LinkTest.java` (neu).
- ÄNDERUNG: QR-Link `…/?t=<Schlüssel>&v=1&e=<Ablauf>`; Schlüssel gilt höchstens 12 Stunden und lässt sich widerrufen; `GET /info`; die App prüft den Link streng (nur private IPv4, Port, Schlüsselform, Version, Ablauf) und fragt `/info` am PC ab, bevor sie die Verbindung speichert (mit Rückfall auf `/ls` für ältere Nolphin-Versionen); Fortschritt und Abbruch beim Laden und Senden; Rückfrage vor dem Laden als Option; neuer Schlüssel beendet sofort die alte Wartezeit der App.
- WARUM: Anforderungen aus dem Plan (Token zeitlich begrenzen und widerrufen, Eingaben in Android validieren, Fortschritt und Abbruch, Fehlerfälle). Das LocalSend-Protokoll wurde bewusst nicht übernommen (HTTPS mit Zertifikat, Multicast, Flutter-Modelle; keine Fremdabhängigkeit).
- TEST: `meson test` (26 Tests), `android/test.sh` (154 QR-Prüfungen, 34 Linkprüfungen), Emulator Android 14 gegen den echten Server (siehe `docs/handy-austausch-analyse.md`, Abschnitt „Tests“). Nicht geprüft: Live-Kamera und Linux → Android am echten Handy, Aktion „Laden“ in der Benachrichtigung.

## Handy-Austausch: Menüleiste und Einstellungen (nach Prüfung gegen den Vertrag)
- REQUIREMENT: Abschnitt 11.1 (jede bedienbare Funktion in der Menüleiste, nicht mögliche Einträge ausgegraut) und Abschnitt 31 (keine fest codierte Konfiguration).
- DATEI: `gresources/nolphin-shell-ui.xml`, `gresources/nolphin-directory-view-ui.xml`, `src/nolphin-window-menus.c/.h`, `src/nolphin-view.c`, `src/nolphin-phone.c/.h`, `src/nolphin-phone-server.c/.h`, `libnolphin-private/org.nolphin.gschema.xml`, `libnolphin-private/nolphin-global-preferences.h`, `test/test-nolphin-phone-server.c`, `docs/hilfe/21-handy-austausch.md`.
- ÄNDERUNG: Untermenü Datei → Handy mit „Austausch öffnen …“, „An Handy senden“, „Neuen QR-Code erzeugen“, „Austausch beenden“ (dieselben GActions wie Kontextmenü und Panel; die letzten beiden ausgegraut, solange der Austausch nicht läuft; „An Handy senden“ ausgegraut ohne Auswahl, nicht mehr im Hintergrund-Kontextmenü). GSettings-Schlüssel `phone-folder`, `phone-token-hours`, `phone-idle-minutes`, `phone-max-upload-mb`; der Server bekommt die Werte über `NolphinPhoneServerOptions`.
- WARUM: Verstöße gegen die Abschnitte 11.1 und 31.
- TEST: `meson test` (26 von 26, darunter neue Prüfungen für eigene Gültigkeit und Dateigrenze). Echte Anwendung (Xephyr, eigener D-Bus): Menü zeigt alle vier Einträge; ohne laufenden Austausch sind die letzten drei ausgegraut; Öffnen, Neuer QR-Code (Statusmeldung) und Beenden (Knopf wieder „Starten“, Einträge wieder ausgegraut) über das Menü; „An Handy senden“ bei gewähltem Objekt aktiv. Nicht geprüft: Änderung der GSettings-Werte in der laufenden Anwendung, kein Einstellungsdialog für die vier Schlüssel (nur gsettings/dconf).

## Freigaben und Signaturpasswort (Entscheidung des Benutzers vom 11. Oktober 2026)
- REQUIREMENT: Abschnitte 3, 50.1 und 53.4.
- DATEI: `android/build.sh`, `android/README.md`, `docs/DEPENDENCIES.md`, Vertragsabschnitte 61.7 und 61.8.
- ÄNDERUNG: Freigegeben: Android-Werkzeuge (JDK, Android SDK, `secret-tool`), Vertragsabschnitte 61.7 und 61.8, Verzeichnis `android/`, Handy-Panel. Das Passwort des Signaturschlüssels wird im Systemschlüsselbund abgelegt (`secret-tool`); die frühere Klartextdatei wird übernommen und mit `shred` gelöscht; Passwörter laufen über Umgebungsvariablen, nie über die Kommandozeile.
- WARUM: Abschnitt 53.4 (keine Passwörter im Klartext) und 50.1 (Werkzeuge nur nach Freigabe).
- TEST: `libsecret-tools` vom Benutzer installiert. `android/build.sh` übernahm das Passwort in den Schlüsselbund, löschte die Klartextdatei (`handy.keystore.pass` existiert nicht mehr), baute und signierte die APK; `secret-tool lookup` liefert das Passwort. Schlüssel unverändert, die neue APK lässt sich über die alte installieren.

## Handy-App: Scanner mit Ausweichwegen
- REQUIREMENT: Der Live-Scanner wurde am echten Handy als „funktioniert nicht“ gemeldet; die App darf nicht an einem einzigen Weg hängen (Vertragsabschnitt 61.7, freigegeben).
- DATEI: `android/src/org/nolphin/handy/QrDecoder.java`, `ScanActivity.java`, `android/test/org/nolphin/handy/QrDecoderTest.java`, `docs/hilfe/21-handy-austausch.md`.
- ÄNDERUNG: mehrstufiger Leser (`decodeMultiScale`: Originalgröße, halbe, viertel Größe) für große Fotos; Live-Vorschau jetzt nahe 1920×1080; Knöpfe „Foto aufnehmen“ (Kamera-App, Foto wird nach dem Lesen gelöscht) und „Bild wählen“ im Scanner.
- WARUM: Die Ursache des Live-Problems ist ohne Gerät nicht zu finden; mit einem scharfen Foto der Kamera-App entfällt die Abhängigkeit von der Live-Vorschau.
- TEST: `android/test.sh`: 163 von 163 (neu: Fotos bis 4000×3000 Punkte, gelesen in 146 bis 440 ms). Emulator: „Bild wählen“ mit einem gedrehten, unscharfen Foto des Codes von einem laufenden Server: Code gelesen, Verbindung geprüft, „Mit dem PC verbunden“. Nicht geprüft: „Foto aufnehmen“ und die Live-Vorschau am echten Handy.

## Handy-App: Fokus und schlanke Oberfläche (nach Rückmeldung mit Foto vom echten Handy)
- REQUIREMENT: Der Live-Scanner las am echten Handy nicht; die Oberfläche war überladen (Rückmeldung des Benutzers).
- DATEI: `android/src/org/nolphin/handy/ScanActivity.java`, `MainActivity.java`, `QrDecoder.java`, `docs/hilfe/21-handy-austausch.md`, `docs/handy-austausch-api.md`, `android/README.md`.
- ÄNDERUNG: Ursache laut Diagnosezeile des Benutzers (Kamerabild 1920×1080, 214 Bilder gelesen, 138 Suchmuster-Kandidaten): Das Bild war **unscharf**, der Autofokus griff nicht. Jetzt: Barcode-Szene (wenn vorhanden), fortlaufender Fokus mit Rückfall auf Autofokus, Fokusbereich in der Bildmitte, `cancelAutoFocus ()` nach dem Start, Autofokus alle 2,5 s und beim Antippen des Bildes; der Hinweis „QR-Code im Bild“ erscheint nur noch bei einem echten Dreieck aus drei Suchmustern. Entfernt: alle Knöpfe im Scanner, „Foto aufnehmen“, „Bild wählen“, „Link aus der Zwischenablage einfügen“, Linkfeld, „Mit Link verbinden“, „Alle Dateien vom PC laden“, das Häkchen „Vor dem Laden fragen“, „Neu verbinden“. Startseite getrennt: ein Knopf; verbunden: „Dateien an den PC senden“ und „Verbindung trennen“ (dazu „Übertragung abbrechen“ während einer Übertragung).
- WARUM: Der Benutzer will mit einem Handgriff verbinden; die zusätzlichen Knöpfe waren nicht verlangt.
- TEST: `android/test.sh` 163 von 163; Emulator: Startseite (ein Knopf), Scanner (keine Knöpfe, Hinweis oben), verbunden (Status und zwei Knöpfe), kein Absturz. **Nicht geprüft: der Fokus am echten Handy** (im Emulator nicht nachstellbar).

## Handy-App 2.0: eigene Oberfläche mit fünf Funktionen
- REQUIREMENT: Richtige App statt Browser, Dateien in beide Richtungen (Benutzer, 11. Oktober 2026; Variante „ohne Bibliotheken, eigenes Design“ freigegeben).
- DATEI: `android/src/org/nolphin/handy/` (`MainActivity`, `Host`, `Screen`, `HomeScreen`, `FromPcScreen`, `ToPcScreen`, `HistoryScreen`, `SettingsScreen`, `Ui`, `Thumbs`, `Store`, `RemoteFile`, `SyncService`, `Conn`), `android/res/`, `AndroidManifest.xml`, `android/build.sh`, `android/README.md`.
- ÄNDERUNG: Start, Vom PC (mit Vorschau), Zum PC (Fotoraster, Fortschritt), Verlauf, Einstellungen; Symbol, hell/dunkel; neue Berechtigung Fotos (`READ_MEDIA_IMAGES`); Version 2.0.
- WARUM: Wunsch des Benutzers nach einer richtigen App.
- TEST: `android/test.sh` 163 von 163; Emulator (Android 14) gegen den echten Server: Startseite getrennt und verbunden, Liste, Laden einer Datei, Fotoraster, Senden eines Fotos (liegt im Eingangsordner), Verlauf, Einstellungen, Dunkelmodus, kein Absturz. Nicht geprüft: neue Oberfläche am echten Handy, Berechtigungsdialog, Vorschaubilder echter Dateien, Scanner-Optik (unverändert).

## Handy-Austausch: ein Ordner und Aktualisieren in der App
- REQUIREMENT: Einfachere Ordner („Handy“ statt zwei Unterordner) und Updates der App ohne Deinstallieren (Benutzer, 11. Oktober 2026).
- DATEI: `src/nolphin-phone.c/.h`, `src/nolphin-view.c`, `src/nolphin-places-sidebar.c`, `android/src/org/nolphin/handy/Updater.java`, `HomeScreen.java`, `MainActivity.java`, `AndroidManifest.xml` (Version 2.1, `REQUEST_INSTALL_PACKAGES`), Hilfe und API-Doku.
- ÄNDERUNG: Ausgang ist `~/Handy` selbst (nur Dateien, Unterordner nicht), Eingang bleibt `~/Handy/Vom Handy`. App prüft `/apk`, zeigt „Neue Version“ und installiert über den Paketinstaller.
- WARUM: Rückmeldung des Benutzers (zu kompliziert, ständiges Neuinstallieren).
- TEST: Nolphin gebaut und installiert, Ordner `~/Handy` verwendet. Emulator: App 2.1 verbunden mit einem Server, der 2.2 liefert: Karte „Neue Version 2.2“, Erlaubnis-Seite, Installationsfrage, danach Version 2.2 installiert, Daten erhalten. Nicht geprüft: am echten Handy; der Ordnerwechsel gegen den echten Server mit der App.

## Handy-Austausch: Sitzung über Neustarts merken
- REQUIREMENT: Das Handy soll nach einem Neustart von Nolphin ohne neuen QR-Code wieder verbunden sein (Benutzer: „hier kommt nichts an“, ständiges Neu-Scannen).
- DATEI: `src/nolphin-phone-server.c/.h` (Optionen `port`, `resume_token`, `resume_expires`), `src/nolphin-phone.c` (`~/.config/nolphin/phone-session`, Modus 0600), `docs/handy-austausch-api.md`.
- ÄNDERUNG: Port und Schlüssel werden bis zum Ablauf (Vorgabe 12 Stunden) wieder verwendet. „Beenden“ und „Neuer QR-Code“ widerrufen. Sicherheitsfolge: Ein Schlüssel lebt über einen Neustart hinaus, aber nie länger als sein Ablauf; die Datei ist nur für den Benutzer lesbar.
- WARUM: Sonst bricht die Verbindung bei jedem Neustart, weil sich Port und Schlüssel ändern.
- TEST: Programm gegen den Server: gleicher Port, gleicher Schlüssel und gleicher Ablauf nach Neustart; abgelaufener oder kaputter Schlüssel wird nicht übernommen. Nolphin baut ohne Fehler. Nicht geprüft: Ablauf mit dem echten Panel und echtem Handy. Der Vertrag verlangt für Änderungen am Sicherheitsverhalten eine Freigabe, die für diese Änderung noch aussteht.

## Übersetzung
- REQUIREMENT: Deutsche Oberfläche.
- DATEI: `po/de.po`, `po/nolphin.pot`, `po/POTFILES.in`, `action-layout-editor/nolphin_action_layout_editor.py`.
- ÄNDERUNG: Vorlage neu erzeugt (war veraltet), `de.po` abgeglichen, Layout-Editor in `POTFILES.in`, `NOLPHIN_LOCALEDIR` auch dort beachtet.
- WARUM: Die Einstellungsseiten erschienen englisch, weil die Glade-Texte im Katalog nur als veraltet geführt wurden.
- TEST: `msgfmt -c`, Build; die Übersetzung im Programm danach nicht erneut angesehen.

## Entfernt
- `src/nolphin-properties-window.{c,h}` (Eigenschaften laufen im Panel).

## Handy-App in eigenes Projekt ausgelagert
- REQUIREMENT: Handy-App und Dateimanager getrennt halten; hier nur das Nötigste.
- DATEI: `android/` (entfernt), `docs/meson.build`, `docs/bauen-und-installieren.md`, `docs/DEPENDENCIES.md`, `README.md`.
- ÄNDERUNG: Der App-Quelltext liegt nur noch im Projekt `nolphin-handy` (GitHub kaysiebke-cell/nolphin-handy). Der PC-Teil (`nolphin-phone*.c/.h`) bleibt hier. Der Build installiert die APK weiter mit, wenn `../nolphin-handy/build/nolphin-handy.apk` vorhanden ist.
- WARUM: Zwei Kopien des App-Codes liefen auseinander.
- TEST: `meson setup` in einem frischen Ordner (Konfiguration ohne Fehler). Kein vollständiger Build und keine Tests ausgeführt.

## Seitenleiste: Eintrag „Vom Handy“
- REQUIREMENT: Klare Ordner für den Handy-Austausch, ohne mehrere Ordner mit verschiedenen Namen.
- DATEI: `src/nolphin-places-sidebar.c`.
- ÄNDERUNG: Unter „Handy“ (`~/Handy`, Dateien fürs Handy) gibt es einen zweiten Eintrag „Vom Handy“ (`~/Handy/Vom Handy`, alles, was vom Handy gesendet wird). Der alte, leere Ordner `~/Handy-Eingang` wird nicht benutzt.
- WARUM: Der Eingangsordner lag nur als Unterordner in „Handy“ und war nicht direkt auffindbar.
- TEST: `meson test` (26 von 26). Die Seitenleiste selbst nach der Installation nicht angesehen.

## Handy-App als optionale Erweiterung verlinkt
- REQUIREMENT: Die Handy-App ist eine optionale Erweiterung des Dateimanagers. Kleine, unauffällige Verlinkung und Beschreibung mit dem Titelbild, in der Doku-Datei der Schnittstelle und nicht in der Haupt-README.
- DATEI: `docs/handy-austausch-api.md`, `docs/funktionen.md`, `README.md`, `docs/bilder/handy-erweiterung.png`.
- ÄNDERUNG: `docs/handy-austausch-api.md` hat unter der Einleitung einen kurzen Hinweis „Optionale Erweiterung“ mit Link, drei Sätzen und dem verkleinerten Titelbild (als Link). `docs/funktionen.md` nennt die App als „optionale Erweiterung“. In der `README.md` nennt der Highlight-Punkt zuerst den Weg ohne App und verweist auf die Schnittstellen-Doku; ein zuerst eingefügter eigener Abschnitt mit dem Titelbild wurde wieder entfernt.
- WARUM: Nolphin braucht die App nicht; sie soll auffindbar sein, aber nicht wie ein Bestandteil wirken.
- TEST: Nur Dokumentation, kein Code geändert. Die Darstellung in der GID-Vorschau von Nolphin wurde nicht angesehen.

## Entwicklungsstand: Handy-App aktualisiert
- REQUIREMENT: Der Entwicklungsstand der Handy-App war veraltet („TEILWEISE“, App 2.0).
- DATEI: `docs/entwicklungsstand.md`.
- ÄNDERUNG: Der Eintrag nennt jetzt Version 4.26 als optionale Erweiterung und trennt, was am echten Handy geprüft wurde, was nur am PC automatisch getestet ist und was nicht geprüft wurde.
- WARUM: Die Angaben stammten aus dem Stand vom 11. Oktober 2026 und passten nicht mehr zur App.
- TEST: Nur Dokumentation. Die Angaben beruhen auf den Läufen von `nolphin-handy/test.sh` und den Prüfungen am echten Handy vom 12. Oktober 2026.

## Doku: echte Verbindungsdaten aus Beispielen entfernt
- REQUIREMENT: In der öffentlichen Doku sollen keine echten Verbindungslinks, Schlüssel oder Rechnernamen stehen.
- DATEI: `docs/handy-austausch-analyse.md`, `docs/handy-austausch-api.md`, `docs/bilder/panel-handy.png`.
- ÄNDERUNG: Der Beispiel-Link (Adresse, Port, Schlüssel, Ablaufzeit), der Beispielbefehl und die Beispielantwort mit dem Rechnernamen sind durch erfundene Platzhalter ersetzt (`192.168.1.10:40000`, `0123456789abcdef…`, `mein-laptop`). Im Bild `panel-handy.png` ist der echte QR-Code durch einen erfundenen ersetzt (mit dem Nolphin-Encoder aus demselben Platzhalter-Link erzeugt, enthält nichts Echtes), und die Link-Zeile zeigt den Platzhalter.
- WARUM: Die Werte stammten aus einer echten Sitzung vom 11. Oktober 2026. Der Schlüssel war nur für diese Sitzung gültig und ist abgelaufen, soll aber nicht öffentlich stehen. Frühere Stände bleiben in der Git-Geschichte.
- TEST: Mit `grep` in der Doku nach der Adresse, dem Schlüssel und dem Rechnernamen gesucht: keine Treffer mehr. Das Bild wurde angesehen; der QR-Code entstand aus dem Platzhalter-Text und nicht aus der Sitzung. Der Quelltext enthält nur erfundene Testwerte.

## Handy-Austausch nur noch verschlüsselt (Schritt 1: Nolphin am PC)
- REQUIREMENT: Wer im WLAN mitliest, darf Schlüssel und Dateien des Handy-Austauschs nicht sehen. Kein Browser-Weg, kein unverschlüsselter Weg (Entscheidung des Benutzers, 12. Oktober 2026).
- DATEI: `src/nolphin-phone-tls.{c,h}` (neu), `src/nolphin-phone-server.{c,h}`, `src/nolphin-phone.c`, `src/meson.build`, `test/meson.build`, `test/test-nolphin-phone-server.c`, `docs/DEPENDENCIES.md`.
- ÄNDERUNG: Der Server spricht nur noch TLS (`GTlsServerConnection`). Das Zertifikat (EC P-256, selbstsigniert) entsteht mit `openssl` beim Start und bei jedem Schlüsselwechsel. Der Link hat Version 2: `https://<Adresse>:<Port>/?t=<Schlüssel>&v=2&f=<Fingerabdruck>`; der Ablauf `e=` entfällt, weil der Link sonst nicht mehr in den QR-Code passt (der Server prüft den Ablauf ohnehin). Fingerabdruck: die ersten 16 Bytes von SHA-256 über das Zertifikat, base64url, 22 Zeichen. Die Startseite für den Browser ist entfernt (`/` antwortet 404), `/ls`, `/dir`, `/wait`, `/dl`, `/up`, `/mkdir`, `/apk` und `/info` laufen über TLS. Die gemerkte Sitzung (`phone-session`, Rechte 0600) enthält jetzt Zertifikat und Schlüssel und wird nur zusammen weiterverwendet. Fehlt `openssl` oder TLS, startet der Austausch nicht und sagt es; es gibt keinen Rückfall auf Klartext.
- WARUM: Der Schlüssel stand in jeder Anfrage und war im WLAN mitlesbar; die APK wurde unverschlüsselt ausgeliefert.
- TEST: Meson „Phone exchange test“ mit echten TLS-Verbindungen (Client prüft den Fingerabdruck wie die App): richtiger Fingerabdruck wird akzeptiert, falscher abgelehnt, Klartext-Anfrage bekommt keine Antwort, ohne `openssl` kein Start, ungültige Adresse wird nicht in den Aufruf übernommen, kein Temporärordner bleibt liegen, Wiederaufnahme nur mit Schlüssel und Zertifikat zusammen, Schlüsselwechsel erneuert das Zertifikat, längster Link passt in den QR-Code. Dazu zwei absichtlich eingebaute Fehler (Client nimmt jedes Zertifikat an; Server ohne TLS), die der Test jeweils erkennt. `meson test`: 26 von 26. Die Handy-App passt noch nicht dazu (Schritt 2). Die Oberfläche des Panels wurde nicht angesehen.

## Handy-Austausch verschlüsselt, Schritte 2 bis 5: App, QR-Link, Doku
- REQUIREMENT: Die App spricht nur noch verschlüsselt mit dem PC und prüft das Zertifikat; der QR-Code muss sich am echten Handy scannen und sofort verbinden lassen.
- DATEI (hier): `src/nolphin-phone.c`, `docs/bilder/panel-handy.png`, `test/test-nolphin-phone-server.c`, `README.md`, `docs/funktionen.md`, `docs/handy-austausch-api.md`, `docs/handy-austausch-analyse.md`, `docs/handy-austausch-ist-zustand.md`, `docs/hilfe/21-handy-austausch.md`, `docs/bauen-und-installieren.md`, `docs/DEPENDENCIES.md`, `docs/entwicklungsstand.md`. App: Projekt `nolphin-handy` (`Secure`, `Link`, `Conn`, `MainActivity`, Tests).
- ÄNDERUNG: Der Link im QR-Code ist `nolphin://<Adresse>:<Port>/?t=<Schlüssel>&v=2&f=<Fingerabdruck>` (kein `https://`, damit kein Browser ihn öffnet; kein `e=` mehr, wegen der QR-Größe). Das Panel zeigt den QR-Code größer (320 statt 240 Bildpunkte, 6 statt 4 Bildpunkte je Feld bei Version 6) und kurze Hinweise; der falsche Satz „nicht verschlüsselt“ ist entfernt. Die App verbindet sich nur über `https` mit genau dem Zertifikat des Fingerabdrucks, verbietet Klartext, lehnt alte Links ab, fragt bei Links von außen nach und liest einen frischen Link aus der Zwischenablage. Ihr Scanner liest auch stark schräg gehaltene Codes (Ausrichtungsmuster im Bild suchen). Der Scanner von Xiaomi wird nicht mehr benutzt, weil er das Ergebnis nicht an die App zurückgibt (Text oder Browser). Die Webseite für den Browser des Handys ist entfallen; die Erstinstallation der App erfolgt von Hand. Die Doku (README, Funktionen, Schnittstelle, Analyse, Hilfe, Entwicklungsstand, Abhängigkeiten) ist an den neuen Stand angepasst; die Analyse trennt „Stand vor der Verschlüsselung“ und „Umgesetzt“.
- WARUM: Der Schlüssel stand in jeder Anfrage unverschlüsselt im WLAN, und die App wurde unverschlüsselt ausgeliefert. Den Weg über den Xiaomi-Scanner hatte ich zuerst mit `https://` und `nolphin://` versucht; am Handy zeigte sich, dass er in beiden Fällen nichts an die App zurückgibt.
- TEST: `meson test`: 26 von 26. `nolphin-handy/test.sh`: Link 55, Dateioperationen 60, Sortierung 22, ZIP und Umbenennen 52, Speicheranalyse 39, Papierkorb 39, Verbindung 16, echter Nolphin-Server 7, QR-Leser 181. Der alte QR-Leser scheiterte an 12 von 18 Schräglagen-Bildern, der neue besteht alle. Am echten Handy: verschlüsselt verbunden (Scanner der App), Datei geladen, Datei und Ordner gesendet, falscher Fingerabdruck und alter Link abgelehnt. Das Panel mit dem größeren QR-Code und den kurzen Hinweisen wurde am Bildschirm gesehen (QR-Code lesbar, vom Handy gelesen). **Nicht geprüft:** Scanner-Apps anderer Hersteller, Mitschnitt am Router.

## Handy-Austausch über das USB-Kabel
- REQUIREMENT: Der Austausch soll auch über ein USB-Kabelnetz (USB-Tethering) laufen, ohne neue Sitzung.
- DATEI: `src/nolphin-phone.c`, `src/nolphin-phone-server.{c,h}`, `test/test-nolphin-phone-server.c`.
- ÄNDERUNG: Die Adresse eines USB-Kabelnetzes steht in der Auswahl vorn, das Panel meldet „Läuft über das USB-Kabel“. Der Server hört auf allen IPv4-Adressen (`listen_all`) und bearbeitet weiter nur Anfragen aus privaten Netzen.
- WARUM: In manchen WLANs (etwa Gast-WLANs) sehen sich Handy und PC nicht.
- TEST: Meson „Phone exchange test“ um Fälle für das Kabelnetz und `listen_all` erweitert. Ergebnis des Laufs nicht in der Doku festgehalten.

## Fortschrittsanzeige für Archiv- und Git-Vorgänge
- REQUIREMENT: Packen, Entpacken, Prüfen, der Archiv-Manager und Git (Klonen, Pull, Push, Synchronisieren) sollen im Fenster „Dateivorgänge“ erscheinen.
- DATEI: `libnolphin-private/nolphin-tool-progress.c` (neu), `nolphin-archive.c`, `nolphin-archive-manage.c`, `nolphin-git.c`, `nolphin-progress-info-manager.c`, `test/test-nolphin-tool-progress.c` (neu).
- ÄNDERUNG: Pulsbalken, Pause (SIGSTOP/SIGCONT) und Abbrechen für externe Werkzeuge. Ein abgebrochenes Packen löscht das halbe Archiv. Vom Nutzer abgebrochene Vorgänge zeigen keine Fehlermeldung.
- WARUM: Diese Vorgänge starteten externe Programme ohne Fortschrittsanzeige, das Fenster erschien nie.
- TEST: Neuer Meson-Test „Tool progress test“. Ergebnis des Laufs nicht in der Doku festgehalten.

## Ein Debian-Paket und Seitenleiste wie bei Nemo
- REQUIREMENT: Ein einziges Paket `nolphin`, das unter Linux Mint nichts am Desktop verändert. Die Seitenleiste soll unter Mint-Y und Mint-X aussehen wie bei Nemo.
- DATEI: `debian/*`, `utils/paket-pruefen.sh` (neu), `docs/bauen-und-installieren.md`, `src/nolphin-places-sidebar.c`.
- ÄNDERUNG: Genau ein Paket mit Programm, Daten, Übersetzungen, Bibliothek und Typelib, ohne Entwicklerdateien. `Breaks`/`Replaces`/`Provides` für die alten Teilpakete. `debian/rules` bricht ab, wenn `libcinnamon-desktop4t64` installiert ist, `debian/check-depends` lehnt `-dev`- und Ubuntu-Cinnamon-Abhängigkeiten ab. `utils/paket-pruefen.sh` prüft ein fertiges Paket vor der Installation. Beim Paketbau laufen die Tests unter `xvfb-run`. Die Seitenleiste trägt zusätzlich die Theme-Klassen von Nemo, hat wieder 140 Pixel Mindestbreite und legt `~/Handy` nicht mehr bei jedem Aufbau an.
- WARUM: Ein unter Ubuntu gebautes Paket hätte auf Mint die Cinnamon-Bibliothek ersetzt, und der Desktop wäre nicht mehr gestartet.
- TEST: In der Doku kein Testlauf festgehalten.

## Terminal mit Reitern
- REQUIREMENT: Mehrere Terminals im Arbeitsbereich, sauberes Leeren.
- DATEI: `src/nolphin-terminal.{c,h}`, `src/nolphin-workspace-panel.{c,h}`.
- ÄNDERUNG: Menü „Terminal“ mit „Neuer Reiter“ und „Reiter schließen“. „Leeren“ (Strg+L) und „Zurücksetzen und leeren“ zeichnen den Prompt neu.
- WARUM: Ein einzelnes Terminal reichte für parallele Arbeiten nicht, nach dem Leeren fehlte der Prompt.
- TEST: In der Doku kein Testlauf festgehalten.

## Git- und GitHub-Seite
- REQUIREMENT: Git vollständig im Arbeitsbereich bedienen, dazu GitHub über `gh`.
- DATEI: `src/nolphin-git-page.{c,h}` (neu), `src/nolphin-workspace-panel.c`, `src/nolphin-view.c`, `gresources/nolphin-directory-view-ui.xml`, `libnolphin-private/nolphin-git.{c,h}`.
- ÄNDERUNG: Eigene Seite mit den Reitern Schnell, Änderungen, Verlauf, Branches, Server, Tags, Konflikte und GitHub, einer Leiste mit Fetch, Pull, Push und Status und einem gemeinsamen Ausführer mit Fortschritt, Abbruch und Rückfragen vor gefährlichen Aktionen. Ist nichts vorgemerkt, merkt der Commit alles vor, dazu „Commit + Push“. Das Git-Untermenü im Kontextmenü ist durch einen einzigen Eintrag „Git“ ersetzt, der die Seite öffnet.
- WARUM: Das alte Panel deckte nur die Grundbefehle ab, Branches, Tags, Konflikte und GitHub fehlten.
- TEST: In der Doku kein Testlauf festgehalten.

## GID-Seite: Navigation durch verlinkte Markdown-Dateien
- REQUIREMENT: Auf der GID-Seite soll man wie auf GitHub durch die Markdown-Dateien eines Projekts klicken können.
- DATEI: `src/nolphin-gid.{c,h}`, `src/nolphin-markdown-view.{c,h}`, `src/nolphin-window.c`, `src/nolphin-workspace-panel.{c,h}`.
- ÄNDERUNG: Links auf `.md`-Dateien öffnen im Panel, relativ zur geöffneten Datei. Sprunglinks scrollen zur Überschrift. Leiste mit Zurück, Vor, README des übergeordneten Ordners, Projekt-README und Brotkrumen. Ordnerlinks öffnen den Ordner, eine im Dateimanager gewählte `.md`-Datei erscheint im Panel. Grenze ist die Git-Wurzel des Projekts.
- WARUM: Viele Projekte verteilen ihre Doku auf mehrere verlinkte Dateien.
- TEST: In der Doku kein Testlauf festgehalten.

## Dokumentation überarbeitet
- REQUIREMENT: Die Doku soll natürlich und verständlich klingen und zum aktuellen Code passen.
- DATEI: `README.md`, `docs/*.md`, `docs/hilfe/*.md`, `docs/meson.build` (Kommentar), `files/usr/share/nolphin/script-info.md`, `search-helpers/README.md`, `.github/ISSUE_TEMPLATE/*`.
- ÄNDERUNG: Sprache überarbeitet, die Hilfe duzt jetzt wie die Oberfläche. Korrigiert: Git-Seite statt Git-Untermenü, Terminal-Reiter, GID-Navigation, Ausgangsordner des Handy-Austauschs ist `~/Handy` (nicht `~/Handy/Zum Handy`), gestartet wird über Datei → Handy → Austausch öffnen … (der Eintrag in der Seitenleiste öffnet nur den Ordner), der Server hört auf allen IPv4-Adressen, Zahl der Hilfethemen (21), veraltete „FEHLT“-Angaben in den Abhängigkeiten, kaputter Installationsbefehl dort, Grenzen des Handy-Austauschs (stand noch „nicht verschlüsselt“). Such-Helfer-README und Skript-Info auf Deutsch und mit den Namen von Nolphin statt Nemo. Issue-Vorlagen verweisen auf dieses Projekt statt auf Linux Mint.
- WARUM: Mehrere Seiten beschrieben einen älteren Stand oder widersprachen dem Code.
- TEST: Links und Bildpfade der Doku per Skript geprüft. Die Hilfe in der laufenden Anwendung nicht angesehen.

## Gruppieren nach (Listenansicht)
- REQUIREMENT: Dateien in der Listenansicht nach Änderungsdatum (Heute, Gestern, Diese Woche, …), Anfangsbuchstabe, Größe oder Typ gruppieren, wie in Windows Explorer und Dolphin.
- DATEI: `src/nolphin-list-model.{c,h}`, `src/nolphin-list-view.c`, `gresources/nolphin-list-view-ui.xml`, `libnolphin-private/nolphin-file.{c,h}`, `libnolphin-private/nolphin-metadata.{c,h}`.
- ÄNDERUNG: Das Listenmodell fügt vor jeder Gruppe eine Überschriftzeile ohne Datei ein („Heute (4)“, fett) und hält sie bei neuen, gelöschten und geänderten Dateien aktuell. Sortiert wird nach Gruppe, dann nach der gewählten Spalte. Menü Ansicht → Gruppieren nach (auch im Rechtsklick-Menü auf freier Fläche), gespeichert pro Ordner als Metadatum `nolphin-list-view-group-by`. Überschriften sind nicht auswählbar, ein Klick darauf wirkt wie ein Klick ins Leere. Die Gruppengrenzen kommen aus der schon vorhandenen Funktion `nolphin_file_get_group_key()`.
- WARUM: Wunsch aus dem Reddit-Thread zu Nolphin (Downloads-Ordner nach Datum gruppieren). Die Logik war schon da, nur die Oberfläche fehlte.
- TEST: Meson „test-nolphin-grouping“; GUI: alle vier Gruppierungen, neue/gelöschte/geänderte Datei wechseln live die Gruppe, Alles auswählen lässt Überschriften aus, Wahl bleibt nach Ordnerwechsel erhalten. Symbol- und Kompaktansicht gruppieren noch nicht.

## Terminal im eigenen Fenster
- REQUIREMENT: Das Terminal in der rechten Leiste hat sich nicht bewährt, es soll wieder ein eigenständiges Fenster sein.
- DATEI: `src/nolphin-workspace-panel.{c,h}`, `src/nolphin-window.c`.
- ÄNDERUNG: Die Terminal-Seite (Menüleiste, Reiter, Einstellungen) liegt jetzt in einem eigenen Fenster „Terminal – Nolphin“ statt im Arbeitsbereich. F4 und Ansicht → Terminal blenden es ein und aus, das Schließen-Kreuz versteckt es nur (Shell, Reiter und Verlauf bleiben), beim erneuten Öffnen kommt es an dieselbe Stelle und nach vorn. Mit dem Dateifenster wird es abgebaut. Der Haken bei Ansicht → Terminal folgt dem Fenster.
- WARUM: Im schmalen Arbeitsbereich war das Terminal zu eng und belegte den Platz für Vorschau, Git und Co.
- TEST: GUI: F4 öffnet im aktuellen Ordner, Schließen und erneutes F4 (Verlauf erhalten, Fenster vorn und am alten Platz), Menü-Haken, Einstellungen im Terminal-Fenster mit „Zum Terminal“ zurück.

## Gruppieren wie im Windows-Explorer
- REQUIREMENT: Gruppieren wie unter Windows, aber einfach zu bedienen: Gruppen einklappen, per Klick auswählen, auch in Symbol- und Kompaktansicht, Downloads von Anfang an nach Datum.
- DATEI: `libnolphin-private/nolphin-file.{c,h}`, `libnolphin-private/nolphin-icon-container.{c,h}`, `nolphin-icon.h`, `nolphin-icon-private.h`, `src/nolphin-icon-view.{c,h}`, `src/nolphin-icon-view-container.c`, `src/nolphin-list-model.{c,h}`, `src/nolphin-list-view.c`, `gresources/nolphin-{list,icon}-view-ui.xml`, `test/test-nolphin-grouping.c`.
- ÄNDERUNG: Datums- und Größengruppen wie im Windows-Explorer (Heute … Letztes Jahr, Älter; Leer, Sehr klein … Riesig). Pfeil vor der Überschrift klappt ein und aus, Klick auf den Namen wählt die Gruppe aus, Links/Rechts klappen per Tastatur, „Alle Gruppen ein-/ausklappen“. Die Symbol- und Kompaktansicht legen Gruppen untereinander mit Überschrift und Linie an. Standard pro Ordner: Downloads nach Datum. Fehler behoben: Dateien in eingeklappten Gruppen wurden beim Löschen nicht aus dem Modell entfernt.
- WARUM: Rückmeldung zum Reddit-Wunsch, die erste Fassung war zu umständlich.
- TEST: Meson „test-nolphin-grouping“ (Gruppengrenzen); GUI: einklappen, auswählen, Tastatur, neue/gelöschte/geänderte Datei in eingeklappter Gruppe, Symbol- und Kompaktansicht, Downloads-Standard, Wechsel zwischen Ansichten.

## Mit Server verbinden im Arbeitsbereich
- REQUIREMENT: Das Fenster „Mit Server verbinden“ soll wie die anderen Werkzeuge rechts im Arbeitsbereich liegen.
- DATEI: `src/nolphin-connect-server-dialog.{c,h}`, `-main.c`, `-nonmain.c`, `src/nolphin-connect-server-operation.c`, `src/nolphin-workspace-panel.{c,h}`, `src/nolphin-window-menus.c`.
- ÄNDERUNG: Das Formular ist jetzt ein einbettbares Element mit Signal „finished“, die Seite „connect-server“ im Arbeitsbereich zeigt es. Knöpfe „Abbrechen“ und „Verbinden“ (vorher unübersetzt „Cancel“). Das eigenständige Programm `nolphin-connect-server` packt das Formular weiter in ein eigenes Fenster.
- WARUM: Es war das letzte Werkzeug mit eigenem Fenster.
- TEST: GUI: Seite öffnet sich über ☰ Menü und Teilen. Eine echte Verbindung zu einem Server nicht geprüft.

## Registerband statt voller Menüs
- REQUIREMENT: Die Menüs sind überladen; Reiterleiste nach dem Vorbild von Lunivo Office, Abschnitte gruppiert, damit das Band nicht aufbläht, flach und aus einem Guss ohne Kacheloptik.
- DATEI: `src/nolphin-ribbon.{c,h}` (neu), `src/nolphin-window.c`, `src/nolphin-window-menus.c`, `gresources/nolphin-shell-ui.xml`, `libnolphin-private/org.nolphin.gschema.xml`, `libnolphin-private/nolphin-global-preferences.h`, `src/meson.build`.
- ÄNDERUNG: Reiter Start, Teilen, Ansicht, Werkzeuge; Kontext-Reiter Archiv (Archiv ausgewählt) und Git (im Repository). Abschnitte stehen als ein Knopf im Band und zeigen ihre Befehle an Ort und Stelle mit „‹ Zurück“. Jeder Knopf führt eine vorhandene GtkAction aus und übernimmt deren Zustand (ausgegraut, eingeschaltet), es gibt keine eigenen Befehle. ☰ Menü mit seltenen Befehlen und zuletzt besuchten Orten. Band und Reiterzeile tragen die Stilklasse der Werkzeugleiste (im Theme #2f2f2f), ohne Trennlinie; Titelleiste und Fensterknöpfe bleiben bei der Fensterverwaltung. Neue Einstellungen `show-ribbon` und `ribbon-collapsed`; `start-with-menu-bar` jetzt standardmäßig aus, Alt zeigt die Menüleiste weiter. Menüpunkt Ansicht → Registerband. Schmale Symbolleiste am rechten Fensterrand für die Werkzeuge des Arbeitsbereichs, Seltenes hinter ⋮; ein zweiter Klick schließt den Arbeitsbereich; das Handy-Symbol startet den Austausch nicht von selbst.
- WARUM: Überblick statt voller Menüs.
- TEST: Meson: alle Tests. GUI: alle Reiter und Abschnitte, Zurück, Klick auf den aktiven Reiter, Gruppieren über das Band, Archiv- und Git-Reiter, ☰ Menü, Fenster bleibt bei 1300 Pixeln Breite, Farben gemessen (#2f2f2f), Symbolleiste: öffnen, schließen, Weitere Werkzeuge, Markierung. Nicht geprüft: andere Themes, Fenster ohne Compositor.

## Nichts fest eingetragen: Aussehen kommt vom System
- REQUIREMENT: Nichts hart codieren. Fensterknöpfe, Titelleiste, Farben und Symbole sollen dem in Linux Mint eingestellten Theme folgen, ohne unerwünschte Darstellung.
- DATEI: `src/nolphin-window.c`, `src/nolphin-ribbon.{c,h}`, `src/nolphin-list-model.c`, `src/nolphin-list-view.c`, `libnolphin-private/nolphin-icon-container.c`, `src/nolphin-gid-sidebar.c`, `src/nolphin-git-page.c`.
- ÄNDERUNG: Die eigene Titelleiste (GtkHeaderBar) ist wieder entfernt, Muffin zeichnet Titelleiste und Fensterknöpfe aus dem Anwendungs-Theme und der Knopfanordnung der Systemeinstellungen. Im Band keine eigene Eckenrundung und keine eigene Animation mehr, Farben nur als benannte Theme-Farben, Symbolgröße als GTK-Werkzeugleistengröße. Pfeile der Gruppen-Überschriften: Symbol aus dem Symbolthema in der Textfarbe des Themes (Liste über den Zell-Renderer, Symbolansicht über den Stil-Kontext) statt festem Grau. GID-Seitenleiste: Branch ohne festes Grau (Textfarbe, halb deckend), „Projekt hinzufügen …“ ist eine Zeile der Liste statt einer Schaltfläche, „Noch keine Projekte.“ entfällt. Git-Ausgabe: success_color, error_color, warning_color und Linkfarbe des Themes statt fester Farben.
- WARUM: Bei Themes mit dunkler Seitenleiste in hellem Fenster (Mint-L) waren Text und Knopf der GID-Seitenleiste dunkel auf dunkel; feste Farben passen nicht zu jedem Theme.
- TEST: GUI mit Mint-L-Dark-Sand und mit GTK_THEME=Mint-L: Titelleiste von Muffin, Titelleiste bis Pfadleiste durchgehend #2F2F2F ohne Linie, Pfeile in Liste und Symbolansicht, GID-Zeile lesbar, Git-Diff in der Erfolgsfarbe des Themes. Bewusst fest bleiben: der QR-Code (schwarz auf weiß, sonst nicht lesbar), die wählbaren Farbschemata des Terminals (dort gibt es die Option „Systemfarben“) und die Raster-Farben der Schreibtisch-Ansicht aus Nemo.

## Dokumentation und Bilder auf Stand Registerband
- REQUIREMENT: Bilder und Dokumentation auf den neuesten Stand bringen; Aufbau, Schreibweise und Ordner wie bei Lunivo Office; veraltete Dateien entfernen; keine internen Arbeitsunterlagen im Repository.
- DATEI: `README.md`, `dokumentation/` (vorher `docs/`), `ressourcen/bilder/` (vorher `docs/bilder/`), `dokumentation/meson.build`, `meson.build`, `src/nolphin-help.c`, `.gitignore`, `.github/ISSUE_TEMPLATE/bug_report.yaml`.
- ÄNDERUNG: Neue Ordner `dokumentation/benutzerhandbuch`, `dokumentation/entwicklung`, `dokumentation/konzepte` und `dokumentation/nemo` (englische Nemo-Dateien). README und Projektaufbau neu geschrieben. Alle Menüwege auf Registerband, ☰ Menü und Symbolleiste umgestellt; Wege, die es nur noch in der Menüleiste gibt, heißen „Menüleiste (Alt) → …“. Jede Seite endet mit „Zurück zur README“. Die F1-Hilfe liest die Themen aus `dokumentation/benutzerhandbuch` und die Bilder aus `ressourcen/bilder` und folgt Links zwischen den Themen; nach einem Sprung beginnt das neue Thema oben. Alle 41 Bilder neu aufgenommen (dunkles Theme, Beispieldaten), dazu fünf neue Bilder vom Band, vom ☰ Menü, von der Symbolleiste und vom Terminal-Fenster. Entfernt: `NEWS`, `ChangeLog`, alte Menübilder, `titelbild-en.png`, `style-guide.html`, `load-states.dia`; `docs/einstellungen.md` ist in das Thema Einstellungen eingeflossen.
- WARUM: Die Menüleiste ist durch das Registerband ersetzt; Bilder und Menüwege stimmten nicht mehr.
- TEST: Linkprüfung über alle Markdown-Dateien (0 Fehler, kein Bild ohne Verweis); Installation in ein Testverzeichnis (Hilfe und Bilder liegen unter `share/nolphin/help`); Meson: alle Tests; GUI: F1-Hilfe im Entwicklungsstand (Themenliste, Bilder, Sprung über einen Themen-Link).

## Info-Panel: Tags und Kommentar bei der richtigen Datei
- REQUIREMENT: Tags und Kommentar gehören zu der Datei, bei der sie eingegeben wurden.
- DATEI: `src/nolphin-preview.c`.
- ÄNDERUNG: Wechselt die Auswahl, während in Tags oder Kommentar getippt wird, speichert das Panel die Eingabe zuerst bei der bisherigen Datei. Danach zeigen beide Felder die Angaben der neuen Datei; nur bei derselben Datei bleibt ein Feld, in dem getippt wird, unangetastet.
- WARUM: Vorher blieb der getippte Text beim Wechsel stehen und wurde beim Verlassen des Feldes bei der neu gewählten Datei oder dem Ordner gespeichert.
- TEST: Meson: alle Tests. GUI: Kommentar bei einer Datei tippen und ohne Eingabetaste eine andere Datei wählen (Feld leer, Kommentar bei der ersten Datei gespeichert, nicht bei der zweiten); dasselbe mit Tags und Wechsel zum Ordner.

---

[Zurück zur README](../../README.md)
