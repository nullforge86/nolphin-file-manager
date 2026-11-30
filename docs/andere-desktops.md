[Startseite](../README.md) | [← Einstellungen und Anpassung](einstellungen.md) | [Nolphin und Nemo →](nolphin-und-nemo.md)

# Andere Desktops: XFCE und MATE

Nolphin ist auf Linux Mint Cinnamon zugeschnitten, läuft aber auch auf anderen GTK-Desktops wie XFCE und MATE. Damit das geht, sind alle Teile, die von Cinnamon kommen, optional. Was dann jeweils passiert:

**Einstellungen des Desktops.** Terminal, Uhrzeitformat, „Zuletzt verwendet“, Schrift und Medien-Optionen liest Nolphin aus dem passenden installierten Schema. Zuerst kommt das Schema des laufenden Desktops laut `XDG_CURRENT_DESKTOP` (unter MATE `org.mate.*`, unter Cinnamon `org.cinnamon.*`, unter GNOME `org.gnome.*`), danach der Reihe nach Cinnamon, MATE und GNOME. Unter MATE gilt also das MATE-Terminal, auch wenn die Cinnamon-Schemas ebenfalls installiert sind. Ist keines davon vorhanden, nimmt Nolphin eigene Ersatz-Schemas (`org.nolphin.compat.*`), die nur in Nolphin wirken. Die Medien-Optionen (automatisch einhängen, automatisch starten) sind dann ausgegraut, weil sie dem Desktop gehören.

**Symbole.** Nolphin benutzt 86 Symbole namens `xsi-…-symbolic` in Seitenleiste, Werkzeugleiste und Menüs. Sie stammen aus dem Mint-Paket `xapp-symbolic-icons`. Fehlt das Paket, legt Nolphin beim Start für jedes fehlende Symbol einen Verweis auf das passende Standardsymbol des aktuellen Symbolthemas an, etwa `xsi-edit-copy-symbolic` auf `edit-copy-symbolic` oder `xsi-search-symbolic` auf `edit-find-symbolic`. Bei einem Themenwechsel passiert das neu. Die Verweise liegen in `~/.cache/nolphin/xsi-fallback`. Nolphin liefert dafür keine fremden Dateien mit und ersetzt nie ein vorhandenes `xsi`-Symbol. In GTK eingebaute Symbole werden als Datei kopiert und behalten die Endung `.symbolic.png`, weil GTK sie sonst falsch einfärbt. Kaputte Verweise im Thema werden übersprungen. Mit `test/icon-theme-coverage` siehst du je Thema, was nach dem Ersatz noch fehlt: `NOLPHIN_COVERAGE_ICONS=<Ordner ohne xsi-Dateien> icon-theme-coverage <Thema> …`. Ohne diesen Ersatz zeigte Nolphin auf fremden Desktops Verbotsschilder statt Symbolen.

**XApp.** Ohne `libxapp` (`-Dxapp=disabled`) gibt es keine Favoriten, die Menüpunkte dafür fehlen dann. Das Statussymbol für Dateivorgänge ist ein `GtkStatusIcon`, und im Fortschrittsfenster entfällt die Fortschrittsanzeige in der Fensterleiste.

**cinnamon-desktop.** Ohne die Bibliothek (`-Dcinnamon_desktop=disabled`) oder ohne ihr Schema `org.cinnamon.desktop.thumbnailers` erzeugt Nolphin Vorschaubilder selbst (`libnolphin-private/nolphin-thumbnailer.c`). Bilder laufen über gdk-pixbuf, alle anderen Dateitypen über die installierten `*.thumbnailer`. Das Format folgt der Freedesktop-Spezifikation, GNOME und Cinnamon benutzen dieselben Dateien in `~/.cache/thumbnails`. Die Programme starten ohne Shell und werden nach 30 Sekunden beendet. Auf Mint bleibt es bei der Bibliothek von Cinnamon.

Bauen ohne beide Bibliotheken:

```bash
meson setup build-minimal -Dcinnamon_desktop=disabled -Dxapp=disabled
ninja -C build-minimal
```

Du kannst den Start auch ohne Installation und ohne eigene XFCE- oder MATE-Sitzung ausprobieren. Das Skript stellt die Umgebung nach, mit eigener D-Bus-Sitzung und ausgeblendeten Schemas von Cinnamon und MATE:

```bash
BUILD=build-minimal test/simulate-other-desktop.sh XFCE
```

## Teststand der Desktops (11. Oktober 2026)

Geprüft wurde auf einem Linux-Mint-Rechner, auf dem zusätzlich XFCE und MATE installiert waren. Alle Funktionsprüfungen liefen in einer echten Sitzung des jeweiligen Desktops, mit dem Build ohne `cinnamon-desktop` und `xapp`. Die Testdaten lagen in eigenen Ordnern und wurden danach gelöscht.

| Prüfung | MATE | XFCE |
|---|---|---|
| Start und Oberfläche, normaler Build | ja (vom Entwickler bestätigt) | ja (vom Entwickler bestätigt) |
| Start ohne `cinnamon-desktop` und `xapp` | ja | ja |
| Vorschaubilder durch das eigene Modul | ja: 6 PNG und 1 JPG, Cache-Dateien tragen `Software: Nolphin`, 256 px | ja: dasselbe |
| Integriertes Terminal im richtigen Ordner | ja | ja |
| Kopieren mit Fortschrittsfenster | ja: 120 Dateien, 12,6 GB, Fortschritt und Titel in der Taskleiste | ja: dasselbe |
| Pause und Fortsetzen | ja: Stand blieb 7 s bei 106 Dateien, danach alle vollständig, Stichproben bitgenau gleich | ja: Stand blieb 7 s bei 51 Dateien, danach alle vollständig, Stichproben bitgenau gleich |
| Favoriten-Menüpunkte ausgeblendet | ja | ja |
| Start ohne Cinnamon-/MATE-Schemas | nachgestellt (Skript) | nachgestellt (Skript) |
| Symbole ohne `xapp-symbolic-icons` | nachgestellt: Seitenleiste, Werkzeugleiste, Menü und Kontextmenü zeigen Symbole (vorher Verbotsschilder) | nachgestellt: dasselbe |
| Statussymbol im Panel bei verstecktem Fortschrittsfenster (Build ohne `xapp`, also `GtkStatusIcon`) | nicht geprüft | ja: erscheint nach dem Schließen des Fensters, ein Klick holt es zurück, am Ende des Vorgangs verschwindet es |
| Symbol-Ersatz mit 11 installierten Symbolthemen (Adwaita, Yaru, Papirus, Papirus-Dark, elementary-xfce, mate, breeze, Mint-Y, Mint-X, Mint-L, hicolor), jeweils ohne `xsi`-Dateien | alle 86 Symbole ersetzt, ladbar und symbolisch | dasselbe |
| Aussehen im Vergleich zum Dateimanager des Desktops (Caja bzw. Thunar) | gleiches Design, gleiche Farben, Schrift, Titelleiste und Ordnersymbole | gleiches Design, gleiche Farben, Schrift, Titelleiste und Ordnersymbole |
| Terminal-Schema des laufenden Desktops hat Vorrang | Test mit den installierten Schemas (`Settings schema test`) | nicht anwendbar (XFCE hat kein eigenes Schema) |

## Bekannte Grenzen auf anderen Desktops

* Das Statussymbol im Panel ist unter XFCE geprüft, unter MATE nicht, weil dort das Panel nicht angesehen wurde.
* Auf dem Testrechner waren die Cinnamon-Pakete weiter installiert. Einen Rechner ganz ohne sie gab es nur in der Nachstellung.
* Für Aktionen, die ein Programm in einem Terminal starten, sucht Nolphin der Reihe nach `x-terminal-emulator`, `mate-terminal`, `xfce4-terminal`, `gnome-terminal` und `xterm`. Das ist eingebaut, wurde aber nie live ausgelöst. Im Test war `xfce4-terminal` nicht installiert.
* Der Symbol-Ersatz ist mit den elf Themen aus der Tabelle geprüft. Bei anderen Themen kann für einzelne Symbole eine Lücke bleiben. Nolphin füllt sie dann nicht mit etwas Erfundenem, `icon-theme-coverage` zeigt sie an.
* Ohne `cinnamon-desktop` fehlt die Prüfung und Reparatur der Rechte des Vorschaubild-Zwischenspeichers (`--fix-cache`).
* Ein Ordner mit 40 000 kleinen Dateien machte die Oberfläche in der Testumgebung über eine halbe Minute zäh und ließ sie zeitweise einfrieren. Ob das nur an der Umgebung lag, wurde nicht verglichen.

---

[Weiter: Nolphin und Nemo →](nolphin-und-nemo.md)
