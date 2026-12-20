# Vorschau und Metadaten

Sobald du eine Datei auswählst, zeigt der Arbeitsbereich ihre Vorschau und die wichtigsten Angaben dazu. Welche das sind, hängt vom Dateityp ab.

## PDF

Titel, Autor, Seitenzahl, Seitengröße und PDF-Version, dazu ein Bild der ersten Seite.

![Vorschau einer PDF-Datei mit Titel, Autor, Seiten und Seitengröße](../../ressourcen/bilder/vorschau-pdf.png)

> **Voraussetzung:** das Paket **poppler-utils** (`pdfinfo`, `pdftocairo`). Fehlt es, steht im Panel ein Hinweis.

## Video und Audio

Dauer, Container, Video- und Audiocodec, Auflösung, Bildrate, Kanäle und Abtastrate.

![Vorschau eines Videos mit Dauer, Codec, Auflösung und Bildrate](../../ressourcen/bilder/vorschau-video.png)

> **Voraussetzung:** das Paket **gstreamer1.0-tools** (`gst-discoverer-1.0`).

## Weitere Dateitypen

- **Bilder:** Vorschaubild
- **Textdateien:** die ersten Zeilen
- **Ordner:** Typ, Änderungsdatum, Rechte, Eigentümer, Ort
- **CAD und 3D:** bei STL ASCII oder binär und die Zahl der Dreiecke, bei STEP/STP die Kopfdaten, bei FreeCAD-Dateien die Dokumentangaben und das eingebettete Vorschaubild. IGES, OBJ, 3MF, DXF und DWG erkennt Nolphin. Wo es für ein Format noch keine Vorschau gibt, steht das ausdrücklich da.

## Vorschau in der Dateiauswahl

Auch Nolphins eigene Auswahldialoge zeigen **rechts eine Vorschau** der markierten Datei, zum Beispiel wenn du Dateien zu einem Archiv oder Paket hinzufügst, eine Vorlage wählst oder Einstellungen importierst. Bei Bildern und Dateien mit Vorschaubild (PDF, Video und so weiter) siehst du das Bild, bei Textdateien die ersten Zeilen, sonst Symbol, Typ, Größe und Änderungsdatum.

### In anderen Programmen

Dieselbe Vorschau kannst du auch in die Auswahldialoge **anderer GTK-Programme** holen, etwa in Chrome beim Hochladen. Dafür gibt es das Zusatzmodul `nolphin-preview-module`, das mit dem Paket kommt. Es ist zunächst **aus**.

Unter **Linux Mint** und anderen Systemen mit X11-Sitzung schaltest du es für deinen Benutzer ein, indem du die Umgebungsvariable `GTK3_MODULES` in `~/.xsessionrc` setzt. Auf demselben Weg lädt Mint auch das XApp-Modul in alle GTK-Programme:

```
echo 'export GTK3_MODULES="nolphin-preview-module${GTK3_MODULES:+:$GTK3_MODULES}"' >> ~/.xsessionrc
```

Danach **einmal ab- und wieder anmelden**. Erst dann starten alle Programme mit dem Modul, auch der Dateiauswahl-Dienst des Systems. Steht in der Datei schon eine Zeile mit `GTK3_MODULES`, ergänz `nolphin-preview-module` dort (mehrere Module trennt ein Doppelpunkt), statt eine zweite Zeile anzuhängen.

Zum Ausschalten löschst du die Zeile wieder aus `~/.xsessionrc` und meldest dich neu an.

> **Hinweis zu Cinnamon:** `gtk-modules` in `~/.config/gtk-3.0/settings.ini` und `enabled-gtk-modules` in den Cinnamon-Einstellungen wirken hier **nicht**. Es geht nur über die Umgebungsvariable.

> **Hinweis:** Die Vorschau bekommen nur Dialoge zum **Öffnen von Dateien**. Dialoge zum Wählen von Ordnern oder zum Speichern bleiben, wie sie sind, ebenso Dialoge mit eigener Vorschau. Programme, die nicht den GTK-3-Dialog benutzen, sind nicht betroffen.

## Sterne, Tags und Kommentar

Unten im Info-Panel kannst du jede Datei mit ein bis fünf **Sternen** bewerten, mit **Tags** versehen und **kommentieren**.

![Info-Panel mit vier Sternen, Tags und Kommentar](../../ressourcen/bilder/info-bewertung.png)

| Feld | So geht's |
| ---- | --------- |
| Sterne | auf einen Stern klicken. Ein zweiter Klick auf denselben Stern nimmt die Bewertung wieder weg. |
| Tags | mehrere Begriffe mit Komma trennen, etwa `Urlaub, Wald, 2026` |
| Kommentar | freier Text. Gespeichert wird, sobald du das Feld verlässt. |

Nolphin speichert die Angaben als Metadaten der Datei über GVfs. Sie bleiben an der Datei, solange sie auf demselben Rechner liegt.

---

[Zurück zur README](../../README.md)
