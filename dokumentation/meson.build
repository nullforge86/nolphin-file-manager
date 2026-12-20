
# Handbuchseiten und Schnittstellenbeschreibung stammen aus Nemo (englisch)
install_man(
  'nemo/nolphin.1',
  'nemo/nolphin-desktop.1',
  'nemo/nolphin-connect-server.1',
)

if gtkdoc_enabled
  subdir('nemo/reference')
endif

# Eingebaute Hilfe (F1): das Benutzerhandbuch als Markdown und die Bilder, die es zeigt.
# Unter help/ liegen beide Ordner so wie im Projekt, damit die relativen Bildpfade stimmen.
helpDir = join_paths(nolphinDataPath, 'help')
install_subdir('benutzerhandbuch', install_dir: join_paths(helpDir, 'dokumentation'))
install_subdir(join_paths('..', 'ressourcen', 'bilder'), install_dir: join_paths(helpDir, 'ressourcen'))

# Handy-App (APK): wird nur mitinstalliert, wenn sie vorher im Projekt nolphin-handy (Nachbarordner) gebaut wurde.
# Nolphin bietet sie der App im Handy-Austausch als Aktualisierung an; ohne APK gibt es keine Aktualisierung über Nolphin.
phoneApk = join_paths(meson.project_source_root(), '..', 'nolphin-handy', 'build', 'nolphin-handy.apk')
if run_command('test', '-f', phoneApk, check: false).returncode() == 0
  install_data(phoneApk, install_dir: join_paths(nolphinDataPath, 'phone'))
endif
