# Handy-Austausch

Bilder, Dateien und Ordner gehen **in beide Richtungen** zwischen Handy und PC, über das WLAN oder ein USB-Kabel und immer **verschlüsselt**. Am Handy brauchst du dafür die kleine **Nolphin-Handy-App** für Android, ein eigenes Projekt. Am PC gibt es nichts einzustellen, Nolphin braucht dort nur `openssl` (siehe unten).

![Seitenleiste mit dem Eintrag Handy, in der Mitte der Ordner Handy mit dem Unterordner „Vom Handy“, rechts das Panel mit QR-Code, Link und der Liste der empfangenen Dateien](../../ressourcen/bilder/panel-handy.png)

## Verbinden

1. Wähl im Registerband **Teilen → Handy-Austausch**. Nolphin startet den Austausch, zeigt rechts den **QR-Code** und öffnet in der Hauptansicht den Ordner `~/Handy`. Den Ordner erreichst du auch jederzeit über **Handy** in der Seitenleiste unter „Mein Rechner“.
2. Öffne am Handy die Nolphin-Handy-App und tipp auf **QR-Code scannen und verbinden**. Halt die Kamera **ruhig und gerade** auf den QR-Code am PC, etwa 15 bis 30 cm entfernt. Die App liest ihn selbst und verbindet sich sofort. Danach steht dort „Verbunden“, und am PC bekommt „Handy“ in der Seitenleiste einen grünen Punkt.
3. **Beenden** schließt den Austausch wieder.

Handy und PC müssen im selben WLAN sein. Alternativ geht es über ein USB-Kabel mit USB-Tethering: Steckt das Kabel, nimmt Nolphin dessen Adresse zuerst, und im Panel steht „Läuft über das USB-Kabel“.

Die App verbindet sich **nur mit diesem PC**. Der QR-Code enthält neben dem Schlüssel den Fingerabdruck des Zertifikats, das Nolphin für diesen Austausch erzeugt hat. Gibt sich ein anderer Rechner als dein PC aus, lehnt die App ihn ab.

Unter dem QR-Code steht der Link, den du mit dem Knopf daneben kopieren kannst, falls die Kamera nicht mitspielt. In der App fügst du ihn mit **Link aus der Zwischenablage einfügen** ein. Hast du ihn gerade erst kopiert, bietet die App ihn beim Öffnen auch von selbst an.

## Mit der App

- Neue Dateien aus `~/Handy` landen von selbst auf dem Handy im Ordner `Download/Nolphin`, mit einer Benachrichtigung.
- Dateien und ganze Ordner vom Handy schickst du über **Teilen → Nolphin (PC)**, in der App über **Dateien an den PC senden …** oder im Dateimanager der App über **An den PC senden**.
- Die App ist zugleich ein **Dateimanager fürs Handy**, mit Kopieren, Verschieben, Umbenennen, ZIP, Papierkorb und Speicheranalyse. Mehr dazu in der README des App-Projekts.
- Drückst du lange auf das App-Symbol, erscheint die Verknüpfung **QR-Code scannen**.

Der Scanner der App kommt ohne Knöpfe aus. Wird das Bild unscharf, tipp darauf, dann stellt er scharf. Oben zeigt er, ob der Code im Bild ist („QR-Code im Bild, aber noch unscharf“), unten steht eine Diagnosezeile. Er liest den Code auch bei schräg gehaltenem Handy und trotz Spiegelungen. Mit der Zurück-Taste des Handys verlässt du ihn.

Der Schlüssel im QR-Code gilt, solange der Austausch am PC läuft, längstens 12 Stunden. Startest du Nolphin neu oder drückst **Neuen QR-Code erzeugen** (Knopf neben dem Link), sind der alte Code und sein Zertifikat sofort ungültig. Scann dann einfach den neuen. Meldet die App „Schlüssel abgelaufen“ oder „Zertifikat passt nicht zum QR-Code“, ist genau das passiert.

Die Startseite der App zeigt nur, was gerade gebraucht wird: ohne Verbindung einen Knopf zum Scannen, mit Verbindung den Status, „Dateien an den PC senden …“ und „Verbindung trennen“.

Jeden Link prüft die App, bevor sie ihn speichert. Sie nimmt nur Adressen aus dem eigenen Netz an, fragt beim PC nach, ob dort Nolphin antwortet und der Schlüssel gilt, und sagt sonst genau, was nicht stimmt. Kommt ein Link **von außen**, etwa aus einer Kamera-App, dem Browser oder einer anderen App, verbindet sie erst nach einer Rückfrage, in der die Adresse des PCs steht. Bestätige nur, wenn du den Code gerade selbst an deinem PC aufgerufen hast.

### Übertragungen in der App

- Beim Laden und Senden zeigt die App den **Fortschritt** („Lade Bild.jpg: 45 %“) und einen Knopf **Übertragung abbrechen**. Eine abgebrochene Datei lädt sie nicht von selbst neu.
- Reißt die Verbindung ab, löscht die App die halbe Datei und versucht es weiter („PC nicht erreichbar, neuer Versuch …“).

## Menü

Im Registerband unter **Teilen** stehen **An Handy** (nur, wenn Dateien ausgewählt sind) und **Handy-Austausch**. In der Menüleiste (**Alt**) unter **Datei → Handy** findest du außerdem **Neuen QR-Code erzeugen** und **Austausch beenden**. Beide sind nur aktiv, solange der Austausch läuft.

## Einstellungen

Die Werte liegen in GSettings (`org.nolphin.preferences`). Ändern kannst du sie mit `gsettings` oder dconf:

| Schlüssel | Bedeutung | Vorgabe |
| --------- | --------- | ------- |
| `phone-folder` | Ordner „Handy“ mit dem Unterordner „Vom Handy“ (leer heißt `~/Handy`) | leer |
| `phone-token-hours` | wie viele Stunden der Schlüssel gilt (1 bis 168) | 12 |
| `phone-idle-minutes` | nach wie vielen Minuten ohne Anfrage der Austausch sich abschaltet (1 bis 240) | 15 |
| `phone-max-upload-mb` | größte Datei vom Handy in MiB (1 bis 4096) | 2048 |

Neue Werte gelten ab dem nächsten Start des Austauschs.

## Die beiden Ordner

| Ordner | Richtung | Inhalt |
| ------ | -------- | ------ |
| `~/Handy/Vom Handy` | Handy → PC | Hier kommen die Dateien an, die du am Handy auswählst. |
| `~/Handy` | PC → Handy | Alle Dateien direkt in diesem Ordner kann das Handy laden, Unterordner nicht. |

Beide Ordner legt Nolphin selbst an.

## Vom Handy zum PC

Teil Dateien oder Ordner aus der App, oder aus jeder anderen App mit Teilen-Menü, an **Nolphin (PC)**. Sie erscheinen in `Vom Handy` und in der Liste „Empfangen“ im Panel. Ordner kommen mit allen Unterordnern an.

## Vom PC zum Handy

Dafür gibt es zwei Wege:

- **Ziehen:** Zieh Dateien aus der Hauptansicht auf **Handy** in der Seitenleiste.
- **Rechtsklick:** Wähl Dateien aus und dann **An Handy senden**.

![Kontextmenü einer Datei mit dem Eintrag „An Handy senden“](../../ressourcen/bilder/kontextmenue-handy.png)

Beide Wege **kopieren**, das Original bleibt, wo es ist. Die Kopie kommt von selbst aufs Handy, allerdings erst, wenn sie fertig kopiert ist, also nach etwa drei Sekunden.

## Sicherheit

- Die Verbindung ist mit TLS **verschlüsselt**. Wer im WLAN mitliest, kann damit nichts anfangen. Nolphin erzeugt für jeden Schlüssel ein eigenes Zertifikat, und die App nimmt nur genau dieses an.
- Der QR-Code enthält den **Schlüssel**. Zeig ihn nur deinem eigenen Handy, fotografier ihn nicht und beende den Austausch, wenn du fertig bist. Wer den Code gesehen hat, kann sich verbinden, bis er widerrufen ist. **Neuen QR-Code erzeugen** widerruft ihn sofort.
- Angenommen werden nur Verbindungen aus dem eigenen Netz, also von privaten Adressen.
- Der Austausch läuft nur, wenn du ihn gestartet hast. Nach 15 Minuten ohne Anfrage beendet er sich selbst.
- Hochgeladene Dateien überschreiben nie etwas. Gibt es den Namen schon, hängt Nolphin „(1)“ an.
- Einen unverschlüsselten Weg gibt es nicht, auch keine Webseite für den Browser des Handys.
- Am PC braucht es `openssl` und `glib-networking`, auf Cinnamon-Systemen ist das üblicherweise da. Fehlt eines, startet der Austausch nicht und nennt den Grund.
- Die Sitzung, also Schlüssel, Zertifikat und dessen privater Schlüssel, liegt nur für dich lesbar in `~/.config/nolphin/phone-session`. So findet das Handy den PC nach einem Neustart wieder. **Beenden** löscht die Datei, **Neuen QR-Code erzeugen** ersetzt sie.

## Wenn es nicht klappt

| Problem | Ursache und Lösung |
| ------- | ------------------ |
| „Kein lokales Netzwerk gefunden“ | Der PC hängt an keinem WLAN oder LAN. Verbinde ihn und öffne den Austausch erneut. |
| Die App verbindet nicht („Keine Verbindung zum PC“) | Eine Firewall am PC blockiert, oder das WLAN trennt die Geräte voneinander, wie es Gast-WLANs oft tun. Ein USB-Kabel mit USB-Tethering umgeht das. |
| Die Kamera erkennt den Code nicht | Link mit dem Knopf daneben kopieren und in der App über **Link aus der Zwischenablage einfügen** einfügen. |
| Der Scanner des Handys, etwa der von Xiaomi, zeigt nur Text | Er gibt das Ergebnis nicht an die App weiter. Nimm den Scanner **in der App** (**QR-Code scannen und verbinden**). |
| Chrome zeigt „Dies ist keine sichere Verbindung“ | Ein Browser kann den Fingerabdruck nicht prüfen. Tipp **nicht** auf „Weiter“, schließ den Tab und scann in der App. |
| „Zertifikat des PCs passt nicht zum QR-Code“ | Entweder wurde am PC ein neuer Code erzeugt (dann den neuen scannen), oder jemand im Netz gibt sich als dein PC aus. Gesendet wurde nichts. |
| Der Austausch startet nicht („openssl fehlt“) | Installier `openssl` und `glib-networking`. Ohne Verschlüsselung geht es nicht. |
| Der Scanner der App liest den Code nicht | Unten im Scanner steht eine Zeile mit Kameragröße, Zahl der gelesenen Bilder und Zahl der gefundenen Suchmuster. Bei „Suchmuster: 3“ sieht er den Code, kann ihn aber nicht lesen: etwas näher ran oder weiter weg, ruhig halten, aufs Bild tippen. Bei 0 bis 2 sieht er den Code gar nicht: den ganzen Code ins Bild nehmen, Spiegelungen vermeiden, den Mauszeiger vom Code wegschieben. Wenn alles nicht hilft, Link kopieren und in der App einfügen. |
| Das Senden vom Handy schlägt fehl | Den Grund nennt die App in ihrem Protokoll, etwa „Schlüssel abgelaufen“ oder „PC antwortet mit Fehler …“. Nach einem Neustart von Nolphin den QR-Code neu scannen. |
| Der Upload bricht ab | Schau, ob im Ordner `Vom Handy` genug Platz ist. Eine einzelne Datei darf höchstens 2 GiB groß sein. |
| Der PC hat mehrere Netzwerke | Dann bietet das Panel eine Auswahl der Netzwerkadresse an. Nimm die des WLANs, in dem das Handy ist. |

## Die App installieren

Die App gibt es nicht im Play Store, und den Weg über den Browser des Handys gibt es seit der Verschlüsselung nicht mehr. Für die **erste Installation** kopierst du die Datei `nolphin-handy.apk` aufs Handy, zum Beispiel per USB-Kabel, und öffnest sie dort. Wurde die App vor der Installation von Nolphin gebaut, liegt sie danach unter `/usr/local/share/nolphin/phone/` (beim Debian-Paket unter `/usr/share/nolphin/phone/`). Sonst findest du sie im Build-Ordner der App, `nolphin-handy/build/`. Android fragt dann nach der Erlaubnis „Apps aus dieser Quelle installieren“, und je nach Hersteller warnt ein Schutzprogramm, bei Xiaomi etwa „Mi Protect“. Das ist normal. Die App enthält keine fremden Bibliotheken, ihr Quelltext liegt im Projekt [nolphin-handy](https://github.com/kaysiebke-cell/nolphin-handy). **Aktualisierungen** holt sie sich danach selbst über die verschlüsselte Verbindung.

## Grenzen

Vom PC aus kannst du das Handy **nicht** durchsuchen. Der Austausch läuft immer über die App, ohne sie gibt es ihn nicht. Willst du die Ordner des Handys wie einen normalen Ordner öffnen, schließ es per USB-Kabel an und stell am Handy den Übertragungsmodus „Dateien“ ein.

---

[Zurück zur README](../../README.md)
