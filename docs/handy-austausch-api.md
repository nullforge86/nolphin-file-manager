[← Handy-Austausch: Analyse](handy-austausch-analyse.md) | [Startseite](../README.md)

# Handy-Austausch: Schnittstelle (Version 2)

Nolphin stellt diese Schnittstelle am PC bereit, die Android-App benutzt sie. Erreichbar ist sie **nur verschlüsselt** über HTTPS, einen Weg über den Browser des Handys gibt es nicht. Maßgeblich ist immer der Code in `src/nolphin-phone-server.c`.

> **Optionale Erweiterung:** Die Android-App **[Nolphin Handy](https://github.com/kaysiebke-cell/nolphin-handy)** ist ein eigenes Projekt, gebaut nur mit dem Android-Framework und ohne fremde Bibliotheken. Nolphin braucht sie nur für den Handy-Austausch, alles andere läuft ohne sie. Die App verbindet sich per QR-Code, lädt Dateien vom PC, sendet Dateien und ganze Ordner an den PC und ist zugleich ein Dateimanager fürs Handy.
>
> [![Nolphin Handy: Nolphin am PC, davor die App auf dem Handy, hell und dunkel](bilder/handy-erweiterung.png)](https://github.com/kaysiebke-cell/nolphin-handy)

## Grundlagen

- HTTP/1.1 **über TLS** (TLS 1.2 oder 1.3). Das Zertifikat ist **selbst erstellt** (EC P-256, mit `openssl`, gültig 3 Tage) und wird **pro Schlüssel neu erzeugt**. Die App nimmt nur genau dieses Zertifikat an, denn sein Fingerabdruck steht im Link (`f`). Fremde Zertifikate, auch solche von sonst vertrauenswürdigen Stellen, lehnt sie ab. Wer Klartext (`http://`) an den Port schickt, bekommt **keine Antwort**. Siehe [Sicherheit](handy-austausch-analyse.md#sicherheit).
- Fehlt `openssl` oder die TLS-Unterstützung von GLib (`glib-networking`), startet der Austausch nicht und nennt den Grund. Es gibt **keinen Rückfall auf unverschlüsselt**.
- Der Server hört auf allen IPv4-Adressen des PCs, damit dieselbe Sitzung über WLAN und über ein USB-Kabelnetz (USB-Tethering) erreichbar ist. Bearbeitet werden trotzdem nur Anfragen aus privaten Netzen (siehe unten). Die Adresse im QR-Code und im Zertifikat ist die im Panel gewählte, bei gestecktem Kabel steht die des USB-Netzes vorn. Den Port wählt das System beim ersten Start, danach versucht Nolphin, den gemerkten Port wiederzuverwenden.
- Jede Anfrage braucht den Schlüssel als Abfrageparameter `t`. Ohne gültigen Schlüssel antwortet der Server mit `403`. Eine Sperre nach falschen Schlüsseln gibt es bewusst nicht. Bei 128 Bit ist Raten aussichtslos, und eine Sperre könnte am Ende das eigene Handy aussperren.
- Jede Antwort schließt die Verbindung (`Connection: close`). Antworten haben `Cache-Control: no-store` und `X-Content-Type-Options: nosniff`.
- Nur Verbindungen aus Loopback-, privaten und Link-Local-Netzen werden bearbeitet.
- `POST` mit `Transfer-Encoding: chunked` lehnt der Server mit `501` ab. Uploads brauchen `Content-Length`.

## Verbindungslink und QR-Code, Format Version 2

```
nolphin://<IPv4>:<Port>/?t=<Schlüssel>&v=2&f=<Fingerabdruck>
```

So sieht der Link im QR-Code und im Feld des Panels aus. Die App versteht außerdem `https://<IPv4>:<Port>/?t=…&v=2&f=…` und die ältere Form `nolphin://connect?host=<IPv4>:<Port>&t=…&v=2&f=…`.

| Feld | Bedeutung | Regeln |
| ---- | --------- | ------ |
| `<IPv4>` | Adresse des PCs | genau vier Zahlen von 0 bis 255, privat (`10/8`, `172.16/12`, `192.168/16`), Link-Local (`169.254/16`) oder Loopback (`127/8`). Hostnamen und IPv6 werden abgelehnt |
| `<Port>` | Port des Servers | 1 bis 65535 |
| `t` | Schlüssel | genau 32 Zeichen `0-9a-f` (128 Bit aus `/dev/urandom`) |
| `v` | Version des Links | `2`. Jeden anderen Wert und ein fehlendes `v` lehnt die App ab. |
| `f` | Fingerabdruck des Zertifikats | genau 22 Zeichen `A-Za-z0-9_-`: die ersten 16 Bytes (128 Bit) von SHA-256 über das Zertifikat (DER), base64url ohne `=` |

- **Links der Version 1** (`http://…`, ohne Fingerabdruck) lehnt die App mit einer deutlichen Meldung ab. Alte Apps verbinden sich nicht mit einem neuen Nolphin und umgekehrt. Beide müssen auf demselben Stand sein.
- Die **Ablaufzeit `e`** steht nicht mehr im Link, weil er sonst nicht mehr in den QR-Code passen würde. Der Encoder fasst höchstens 106 Zeichen, der längste Link hat 96. Den Ablauf setzt der Server ohnehin selbst durch (siehe `403`). Die App liest ein `e` noch, falls eines da ist.
- Der Link darf höchstens 300 Zeichen lang sein.
- Das Schema `nolphin://` sorgt dafür, dass **kein Browser** den Link öffnet. Gescannt wird mit dem **Scanner der Handy-App** (eigene Kamera, eigener QR-Leser), der sofort verbindet. Der Scanner von Xiaomi (am echten Handy geprüft) zeigt den Link nur als Text oder öffnet `https://`-Links im Browser und gibt nichts an die App zurück. Wer damit scannt, kopiert den Text, und die App liest ihn aus der Zwischenablage (siehe unten). Ein Link von außen, etwa aus einer Kamera-App oder dem Browser, verbindet erst nach einer Bestätigung in der App.

## Lebensdauer des Schlüssels

- Ein Schlüssel gilt standardmäßig **12 Stunden** (`TOKEN_LIFETIME_DEFAULT`). Die Einstellung `phone-token-hours` erlaubt 1 bis 168 Stunden. Für Tests lässt sich die Zeit mit der Umgebungsvariable `NOLPHIN_PHONE_TOKEN_LIFETIME` (in Sekunden) verkürzen.
- **Widerruf:** „Neuen QR-Code erzeugen“ im Panel (oder `nolphin_phone_server_rotate_token ()`) erzeugt einen neuen Schlüssel **und ein neues Zertifikat** mit neuer Ablaufzeit. Der alte Code ist danach völlig wertlos.
- **Merken über einen Neustart:** Adresse, Port, Schlüssel **und Zertifikat samt privatem Schlüssel** stehen in `~/.config/nolphin/phone-session` (Rechte 0600, Ordner 0700), solange der Schlüssel gilt. Schlüssel und Zertifikat werden nur **zusammen** wiederaufgenommen. Fehlt eines oder ist es kaputt, entsteht beides neu. Startet Nolphin den Austausch erneut, nimmt es die Sitzung wieder auf, und das Handy verbindet sich von selbst, ohne neuen QR-Code. Ist der Port belegt, die Adresse eine andere oder der Schlüssel abgelaufen, entsteht ein neuer Schlüssel. Sitzungen aus einer Version vor der Verschlüsselung (ohne Zertifikat) werden nicht übernommen.
- **Beenden** (Knopf oder Menü) und „Neuen QR-Code erzeugen“ widerrufen die gemerkte Sitzung, die Datei wird dabei gelöscht oder ersetzt. Schließen von Nolphin oder die Selbstabschaltung widerrufen sie nicht.
- **Selbstabschaltung:** Nach 15 Minuten ohne gültige Anfrage beendet sich der Server (einstellbar über `phone-idle-minutes`). Eine verbundene App hält ihn durch `GET /wait` am Leben.

## Wege

### `GET /info?t=…`

Prüft Schlüssel und Gegenstelle.

```json
{"app":"nolphin","api":1,"name":"mein-laptop","expires":1700000000,"maxUpload":2147483648,"share":true}
```

`api` ist die Version der Schnittstelle (hier 1), `expires` die Ablaufzeit des Schlüssels und `maxUpload` die größte erlaubte Datei in Bytes. `share` sagt, ob es einen Ausgangsordner (`~/Handy`) gibt, `folders`, ob `/up` das Feld `d` für Unterordner versteht, und `home`, ob der persönliche Ordner lesbar ist (siehe unten).

### `GET /ls?t=…`

Liefert die Dateien im Ausgangsordner `~/Handy` als JSON-Liste. Unterordner, versteckte Dateien, Verknüpfungen und Dateien, die in den letzten 3 Sekunden geändert wurden, fehlen darin. Die Liste hat höchstens 500 Einträge:

```json
[{"n":"Größe Übung ä ö ü ß.jpg","s":4096},{"n":"Bericht (Entwurf) #2 & Co 100%.pdf","s":9000}]
```

`n` ist der Dateiname (UTF-8), `s` die Größe in Bytes.

### `GET /wait?t=…&v=<Stand>`

Der Wartepunkt für die App. Er antwortet, sobald sich die Liste gegenüber dem Stand `v` ändert, **spätestens aber nach 20 Sekunden**. Ohne `v` antwortet er sofort.

```json
{"v":"<md5 der Liste>","files":[{"n":"…","s":123}]}
```

Die App schickt den zuletzt erhaltenen `v` mit. Jede Anfrage zählt als Aktivität und verhindert so die Selbstabschaltung.

### `GET /dl?t=…&n=<Name>`

Lädt eine Datei aus dem Ausgangsordner. `n` ist der Dateiname, prozentkodiert in UTF-8. Antwort `200` mit `Content-Length`, `Content-Type: application/octet-stream` und `Content-Disposition: attachment`. Der Name muss **genau** so im Ordner stehen: kein Pfad, nichts, was die Bereinigung verändern würde, kein Punkt am Anfang. Sonst kommt `404`. Verknüpfungen und Nicht-Dateien liefern `404`. Der Inhalt geht in Stücken von 64 KiB raus und wird nie als Ganzes in den Speicher geladen.

### `GET /dir?t=…&r=home&p=<Unterordner>` und `GET /dl?t=…&r=home&p=<Unterordner>&n=<Name>` (persönlicher Ordner)

Mit `r=home` gelten `/dir` und `/dl` für den **persönlichen Ordner** (`~`, für Tests `NOLPHIN_PHONE_HOME`) statt für den Ausgangsordner `~/Handy`, und zwar nur lesend. Ohne `r` bleibt alles wie oben beschrieben. Jeder andere Wert von `r` liefert `404`. Es gelten dieselben Schutzregeln wie für den Ausgangsordner: Schlüssel, privates Netz, nur Namen ohne `..` und ohne führenden Punkt (versteckte Dateien und Ordner wie `.ssh` sind weder sichtbar noch ladbar), nur echte Ordner und normale Dateien, keine symbolischen Verknüpfungen (`O_NOFOLLOW`). `GET /info` meldet die Fähigkeit mit `"home":true`. Apps sollten das prüfen, weil ältere Nolphin-Versionen `r` einfach ignorieren würden.

### `POST /up?t=…&n=<Name>[&d=<Ordner>]`

Lädt eine Datei in den Eingangsordner „Vom Handy“ hoch. Der Körper der Anfrage sind die Rohdaten der Datei, `Content-Length` ist Pflicht.

Der Name wird bereinigt. Übrig bleibt nur der letzte Pfadteil (`/` und `\` trennen), Steuerzeichen und Zeichen zur Richtungsumkehr fliegen raus, ebenso führende Punkte und Leerzeichen. Der Name wird auf 200 Bytes gekürzt, an einer Zeichengrenze. Bleibt nichts übrig, heißt die Datei „Datei“. Geschrieben wird zuerst in eine Temporärdatei, die dann unter dem endgültigen Namen abgelegt wird. **Überschrieben wird nie**: Gibt es den Namen schon, wird `Name (1).ext`, `Name (2).ext` und so weiter benutzt. Bei Abbruch wird die Temporärdatei gelöscht.

**Ordner (`d`, optional):** Mit `d=Ordner1/Unter` kommt die Datei in diesen Unterordner des Eingangsordners. Fehlende Ordner werden angelegt, vorhandene weiterbenutzt, ohne dass darin etwas überschrieben wird. `/` trennt die Ebenen, höchstens 32. Jede Ebene muss die Bereinigung unverändert überstehen und darf nicht mit einem Punkt beginnen. Sonst gibt es `400`, und nichts wird abgelegt. Ordner, die als Link oder Datei vorhanden sind, werden nicht benutzt. Ob der PC das kann, steht in `/info` als `"folders":true`. Fehlt das Feld, schickt die App einen Ordner als ZIP.

Antwort bei Erfolg: `200` mit `{"ok":true,"name":"<endgültiger Name>"}`.

### `POST /mkdir?t=…&d=<Ordner>`

Legt einen leeren Unterordner im Eingangsordner an, mit denselben Regeln für `d` wie bei `/up`. Ein bestehender Ordner ist kein Fehler. Antwort: `200` mit `{"ok":true}`, bei ungültigem oder fehlendem Namen `400`. Die App braucht das für leere Ordner. Ob der PC es kann, steht ebenfalls in `/info` als `"folders":true`.

### `GET /apk?t=…`

Liefert die Handy-App (`application/vnd.android.package-archive`) über die verschlüsselte Verbindung, sofern sie am PC liegt. Die erste Installation läuft **nicht** über den Browser, sondern von Hand, etwa per USB. Aktualisierungen holt die App danach selbst. Gesucht wird in dieser Reihenfolge: Umgebungsvariable `NOLPHIN_PHONE_APK`, `~/.local/share/nolphin/phone/nolphin-handy.apk`, `<datadir>/nolphin/phone/`, die Systemdatenverzeichnisse. Sonst `404`.

### `GET /` (entfernt)

Es gibt **keine Seite für den Browser des Handys** mehr. `GET /` antwortet auch mit Schlüssel `404`.

## Fehlercodes

| Code | Wo | Bedeutung |
| ---- | -- | --------- |
| 400 | alle | kaputte Anfrage, Kopfzeilen über 16 KiB |
| 403 | alle | Schlüssel fehlt, falsch oder widerrufen (Text „Der Link ist ungültig oder wurde widerrufen.“) oder **abgelaufen** (Text „Der Link ist abgelaufen.“) |
| 404 | `/dl`, `/apk`, `/`, sonstige | Datei nicht vorhanden oder nicht erlaubt, unbekannter Weg (auch `/`) |
| 400 | `/up`, `/mkdir` | ungültiger oder fehlender Ordnername in `d` |
| 411 | `/up` | `Content-Length` fehlt |
| 413 | `/up` | Datei größer als erlaubt (Vorgabe 2 GiB) |
| 500 | `/up` | Schreibfehler, Datei kann nicht abgelegt werden |
| 501 | `/up` | `Transfer-Encoding: chunked` wird nicht unterstützt |
| 507 | `/up` | kein Speicherplatz am PC |

Reißt die Verbindung mitten im Upload ab, antwortet der Server nicht mehr, weil niemand mehr zuhört, und löscht die halbe Datei. Scheitert der TLS-Handshake (Klartext, falsches Protokoll, abgelehntes Zertifikat), gibt es gar keine HTTP-Antwort.

## Grenzen im Server

Kopfzeilen höchstens 16 KiB, 30 Sekunden Zeitgrenze je Verbindung, 8 Arbeitsthreads gleichzeitig (ein `GET /wait` belegt einen davon bis zu 20 Sekunden), Upload standardmäßig höchstens 2 GiB (`phone-max-upload-mb`), Liste höchstens 500 Einträge.

## Verhalten der App

- **Verbinden:** Link prüfen (siehe Format, Version 2 mit Fingerabdruck), `GET /info` über TLS mit dem festgelegten Zertifikat aufrufen, bei Erfolg Adresse, Schlüssel und Fingerabdruck speichern. Eine gespeicherte Verbindung ohne Fingerabdruck (aus einer älteren App) gilt nicht mehr. Antwortet eine ältere Nolphin-Version mit `404` auf `/info`, prüft die App stattdessen `GET /ls`. Meldungen: Schlüssel abgelaufen, Schlüssel abgelehnt (Neustart oder neuer Code), **Zertifikat passt nicht zum QR-Code** (neuer Code am PC, oder jemand im Netz gibt sich als der PC aus, gesendet wird dann nichts), keine Verbindung, kein Nolphin, andere Version der Schnittstelle, Adresse nicht privat. Die App verbietet unverschlüsselten Verkehr auch auf Systemebene (`usesCleartextTraffic=false`).
- **PC → Handy:** Hintergrunddienst mit `GET /wait`. Neue Dateien (Name und Größe noch nicht bekannt) werden mit `GET /dl` nach `Download/Nolphin` geladen, in Stücken von 64 KiB, mit Fortschritt und Abbruch. Beim allerersten Verbinden werden vorhandene Dateien nicht geladen. Wird abgebrochen, lädt die App die Datei nicht von selbst erneut.
- **Scannen:** Der Knopf „QR-Code scannen und verbinden“ (und die Verknüpfung am App-Symbol) öffnet die Kamera der App. Der eigene QR-Leser liest den Code, auch schräg gehalten, mit Spiegelung und teilweise verdeckt, soweit die Fehlerkorrektur des QR-Codes reicht, und verbindet sofort. Liegt ein **Nolphin-Link in der Zwischenablage**, der höchstens 2 Minuten alt ist, bietet die App beim Öffnen an, sich damit zu verbinden („Mit diesem PC verbinden?“). Sonst gibt es den Knopf „Link aus der Zwischenablage einfügen“. Links von außen (Kamera-App, Browser, andere App) fragen immer erst nach.
- **Handy → PC:** Teilen-Menü („Nolphin (PC)“) oder Dateiauswahl in der App. Die Datei wird zunächst im Zwischenspeicher der App abgelegt (so ist die Länge immer genau), dann mit `POST /up` und fester Länge gesendet, in Stücken von 64 KiB, mit Fortschritt und Abbruch.
- **Aktualisieren:** Die App holt im Hintergrund `GET /apk` (höchstens alle 30 Minuten) und vergleicht die Versionsnummer der Datei mit der eigenen. Ist sie höher, zeigt die Startseite „Neue Version“ und „Aktualisieren“. Die Installation läuft über den Paketinstaller von Android (gleiche Signatur, Daten und Verbindung bleiben). Beim ersten Mal fragt Android nach der Erlaubnis „Apps installieren“ (`REQUEST_INSTALL_PACKAGES`).
- **Zertifikat passt nicht beim Warten:** Statusmeldung „Schlüssel ungültig: Das Zertifikat des PCs passt nicht zum QR-Code. QR-Code am PC neu scannen“, neuer Versuch erst nach 15 Sekunden.
- **Schlüssel ungültig (`403`) beim Warten:** Statusmeldung „Schlüssel abgelaufen: QR-Code am PC neu scannen“, die App versucht es weiter.
- **Verbindung weg:** Statusmeldung „PC nicht erreichbar, neuer Versuch …“, alle fünf Sekunden ein neuer Versuch. Halbe Dateien werden gelöscht.

## Beispiele

```bash
# Nur zum Ausprobieren am eigenen PC: -k prüft das Zertifikat NICHT (die App prüft den Fingerabdruck).
URL='https://192.168.1.10:40000'; T='0123456789abcdef0123456789abcdef'
curl -k "$URL/info?t=$T"                                 # Prüfen
curl -k "$URL/ls?t=$T"                                   # Liste
curl -k -o foto.jpg "$URL/dl?t=$T&n=foto.jpg"            # Laden
curl -k -X POST --data-binary @foto.jpg "$URL/up?t=$T&n=foto.jpg"   # Senden
```
