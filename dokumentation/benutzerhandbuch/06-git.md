# Git

Nolphin zeigt den Git-Zustand direkt an den Dateien und bringt eine eigene Git-Seite im Arbeitsbereich mit. Voraussetzung ist ein installiertes `git`.

## Symbole an den Dateien

In einem Repository tragen die Dateien kleine Symbole:

| Symbol | Bedeutung |
| ------ | --------- |
| Häkchen | hinzugefügt, also für den nächsten Commit vorgemerkt |
| Ausrufezeichen | geändert |
| Plus | neu, noch nicht versioniert |
| eigenes Symbol | Konflikt |

![Dateien eines Git-Ordners mit Overlay-Symbolen](../../ressourcen/bilder/git-overlays.png)

Den Status holt Nolphin im Hintergrund, er aktualisiert sich von selbst.

## Die Git-Seite öffnen

Rechtsklick auf eine Datei oder einen Ordner → **Git**. Die Seite öffnet sich im Arbeitsbereich und zeigt immer das Repository des aktuellen Ordners. Liegt der Ordner in keinem Repository, sagt sie das. Im Reiter „Änderungen“ kannst du dann eines anlegen oder klonen.

Oben steht eine Leiste mit **Fetch**, **Pull**, **Push** und **Status**, die du von jedem Reiter aus erreichst. Darunter liegt das Ausgabefeld: Jeder Befehl zeigt dort, was er tut und ob er geklappt hat. Läuft etwas länger, kannst du es abbrechen. Vor Aktionen, die Daten kosten können, fragt die Seite nach.

Ist der Arbeitsbereich zu schmal für alle Reiter, wählst du sie oben aus einer Liste. Über dem Ausgabefeld bleiben **Abbrechen** und der Fortschritt immer sichtbar. **Leeren**, **Kopieren** und „Build-Status nach Push“ rücken bei wenig Platz ins Menü **⋮**.

![Git-Seite mit den Schritten Änderungen, Speichern und Server](../../ressourcen/bilder/panel-git.png)

## Der Reiter „Schnell“

Hier startet die Seite, und für den Alltag reicht er meist:

1. **Änderungen ansehen und vormerken:** „Status“ zeigt, was geändert, neu oder gelöscht ist. „Alle hinzufügen“ merkt alles vor, „Auswahl hinzufügen“ nur die im Hauptfenster markierten Dateien. „Unterschiede“ zeigt die Änderungen im Detail.
2. **Speichern (Commit):** eine kurze Nachricht eintragen und **Commit** drücken. Ist noch nichts vorgemerkt, merkt Nolphin alle Änderungen selbst vor. **Commit + Push** lädt das Ergebnis gleich hoch.
3. **Mit dem Server:** Synchronisieren, Abgleichen (zeigt Unterschiede zwischen lokal und Server, ohne etwas zu ändern), Pull und Push. Darunter kannst du einen Server eintragen, ein Repository klonen oder ein neues anlegen.

Kennt Git deinen Namen noch nicht, zeigt die Seite den passenden Befehl für die Einrichtung. Ob noch Commits auf den Push warten, verrät „Vor dem Push prüfen“ im Reiter „Server“.

## Die anderen Reiter

| Reiter | Was du dort machst |
| ------ | ------------------ |
| Änderungen | vormerken und aus der Vormerkung nehmen, Unterschiede ansehen, verschieben und umbenennen, löschen, Änderungen verwerfen, Commit (auch nachträglich ändern), Reset, Stash, nicht versionierte Dateien bereinigen (mit Vorschau), Repository anlegen oder klonen |
| Verlauf | Commits ansehen, als Graph oder für eine einzelne Datei, Details und Änderungen eines Commits, Revert und Cherry-pick |
| Branches | anlegen, wechseln, umbenennen, löschen, einen Server-Branch auschecken, zusammenführen, Rebase fortsetzen oder abbrechen, zwei Branches vergleichen, Standard-Branch festlegen |
| Server | Remotes hinzufügen, umbenennen, Adresse ändern, Fetch und Pull (Merge, Rebase oder nur Fast-Forward), Push in allen Varianten bis `--force-with-lease`, Testlauf ohne Senden, Prüfen vor dem Push, Push-Verlauf |
| Tags | leichte und annotierte Tags anlegen, anzeigen, hoch- und herunterladen. Die Seite schlägt die nächste Versionsnummer vor. |
| Konflikte | lokale Fassung (blau) und die vom Server (orange) nebeneinander. Setz den Cursor in einen Konfliktbereich und wähl, welche Seite gilt, oder bearbeite die Datei von Hand. Danach den Merge abschließen. |
| GitHub | über die GitHub-CLI `gh`: Repositories anlegen und den aktuellen Ordner veröffentlichen, Dateien im Repository ansehen und ändern, Collaborators und Rechte, Pull Requests mit Reviews, Issues mit Labels, Zuweisung und Meilensteinen, Actions und Releases |

> **Für den Reiter GitHub** muss `gh` installiert sein (`sudo apt install gh`) und einmal im Terminal mit `gh auth login` angemeldet werden. Auf Wunsch zeigt die Seite nach einem Push die letzten Läufe von GitHub Actions.

## Typische Meldungen

| Meldung | Was zu tun ist |
| ------- | -------------- |
| Branch ist noch nicht mit dem Server verknüpft | „Push mit Upstream“ im Reiter Server benutzen |
| Es gibt nichts zu committen | erst Dateien ändern oder „Alle hinzufügen“ |
| Lokale Änderungen stehen im Weg | erst committen oder im Reiter „Änderungen“ per Stash zurückstellen |
| Repository oder Remote nicht gefunden | Adresse und Zugriffsrechte im Reiter „Server“ prüfen |
| Keine Verbindung zum Server | Internetverbindung prüfen |

> **Hinweis:** Zugangsdaten verwalten Git und `gh` selbst, über SSH-Schlüssel oder eine gespeicherte Anmeldung. Nolphin speichert keine Passwörter.

---

[Zurück zur README](../../README.md)
