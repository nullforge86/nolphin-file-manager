# Prüfsummen, Verschlüsselung und Rechte

## Prüfsummen

Rechtsklick auf eine Datei → **Prüfsumme berechnen …** öffnet einen kleinen Dialog mit der Prüfsumme. Zur Wahl stehen MD5, SHA-1, SHA-256, SHA-512 und BLAKE2. So prüfst du zum Beispiel, ob ein Download unverändert angekommen ist: Füg den Wert von der Webseite ein, und Nolphin zeigt, ob er passt.

## Verschlüsseln

Rechtsklick → **Verschlüsseln …** verschlüsselt eine Datei mit **GPG** und fragt nach den nötigen Angaben. Dafür muss `gpg` installiert sein. **Entschlüsseln …** macht den Weg zurück.

## Eigenschaften und Zugriffsrechte

**Alt+Eingabe** oder Rechtsklick → Eigenschaften öffnet die Eigenschaften im Arbeitsbereich.

![Eigenschaften-Panel mit Zugriffsrechten und ACL-Bereich](../../ressourcen/bilder/panel-eigenschaften.png)

| Bereich | Inhalt |
| ------- | ------ |
| Allgemein | Typ, Ort, Änderungs- und Zugriffsdatum |
| Zugriffsrechte | Lesen, Schreiben, Ausführen für Eigentümer, Gruppe und Andere |
| Besitzer / Gruppe | wem die Datei gehört |
| Auf Inhalt übertragen | überträgt die Rechte eines Ordners auf alles, was darin liegt |
| Weitere Benutzer und Gruppen | **ACL**: zusätzliche Rechte für einzelne Personen oder Gruppen |

> **Voraussetzung für ACL:** `getfacl` und `setfacl`. Über das Namensfeld und **Hinzufügen** gibst du einer weiteren Person oder Gruppe Rechte.

## Symbol wählen

Ein Klick auf das große Symbol im Eigenschaften-Panel öffnet eine Auswahl. Oben wählst du die Kategorie aus einer Liste, daneben steht das Suchfeld. Die Suche läuft schon beim Tippen und durchsucht alle Symbole. Dort suchst du ein neues Symbol für Ordner oder Dateien aus. Mit **Bild wählen …** nimmst du ein eigenes Bild.

![Die Symbolauswahl mit Kategorien und Suchfeld](../../ressourcen/bilder/panel-symbol-waehlen.png)

## Papierkorb

Gelöschte Dateien landen zuerst im Papierkorb. Wie lange sie dort bleiben und ab welcher Größe Nolphin warnt, stellst du in den Einstellungen ein.

---

[Zurück zur README](../../README.md)
