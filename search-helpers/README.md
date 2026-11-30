### Such-Helfer

Die Inhaltssuche von Nolphin lässt sich um weitere Dateitypen erweitern. Dafür gibt es Such-Helfer: kleine Programme, die aus einer Datei Text herausziehen.

Ein Helfer muss nur eines können: den Text einer Datei auf die Standardausgabe schreiben. Wie Nolphin ihn aufruft, steht in einer Definitionsdatei.

##### Beispiel für eine Definitionsdatei

`text/plain` kann Nolphin schon von sich aus durchsuchen, das Beispiel zeigt nur den Aufbau:

```
[Nolphin Search Helper]
TryExec=cat
Exec=cat %s
MimeType=text/plain;
Priority=100
```

Die Gruppe `[Nolphin Search Helper]` ist Pflicht. Außerdem gilt:

- Der Dateiname muss auf `.nolphin_search_helper` enden.
- `TryExec` listet die Programme, die der Helfer braucht. Beim Laden prüft Nolphin, ob es sie gibt und ob sie ausführbar sind. Fällt die Prüfung durch, wird der Helfer übersprungen. Ein bloßer Programmname muss im Suchpfad liegen, ein absoluter Pfad geht ebenfalls.
- `Exec` ist die vollständige Befehlszeile, die den Text herauszieht. `%s` wird durch den Namen der gerade durchsuchten Datei ersetzt. Es gehen nur Pfade zu lokalen Dateien, keine URIs.
- `MimeType` ist eine Liste von MIME-Typen, für die der Helfer gilt, getrennt und abgeschlossen mit `;`, auch wenn es nur einer ist.
- `Priority` entscheidet, wenn mehrere Helfer denselben MIME-Typ können: Der höhere Wert gewinnt. Bei Gleichstand nimmt Nolphin den zuletzt geladenen, und die Reihenfolge beim Laden ist nicht festgelegt. Fehlt `Priority`, gilt 100.
- `TryExec`, `Exec` und `MimeType` sind Pflicht.

Die Definitionsdateien gehören nach `<datadir>/nolphin/search-helpers`. `<datadir>` ist dabei einer der Ordner aus `XDG_DATA_DIRS` oder der persönliche Datenordner, also `~/.local/share/nolphin/search-helpers`. Der persönliche Ordner wird **immer** zuletzt gelesen.

##### Fehlersuche

Wenn ein Helfer nicht greift, starte Nolphin mit eingeschalteter Fehlersuche:

```
NOLPHIN_DEBUG=Search nolphin --debug
```

Dann schreibt Nolphin zusätzliche Angaben zur Suche aus, unter anderem, welche Helfer geladen oder warum sie übersprungen wurden.
