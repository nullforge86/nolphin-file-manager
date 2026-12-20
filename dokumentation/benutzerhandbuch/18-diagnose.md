# Diagnose und Fehlerbericht

Wenn etwas nicht so läuft wie erwartet, öffne **Werkzeuge → System → Diagnose** im Registerband oder **⋮ → Diagnose** am rechten Fensterrand.

Das Panel öffnet sich rechts im Arbeitsbereich. In der Menüleiste (**Alt**) stehen unter **Hilfe → Diagnose** dieselben Teile einzeln:

| Teil | Zeigt |
| ------- | ----- |
| Protokolle anzeigen | die letzten Zeilen des lokalen Protokolls |
| Fehlerbericht erstellen … | schreibt einen Bericht in eine Datei |
| Systeminformationen | Version, System, verfügbare Dienste und gefundene Werkzeuge |
| Plugin-Status | welche Erweiterungen geladen wurden |

Alle vier öffnen dasselbe Panel, jeweils auf einem eigenen Reiter: **Protokolle**, **System**, **Plugins** und **Fehlerbericht**. Ist der Arbeitsbereich zu schmal für alle Reiter, wählst du sie oben aus einer Liste.

![Das Diagnose-Panel mit den Systeminformationen](../../ressourcen/bilder/panel-diagnose.png)

## System

Der Reiter **System** zeigt:

| Abschnitt | Inhalt |
| --------- | ------ |
| Programm | Version von Nolphin und GTK |
| System | Betriebssystem, Desktop, Sprache, Thema |
| GVfs-Dienste | welche Adressarten dein System kennt, etwa `sftp`, `smb` oder `dav` |
| Gefundene Werkzeuge | `zip`, `7z`, `rsync`, `git`, `gpg`, `pdfinfo` und weitere, jeweils mit Pfad oder dem Vermerk „fehlt“ |

Fehlt ein Werkzeug, erklärt das meist, warum eine Funktion einen Hinweis statt eines Ergebnisses zeigt. **Kopieren** übernimmt den ganzen Text in die Zwischenablage.

## Protokoll

Nolphin schreibt seine Meldungen lokal nach `~/.local/share/nolphin/logs/nolphin.log`. Das Panel zeigt die letzten Zeilen davon.

## Fehlerbericht

Auf dem Reiter **Fehlerbericht** legt **Bericht erstellen …** eine **Datei auf deinem Rechner** an, mit Versionen, Systeminformationen, Plugin-Status und den letzten 200 Zeilen des Protokolls. Nolphin **schickt nichts von selbst weg**. Wem du die Datei gibst, entscheidest du.

> **Tipp:** Schreib zum Bericht dazu, was du getan hast, was du erwartet hast und was stattdessen passiert ist. Damit lässt sich ein Fehler am schnellsten finden.

---

[Zurück zur README](../../README.md)
