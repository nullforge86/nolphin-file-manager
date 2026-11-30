#### Skripte

Liegt der aktuelle Ordner auf deinem Rechner, bekommt ein Skript die Namen der ausgewählten Dateien als Argumente. In einem entfernten Ordner, etwa bei Web- oder FTP-Inhalten, bekommt es keine Argumente.

In beiden Fällen setzt Nolphin diese Umgebungsvariablen, die das Skript auswerten kann:

| Variable | Inhalt |
| -------- | ------ |
| `NOLPHIN_SCRIPT_SELECTED_FILE_PATHS` | Pfade der ausgewählten Dateien, eine pro Zeile (nur bei lokalen Ordnern) |
| `NOLPHIN_SCRIPT_SELECTED_URIS` | URIs der ausgewählten Dateien, eine pro Zeile |
| `NOLPHIN_SCRIPT_CURRENT_URI` | URI des aktuellen Ordners |
| `NOLPHIN_SCRIPT_WINDOW_GEOMETRY` | Position und Größe des aktuellen Fensters |
| `NOLPHIN_SCRIPT_NEXT_PANE_SELECTED_FILE_PATHS` | Pfade der ausgewählten Dateien im anderen Bereich der geteilten Ansicht, eine pro Zeile (nur bei lokalen Ordnern) |
| `NOLPHIN_SCRIPT_NEXT_PANE_SELECTED_URIS` | URIs der ausgewählten Dateien im anderen Bereich der geteilten Ansicht, eine pro Zeile |
| `NOLPHIN_SCRIPT_NEXT_PANE_CURRENT_URI` | URI des Ordners im anderen Bereich der geteilten Ansicht |
