# Abhängigkeiten

Diese Datei listet alle Bibliotheken und Werkzeuge, die Nolphin wirklich benutzt, mit den Paketnamen für Linux Mint, Ubuntu und Debian. Sie wird bei jeder Änderung der Abhängigkeiten nachgezogen. Grundlage sind `meson.build`, `meson_options.txt` und die Programmaufrufe im Quellcode, nicht die Spezifikation.

## Alles auf einmal installieren

Pflicht und die üblichen optionalen Pakete:

```bash
sudo apt install \
  meson ninja-build \
  libgtk-3-dev libvte-2.91-dev \
  libgail-3-dev libx11-dev libjson-glib-dev libpango1.0-dev \
  libgirepository1.0-dev gobject-introspection gtk-doc-tools intltool itstool \
  libgsf-1-dev libexif-dev libexempi-dev
```

Optional für Cinnamon (siehe Abschnitt 2):

```bash
sudo apt install libxapp-dev libcinnamon-desktop-dev
```

Werkzeuge, die Nolphin zur Laufzeit aufruft (siehe Abschnitt 3):

```bash
sudo apt install \
  git gnupg acl coreutils zip unzip tar xz-utils zstd lz4 p7zip-full rsync \
  poppler-utils gstreamer1.0-tools openssl glib-networking
```

## 1. Pflicht

Ohne diese Pakete schlägt der Build fehl. Sie stehen in `meson.build` als `dependency(...)` ohne `required: false`.

| Bibliothek | Paket | Mindestversion |
|---|---|---|
| GTK3 | `libgtk-3-dev` | 3.10.0 |
| GLib, GIO, GObject, GModule | `libglib2.0-dev` | 2.45.7 |
| GObject Introspection | `libgirepository1.0-dev`, `gobject-introspection` | 1.0 |
| JSON-GLib | `libjson-glib-dev` | 1.6 |
| GAIL | `libgail-3-dev` | keine |
| X11 | `libx11-dev` | keine |
| VTE (eingebautes Terminal) | `libvte-2.91-dev` | 0.40 |
| Pango | `libpango1.0-dev` | 1.44.0 |
| libgsf | `libgsf-1-dev` | keine |
| Build-Werkzeuge | `meson`, `ninja-build`, `gtk-doc-tools`, `intltool`, `itstool` | keine |

cinnamon-desktop und XApp waren früher Pflicht. Damit Nolphin auch unter XFCE und MATE läuft, sind sie heute abschaltbar (Abschnitt 2).

## 2. Optional beim Bauen

Diese Optionen stehen in `meson_options.txt`. Abgeschaltet wird mit `-D<option>=false`, bei `cinnamon_desktop` und `xapp` mit `=disabled`. Ohne beide baust du so: `meson setup build -Dcinnamon_desktop=disabled -Dxapp=disabled`.

Fehlen zur Laufzeit die Desktop-Schemas von Cinnamon, MATE und GNOME, nimmt Nolphin eigene Ersatz-Schemas (`org.nolphin.compat.*`). Ausprobieren lässt sich das ohne Installation mit `test/simulate-other-desktop.sh`.

| Bibliothek | Paket | Option | Standard | Wofür |
|---|---|---|---|---|
| cinnamon-desktop | `libcinnamon-desktop-dev` | `cinnamon_desktop` (auto/enabled/disabled) | auto | Vorschaubilder. Ohne die Bibliothek, oder wenn zur Laufzeit ihr Schema `org.cinnamon.desktop.thumbnailers` fehlt, erzeugt Nolphin die Vorschaubilder selbst (`nolphin-thumbnailer.c`, mit gdk-pixbuf und den installierten `*.thumbnailer`). |
| XApp | `libxapp-dev` | `xapp` (auto/enabled/disabled) | auto | Favoriten, Statussymbol und Fensterleisten-Fortschritt von XApp. Ohne XApp fehlen die Favoriten-Menüpunkte, das Statussymbol ist ein `GtkStatusIcon`. |
| xapp-symbolic-icons | `xapp-symbolic-icons` | nur Laufzeit | empfohlen | Die `xsi-*`-Symbole für Menüs, Werkzeugleiste und Seitenleiste. Fehlt das Paket, greift Nolphin auf die Standardsymbole des Symbolthemas zurück (`nolphin-icon-fallback.c`). |
| libexif | `libexif-dev` | `exif` | an | EXIF-Daten von Bildern |
| Exempi | `libexempi-dev` | `xmp` | an | XMP-Metadaten |
| Tracker | `libtracker-sparql-3.0-dev` (Name hängt von der Version ab) | `tracker` | aus | Suchindex von Tracker |
| gtk-layer-shell | `libgtk-layer-shell-dev` | `gtk_layer_shell` | aus | Desktop unter Wayland |
| SELinux | `libselinux1-dev` | `selinux` | aus | SELinux-Unterstützung |

## 3. Optional zur Laufzeit

Diese Programme werden nicht gelinkt. Nolphin sucht sie erst, wenn eine Funktion sie braucht, und startet sie ohne Shell. Fehlt eines, ist die Funktion ausgegraut oder meldet, was fehlt. Vorgetäuscht wird nichts. Unter **Werkzeuge → System → Diagnose** siehst du, welche davon auf deinem Rechner gefunden wurden.

| Werkzeug | Paket | Wofür |
|---|---|---|
| `git` | `git` | Git-Symbole und Git-Seite |
| `gh` | `gh` | nur der Reiter GitHub auf der Git-Seite; anmelden mit `gh auth login` |
| `gpg` | `gnupg` | Verschlüsseln und Entschlüsseln |
| `getfacl`, `setfacl` | `acl` | ACL-Verwaltung |
| `b2sum` | `coreutils` (meist schon da) | BLAKE2-Prüfsummen |
| `diff` | `diffutils` (meist schon da) | Vergleich von Versionen |
| `zip`, `unzip` | `zip`, `unzip` | ZIP-Archive |
| `tar` | `tar` (meist schon da) | TAR, TAR.GZ, TAR.BZ2, TAR.XZ |
| `xz`, `zstd`, `lz4` | `xz-utils`, `zstd`, `lz4` | TAR.XZ, TAR.ZST, TAR.LZ4 und Einzeldateien |
| `7z` | `p7zip-full` | 7Z, dazu Auslesen und Entpacken von CAB, ARJ, LZH, ISO, CPIO, RPM, DEB |
| `rsync` | `rsync` | Ordner vergleichen und abgleichen |
| `pdfinfo`, `pdftocairo` | `poppler-utils` | Eckdaten und Vorschaubild von PDF-Dateien |
| `gst-discoverer-1.0` | `gstreamer1.0-tools` | Dauer, Codecs, Auflösung von Audio und Video |
| `openssl` | `openssl` | Zertifikat für den Handy-Austausch (Abschnitt 5) |
| `stl-thumb` | Bezugsquelle je nach System | Vorschaubilder für STL-Dateien |
| `f3d` | `f3d` | Vorschaubilder für weitere CAD-Formate |
| `file-roller` | `file-roller` | nur als Programm zum Öffnen, wenn du etwas auf ein Archivsymbol ziehst, und als MIME-Vorschlag. Die Archivfunktionen von Nolphin laufen über die Werkzeuge oben. |

Den DEB-Ersteller gibt es ohne Zusatzwerkzeug: Er schreibt das Paket selbst mit GLib und GIO, `dpkg-deb` braucht er nicht. Die Diagnose führt `dpkg-deb` trotzdem in ihrer Liste, damit man sieht, ob es da ist.

PDF und Medien laufen bewusst über die Programme `pdfinfo`, `pdftocairo` und `gst-discoverer-1.0` und nicht über die Bibliotheken Poppler-GLib und GStreamer. Deren Entwicklungspakete hätten zum Bauen `sudo` gebraucht. Eine Dokumentvorschau über `libreoffice --headless` ist noch nicht eingebaut.

## 4. Handy-App für Android (nur zum Bauen der App)

Freigegeben am 11. Oktober 2026. Die App ist ein eigenes Projekt (`nolphin-handy`) und wird nur gebaut, wenn du dort `build.sh` aufrufst. Nolphin selbst braucht nichts davon. Liegt die APK nicht vor, kann Nolphin die App nicht aktualisieren. Den Handy-Austausch gibt es ohne App sowieso nicht, seit er nur noch verschlüsselt läuft.

| Werkzeug | Paket | Bemerkung |
|---|---|---|
| JDK | `openjdk-17-jdk-headless` oder neuer | `javac`, `keytool` |
| Android SDK | kein Mint-Paket, selbst installiert (`ANDROID_HOME`, sonst `~/Android/Sdk`) | `platforms/android-34/android.jar` und aus `build-tools` die Programme `aapt2`, `d8`, `zipalign`, `apksigner` |
| Schlüsselbund | `libsecret-tools` (`secret-tool`) | hält das Passwort des Signaturschlüssels im Schlüsselbund des Systems |
| Testwerkzeuge | `gcc`, `libglib2.0-dev` | `nolphin-handy/test.sh` übersetzt damit den C-Encoder für die Test-QR-Codes |

Eine Alternative ohne diese Werkzeuge gibt es nicht, denn den unverschlüsselten Weg über den Browser des Handys gibt es nicht mehr.

## 5. Handy-Austausch: openssl und TLS

Freigegeben am 12. Oktober 2026.

Der Handy-Austausch läuft nur noch verschlüsselt. Dafür braucht der PC das Programm `openssl` und die TLS-Unterstützung von GLib aus dem Paket `glib-networking`, das auf Cinnamon-Systemen ohnehin installiert ist. Nolphin erzeugt für jeden Schlüssel ein eigenes, selbstsigniertes Zertifikat (EC P-256, drei Tage gültig) mit `openssl req -x509`. Der Aufruf läuft ohne Shell, mit festen Argumenten und einer vorher geprüften IPv4-Adresse. Der Fingerabdruck des Zertifikats steht im QR-Code, und die App nimmt nur genau dieses Zertifikat an.

Pflicht ist das **nur für den Handy-Austausch**. Ohne `openssl` oder ohne TLS-Unterstützung startet er nicht und sagt, warum. Auf eine unverschlüsselte Verbindung fällt Nolphin nie zurück. Alles andere läuft normal weiter.

Eine Lösung ohne neue Abhängigkeit gab es nicht: GLib kann keine Zertifikate erzeugen. GnuTLS direkt zu benutzen hätte ein Entwicklungspaket zum Bauen und deutlich mehr eigenen Code bedeutet.

| Aufgabe | Paket | Wann |
|---|---|---|
| Zertifikat erzeugen | `openssl` | beim Start des Handy-Austauschs und beim Schlüsselwechsel |
| TLS für GIO | `glib-networking` | stellt `GTlsServerConnection` bereit |

**Wo der private Schlüssel liegt:** Er entsteht in einem privaten Temporärordner (Rechte 0700), der gleich danach wieder gelöscht wird. Danach liegt er im Speicher des Servers und in `~/.config/nolphin/phone-session` (Datei 0600, Ordner 0700). So findet das Handy den PC nach einem Neustart von Nolphin wieder, ohne neuen QR-Code. „Beenden“ löscht diese Datei, „Neuen QR-Code erzeugen“ ersetzt sie.

---

[Zurück zur README](../../README.md)
