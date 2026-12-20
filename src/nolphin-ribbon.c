/* nolphin-ribbon.c - Registerband statt voller Menüs
 *
 * Copyright (C) 2026 Kay Siebke
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * Idea taken from the ribbon of Lunivo Office: a few tabs instead of
 * long menus, tabs that only appear when they apply, a "☰ Menü" for
 * the rare commands, and buttons that are greyed out instead of
 * disappearing, so they can always be found in the same place.
 *
 * The ribbon owns no commands of its own. Every button names a
 * GtkAction of the window's GtkUIManager; the action is looked up by
 * name whenever the set of actions changes (the active view merges its
 * own actions), and its sensitivity, visibility and toggle state are
 * mirrored on the button.
 */

#include <config.h>

#include "nolphin-ribbon.h"

#include "nolphin-actions.h"
#include "nolphin-window.h"
#include "nolphin-window-private.h"
#include "nolphin-window-slot.h"
#include "nolphin-workspace-panel.h"

#include <libnolphin-private/nolphin-bookmark.h>
#include <libnolphin-private/nolphin-global-preferences.h>

#include <glib/gi18n.h>

/* ---- Inhalt der Reiter ----
 *
 * Grouped like the ribbon of Lunivo Office, so the band does not swell:
 * a section stands in the band as one button. Clicking it shows the
 * section's commands in the same place, with "‹ Zurück" and the
 * section's name in front; the band stays one row high. Tabs with only
 * a few commands show them directly. */

typedef enum {
	ITEM_BUTTON,	/* activates the action */
	ITEM_TOGGLE,	/* mirrors a GtkToggleAction (or radio action) */
	ITEM_MENU	/* a drop-down of further actions */
} ItemKind;

typedef struct {
	const char *action;	/* NULL: separator */
	const char *label;
} RibbonMenuEntry;

typedef struct {
	const char *action;	/* ITEM_MENU: NULL */
	const char *label;
	const char *icons;	/* alternatives, separated by '|' */
	ItemKind kind;
	const RibbonMenuEntry *menu;
} RibbonItem;

typedef struct {
	const char *label;
	const char *icons;		/* NULL: the items stand directly in the band */
	const RibbonItem *items;
} RibbonGroup;

typedef enum {
	CONTEXT_NONE,
	CONTEXT_ACTION_VISIBLE,	/* the tab shows while @context's action is visible */
	CONTEXT_GIT_REPOSITORY	/* the tab shows inside a git repository */
} RibbonContext;

typedef struct {
	const char *name;
	const char *label;
	const RibbonGroup *groups;
	RibbonContext context;
	const char *context_action;
} RibbonTab;

#define CMD(action, label, icons)	{ action, label, icons, ITEM_BUTTON, NULL }
#define TOGGLE(action, label, icons)	{ action, label, icons, ITEM_TOGGLE, NULL }
#define MENU(label, icons, menu)	{ NULL, label, icons, ITEM_MENU, menu }
#define END_ITEMS			{ NULL, NULL, NULL, 0, NULL }
#define SECTION(label, icons, items)	{ label, icons, items }
#define DIRECT(items)			{ "", NULL, items }
#define END_GROUPS			{ NULL, NULL, NULL }

/* Start */

static const RibbonItem clipboard_items[] = {
	CMD (NOLPHIN_ACTION_PASTE, N_("Einfügen"), "edit-paste-symbolic"),
	CMD (NOLPHIN_ACTION_CUT, N_("Ausschneiden"), "edit-cut-symbolic"),
	CMD (NOLPHIN_ACTION_COPY, N_("Kopieren"), "edit-copy-symbolic"),
	CMD ("CopyPath", N_("Pfad kopieren"), "insert-link-symbolic"),
	CMD ("Show Clipboard", N_("Zwischenablage zeigen"), "view-reveal-symbolic"),
	END_ITEMS
};

static const RibbonItem organize_items[] = {
	CMD (NOLPHIN_ACTION_BROWSE_MOVE_TO, N_("Verschieben nach"), "go-jump-symbolic"),
	CMD (NOLPHIN_ACTION_BROWSE_COPY_TO, N_("Kopieren nach"), "folder-symbolic"),
	CMD (NOLPHIN_ACTION_RENAME, N_("Umbenennen"), "document-edit-symbolic"),
	CMD (NOLPHIN_ACTION_DUPLICATE, N_("Duplizieren"), "edit-copy-symbolic"),
	CMD (NOLPHIN_ACTION_TRASH, N_("Löschen"), "user-trash-symbolic"),
	END_ITEMS
};

static const RibbonItem new_items[] = {
	CMD (NOLPHIN_ACTION_NEW_FOLDER, N_("Ordner"), "folder-new-symbolic"),
	CMD (NOLPHIN_ACTION_NEW_EMPTY_DOCUMENT, N_("Leeres Dokument"), "document-new-symbolic"),
	CMD (NOLPHIN_ACTION_CREATE_LINK, N_("Verknüpfung"), "insert-link-symbolic"),
	END_ITEMS
};

static const RibbonItem open_items[] = {
	CMD (NOLPHIN_ACTION_OPEN, N_("Öffnen"), "document-open-symbolic"),
	CMD (NOLPHIN_ACTION_OTHER_APPLICATION1, N_("Öffnen mit"), "system-run-symbolic"),
	CMD (NOLPHIN_ACTION_PROPERTIES, N_("Eigenschaften"), "document-properties-symbolic"),
	END_ITEMS
};

static const RibbonItem select_items[] = {
	CMD (NOLPHIN_ACTION_SELECT_ALL, N_("Alles"), "edit-select-all-symbolic"),
	CMD (NOLPHIN_ACTION_INVERT_SELECTION, N_("Umkehren"), "object-select-symbolic"),
	CMD (NOLPHIN_ACTION_SELECT_PATTERN, N_("Nach Muster"), "edit-find-symbolic"),
	END_ITEMS
};

static const RibbonGroup start_groups[] = {
	SECTION (N_("Zwischenablage"), "edit-paste-symbolic", clipboard_items),
	SECTION (N_("Organisieren"), "go-jump-symbolic", organize_items),
	SECTION (N_("Neu"), "folder-new-symbolic", new_items),
	SECTION (N_("Öffnen"), "document-open-symbolic", open_items),
	SECTION (N_("Auswählen"), "edit-select-all-symbolic", select_items),
	END_GROUPS
};

/* Teilen: few commands, they stand directly in the band */

static const RibbonItem share_items[] = {
	CMD (NOLPHIN_ACTION_PHONE_SEND, N_("An Handy"), "send-to-symbolic"),
	CMD ("Phone Exchange", N_("Handy-Austausch"), "phone-symbolic"),
	CMD (NOLPHIN_ACTION_COMPRESS, N_("Komprimieren"), "package-x-generic-symbolic"),
	CMD ("Connect to Server", N_("Mit Server verbinden"), "network-server-symbolic"),
	CMD ("Go to Network", N_("Netzwerk"), "network-workgroup-symbolic"),
	END_ITEMS
};

static const RibbonGroup share_groups[] = {
	DIRECT (share_items),
	END_GROUPS
};

/* Ansicht */

static const RibbonItem panes_items[] = {
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDE_SIDEBAR, N_("Seitenleiste"), "view-list-bullet-symbolic"),
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDE_PREVIEW, N_("Arbeitsbereich"), "view-dual-symbolic"),
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDE_EXTRA_PANE, N_("Zwei Bereiche"), "view-continuous-symbolic|view-dual-symbolic"),
	END_ITEMS
};

static const RibbonItem layout_items[] = {
	TOGGLE (NOLPHIN_ACTION_ICON_VIEW, N_("Symbole"), "view-grid-symbolic"),
	TOGGLE (NOLPHIN_ACTION_LIST_VIEW, N_("Liste"), "view-list-symbolic"),
	TOGGLE (NOLPHIN_ACTION_COMPACT_VIEW, N_("Kompakt"), "view-compact-symbolic|view-list-symbolic"),
	TOGGLE (NOLPHIN_ACTION_GALLERY_VIEW, N_("Galerie"), "view-paged-symbolic|image-x-generic-symbolic"),
	END_ITEMS
};

static const RibbonMenuEntry sort_menu[] = {
	{ "Sort by Name", N_("Nach Name") },
	{ "Sort by Size", N_("Nach Größe") },
	{ "Sort by Type", N_("Nach Typ") },
	{ "Sort by Modification Date", N_("Nach Änderungsdatum") },
	{ NULL, NULL },
	{ NOLPHIN_ACTION_REVERSED_ORDER, N_("Umgekehrte Reihenfolge") },
	{ NULL, "" }
};

static const RibbonMenuEntry group_menu[] = {
	{ "Group By None", N_("Keine Gruppierung") },
	{ NULL, NULL },
	{ "Group By Modification Date", N_("Nach Änderungsdatum") },
	{ "Group By Name", N_("Nach Anfangsbuchstabe") },
	{ "Group By Size", N_("Nach Größe") },
	{ "Group By Type", N_("Nach Typ") },
	{ NULL, NULL },
	{ "Collapse All Groups", N_("Alle Gruppen einklappen") },
	{ "Expand All Groups", N_("Alle Gruppen ausklappen") },
	{ NULL, "" }
};

static const RibbonItem arrange_items[] = {
	MENU (N_("Sortieren"), "view-sort-ascending-symbolic", sort_menu),
	MENU (N_("Gruppieren"), "view-list-bullet-symbolic", group_menu),
	END_ITEMS
};

static const RibbonItem zoom_items[] = {
	CMD (NOLPHIN_ACTION_ZOOM_IN, N_("Größer"), "zoom-in-symbolic"),
	CMD (NOLPHIN_ACTION_ZOOM_OUT, N_("Kleiner"), "zoom-out-symbolic"),
	CMD (NOLPHIN_ACTION_ZOOM_NORMAL, N_("Normal"), "zoom-original-symbolic"),
	END_ITEMS
};

static const RibbonItem show_items[] = {
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDDEN_FILES, N_("Versteckte Dateien"), "view-reveal-symbolic"),
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDE_STATUSBAR, N_("Statusleiste"), "format-justify-left-symbolic"),
	TOGGLE (NOLPHIN_ACTION_SHOW_HIDE_MENUBAR, N_("Menüleiste"), "open-menu-symbolic"),
	END_ITEMS
};

static const RibbonGroup view_groups[] = {
	SECTION (N_("Bereiche"), "view-dual-symbolic", panes_items),
	SECTION (N_("Layout"), "view-grid-symbolic", layout_items),
	DIRECT (arrange_items),
	SECTION (N_("Größe"), "zoom-in-symbolic", zoom_items),
	SECTION (N_("Anzeigen"), "view-reveal-symbolic", show_items),
	END_GROUPS
};

/* Werkzeuge */

static const RibbonItem project_items[] = {
	CMD (NOLPHIN_ACTION_GIT_STATUS, N_("Git"), "git-symbolic|emblem-shared-symbolic"),
	CMD (NOLPHIN_ACTION_GID_ADD_PROJECT, N_("Als GID-Projekt"), "list-add-symbolic"),
	END_ITEMS
};

static const RibbonItem folder_tool_items[] = {
	CMD ("Tool Duplicates", N_("Duplikate"), "edit-copy-symbolic"),
	CMD ("Version Show", N_("Versionen"), "document-open-recent-symbolic"),
	CMD ("Tool Sync", N_("Abgleichen"), "emblem-synchronizing-symbolic"),
	CMD ("Tool Rules", N_("Regeln"), "preferences-system-symbolic"),
	END_ITEMS
};

static const RibbonItem many_files_items[] = {
	CMD (NOLPHIN_ACTION_BATCH_RENAME, N_("Massenumbenennung"), "document-edit-symbolic"),
	CMD ("Tool Batch", N_("Stapelverarbeitung"), "system-run-symbolic"),
	END_ITEMS
};

/* Das Terminal steht direkt im Band: ein Klick öffnet es im aktuellen
 * (oder gewählten) Ordner, ohne erst einen Abschnitt aufzuklappen. */
static const RibbonItem terminal_items[] = {
	CMD (NOLPHIN_ACTION_OPEN_IN_TERMINAL, N_("Terminal"), "utilities-terminal-symbolic"),
	END_ITEMS
};

static const RibbonItem system_items[] = {
	CMD (NOLPHIN_ACTION_OPEN_AS_ROOT, N_("Als Verwalter"), "dialog-password-symbolic"),
	CMD ("Build Deb Package", N_("DEB bauen"), "package-x-generic-symbolic"),
	CMD ("Diag Logs", N_("Diagnose"), "dialog-information-symbolic"),
	END_ITEMS
};

static const RibbonGroup tools_groups[] = {
	SECTION (N_("Projekte"), "git-symbolic|emblem-shared-symbolic", project_items),
	SECTION (N_("Ordner"), "folder-symbolic", folder_tool_items),
	SECTION (N_("Mehrere Dateien"), "document-edit-symbolic", many_files_items),
	DIRECT (terminal_items),
	SECTION (N_("System"), "emblem-system-symbolic|preferences-system-symbolic", system_items),
	END_GROUPS
};

/* Kontext: Archiv */

static const RibbonItem archive_items[] = {
	CMD (NOLPHIN_ACTION_EXTRACT_HERE, N_("Hier entpacken"), "extract-archive-symbolic|document-save-symbolic"),
	CMD ("ExtractTo", N_("Entpacken nach"), "folder-download-symbolic"),
	CMD ("ArchiveManage", N_("Inhalt ansehen"), "edit-find-symbolic"),
	CMD (NOLPHIN_ACTION_TEST_ARCHIVE, N_("Testen"), "emblem-ok-symbolic"),
	CMD (NOLPHIN_ACTION_CHECKSUM, N_("Prüfsumme"), "security-high-symbolic"),
	END_ITEMS
};

static const RibbonGroup archive_groups[] = {
	DIRECT (archive_items),
	END_GROUPS
};

/* Kontext: Git */

static const RibbonItem git_items[] = {
	CMD (NOLPHIN_ACTION_GIT_STATUS, N_("Status"), "git-symbolic|dialog-information-symbolic"),
	CMD (NOLPHIN_ACTION_GIT_DIFF, N_("Änderungen"), "edit-find-replace-symbolic"),
	CMD (NOLPHIN_ACTION_GIT_COMMIT, N_("Commit"), "document-save-symbolic"),
	CMD (NOLPHIN_ACTION_GIT_LOG, N_("Verlauf"), "document-open-recent-symbolic"),
	CMD (NOLPHIN_ACTION_GIT_PULL, N_("Holen"), "go-down-symbolic"),
	CMD (NOLPHIN_ACTION_GIT_PUSH, N_("Hochladen"), "go-up-symbolic"),
	END_ITEMS
};

static const RibbonGroup git_groups[] = {
	DIRECT (git_items),
	END_GROUPS
};

static const RibbonTab ribbon_tabs[] = {
	{ "start", N_("Start"), start_groups, CONTEXT_NONE, NULL },
	{ "share", N_("Teilen"), share_groups, CONTEXT_NONE, NULL },
	{ "view", N_("Ansicht"), view_groups, CONTEXT_NONE, NULL },
	{ "tools", N_("Werkzeuge"), tools_groups, CONTEXT_NONE, NULL },
	{ "archive", N_("Archiv"), archive_groups, CONTEXT_ACTION_VISIBLE, NOLPHIN_ACTION_EXTRACT_HERE },
	{ "git", N_("Git"), git_groups, CONTEXT_GIT_REPOSITORY, NULL },
};

/* ☰ Menü: what is needed rarely */
static const RibbonMenuEntry main_menu_entries[] = {
	{ "New Window", N_("Neues Fenster") },
	{ "New Tab", N_("Neuer Reiter") },
	{ "Connect to Server", N_("Mit Server verbinden …") },
	{ "Workspace Manage", N_("Arbeitsbereiche …") },
	{ "Edit Bookmarks", N_("Lesezeichen bearbeiten …") },
	{ NULL, NULL },
	{ "Preferences", N_("Einstellungen") },
	{ "NolphinHelp", N_("Hilfe") },
	{ "NolphinShortcuts", N_("Tastenkürzel") },
	{ "About Nolphin", N_("Über Nolphin") },
	{ NULL, NULL },
	{ "Close", N_("Fenster schließen") },
	{ NULL, "" }
};

#define MENU_END(entry) ((entry)->action == NULL && (entry)->label != NULL && (entry)->label[0] == '\0')

/* ---- Objekt ---- */

typedef struct {
	NolphinRibbon *ribbon;
	GtkWidget *button;
	char *action_name;
	ItemKind kind;
	GtkAction *action;	/* weak */
	gulong notify_id;
	gulong toggled_id;
} ItemBinding;

typedef struct {
	NolphinRibbon *ribbon;
	const RibbonTab *tab;
	GtkWidget *button;
	GtkWidget *page;
	GtkAction *action;	/* weak, for CONTEXT_ACTION_VISIBLE */
	gulong notify_id;
} TabBinding;

struct _NolphinRibbon {
	GtkBox parent_instance;

	NolphinWindow *window;
	GtkUIManager *ui_manager;

	GtkWidget *tab_row;
	GtkWidget *strip;	/* weak */
	GtkWidget *revealer;
	GtkWidget *stack;
	GtkWidget *collapse_button;
	GtkWidget *menu_button;
	GtkWidget *recent_box;

	GPtrArray *items;	/* ItemBinding */
	GPtrArray *tabs;	/* TabBinding */

	gboolean syncing;
	guint rebind_idle_id;
	gboolean in_git_repository;
};

G_DEFINE_TYPE (NolphinRibbon, nolphin_ribbon, GTK_TYPE_BOX)

static void sync_item (ItemBinding *binding);
static void sync_tabs (NolphinRibbon *ribbon);

static GtkAction *
find_action (NolphinRibbon *ribbon, const char *name)
{
	GList *l;

	if (ribbon->ui_manager == NULL || name == NULL) {
		return NULL;
	}

	for (l = gtk_ui_manager_get_action_groups (ribbon->ui_manager); l != NULL; l = l->next) {
		GtkAction *action = gtk_action_group_get_action (l->data, name);

		if (action != NULL) {
			return action;
		}
	}

	return NULL;
}

static gboolean
action_applies (GtkAction *action)
{
	return action != NULL && gtk_action_is_sensitive (action) && gtk_action_is_visible (action);
}

static GtkWidget *
image_for_icons (const char *icons, GtkIconSize size)
{
	GtkIconTheme *theme;
	char **names;
	char *chosen;
	GtkWidget *image;
	int width, height, i;

	/* Icons are looked up in the user's icon theme by name. Like the
	 * rest of Nolphin and Nemo, the xsi- name of Mint's XApp symbol set
	 * comes first (an icon theme can replace it), the plain
	 * freedesktop name is the fallback. The size is GTK's toolbar size,
	 * forced so that icons of mixed sizes line up. */
	theme = gtk_icon_theme_get_default ();
	names = g_strsplit (icons, "|", -1);
	chosen = NULL;
	for (i = 0; names[i] != NULL && chosen == NULL; i++) {
		char *xsi = g_strconcat ("xsi-", names[i], NULL);

		if (gtk_icon_theme_has_icon (theme, xsi)) {
			chosen = xsi;
		} else {
			g_free (xsi);
			if (gtk_icon_theme_has_icon (theme, names[i])) {
				chosen = g_strdup (names[i]);
			}
		}
	}
	image = gtk_image_new_from_icon_name (chosen != NULL ? chosen : names[0], size);
	if (gtk_icon_size_lookup (size, &width, &height)) {
		gtk_image_set_pixel_size (GTK_IMAGE (image), MAX (width, height));
	}
	g_free (chosen);
	g_strfreev (names);

	return image;
}

/* ---- Knöpfe an Aktionen binden ---- */

static void
on_action_notify (GObject *object, GParamSpec *pspec, ItemBinding *binding)
{
	sync_item (binding);
}

static void
on_action_toggled (GtkToggleAction *action, ItemBinding *binding)
{
	sync_item (binding);
}

static void
unbind_item (ItemBinding *binding)
{
	if (binding->action != NULL) {
		if (binding->notify_id != 0) {
			g_signal_handler_disconnect (binding->action, binding->notify_id);
		}
		if (binding->toggled_id != 0) {
			g_signal_handler_disconnect (binding->action, binding->toggled_id);
		}
		g_object_remove_weak_pointer (G_OBJECT (binding->action), (gpointer *) &binding->action);
	}
	binding->action = NULL;
	binding->notify_id = 0;
	binding->toggled_id = 0;
}

static void
bind_item (ItemBinding *binding)
{
	GtkAction *action;

	action = find_action (binding->ribbon, binding->action_name);
	if (action != binding->action) {
		unbind_item (binding);
		if (action != NULL) {
			binding->action = action;
			g_object_add_weak_pointer (G_OBJECT (action), (gpointer *) &binding->action);
			binding->notify_id = g_signal_connect (action, "notify",
							       G_CALLBACK (on_action_notify), binding);
			if (GTK_IS_TOGGLE_ACTION (action)) {
				binding->toggled_id = g_signal_connect (action, "toggled",
									G_CALLBACK (on_action_toggled), binding);
			}
		}
	}

	sync_item (binding);
}

static void
sync_item (ItemBinding *binding)
{
	GtkAction *action;
	const char *tooltip;

	action = binding->action;

	if (binding->kind == ITEM_MENU) {
		return;
	}

	/* greyed out, never hidden: a button is found where it always is */
	gtk_widget_set_sensitive (binding->button, action_applies (action));

	tooltip = action != NULL ? gtk_action_get_tooltip (action) : NULL;
	if (tooltip != NULL && tooltip[0] != '\0' &&
	    g_object_get_data (G_OBJECT (binding->button), "strip-entry") == NULL) {
		gtk_widget_set_tooltip_text (binding->button, tooltip);
	}

	if (binding->kind == ITEM_TOGGLE) {
		gboolean active;

		active = action != NULL && GTK_IS_TOGGLE_ACTION (action) &&
			 gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action));
		binding->ribbon->syncing = TRUE;
		gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (binding->button), active);
		binding->ribbon->syncing = FALSE;
	}
}

static void
on_item_clicked (GtkButton *button, ItemBinding *binding)
{
	GtkAction *action;

	if (binding->ribbon->syncing) {
		return;
	}

	action = find_action (binding->ribbon, binding->action_name);
	if (action == NULL) {
		return;
	}

	if (binding->kind == ITEM_TOGGLE && GTK_IS_TOGGLE_ACTION (action)) {
		gboolean wanted = gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (button));

		/* a radio action cannot be switched off by clicking it again */
		if (GTK_IS_RADIO_ACTION (action) && !wanted) {
			sync_item (binding);
			return;
		}
		if (gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action)) != wanted) {
			gtk_action_activate (action);
		}
		sync_item (binding);
		return;
	}

	gtk_action_activate (action);
}

/* ---- Aufklappmenüs (Sortieren, Gruppieren) ---- */

static void
on_menu_entry_activate (GtkMenuItem *item, NolphinRibbon *ribbon)
{
	GtkAction *action;

	if (ribbon->syncing) {
		return;
	}

	action = find_action (ribbon, g_object_get_data (G_OBJECT (item), "action-name"));
	if (action == NULL) {
		return;
	}

	if (GTK_IS_TOGGLE_ACTION (action) &&
	    gtk_check_menu_item_get_active (GTK_CHECK_MENU_ITEM (item)) ==
	    gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action))) {
		return;
	}

	gtk_action_activate (action);
}

static void
on_menu_show (GtkWidget *menu, NolphinRibbon *ribbon)
{
	GList *children, *l;

	ribbon->syncing = TRUE;
	children = gtk_container_get_children (GTK_CONTAINER (menu));
	for (l = children; l != NULL; l = l->next) {
		const char *name;
		GtkAction *action;

		name = g_object_get_data (G_OBJECT (l->data), "action-name");
		if (name == NULL) {
			continue;
		}

		action = find_action (ribbon, name);
		gtk_widget_set_sensitive (l->data, action_applies (action));
		if (GTK_IS_CHECK_MENU_ITEM (l->data)) {
			gtk_check_menu_item_set_active (GTK_CHECK_MENU_ITEM (l->data),
							action != NULL && GTK_IS_TOGGLE_ACTION (action) &&
							gtk_toggle_action_get_active (GTK_TOGGLE_ACTION (action)));
		}
	}
	g_list_free (children);
	ribbon->syncing = FALSE;
}

static GtkWidget *
build_drop_down_menu (NolphinRibbon *ribbon, const RibbonMenuEntry *entries)
{
	GtkWidget *menu;
	const RibbonMenuEntry *entry;

	menu = gtk_menu_new ();
	for (entry = entries; !MENU_END (entry); entry++) {
		GtkWidget *item;

		if (entry->action == NULL) {
			item = gtk_separator_menu_item_new ();
		} else {
			if (g_str_has_suffix (entry->action, "All Groups")) {
				/* plain commands */
				item = gtk_menu_item_new_with_label (_(entry->label));
			} else {
				/* group and sort choices are radio actions,
				 * "Umgekehrte Reihenfolge" is a toggle */
				item = gtk_check_menu_item_new_with_label (_(entry->label));
				gtk_check_menu_item_set_draw_as_radio (GTK_CHECK_MENU_ITEM (item),
								       g_str_has_prefix (entry->action, "Group By") ||
								       g_str_has_prefix (entry->action, "Sort by"));
			}
			g_object_set_data_full (G_OBJECT (item), "action-name",
						g_strdup (entry->action), g_free);
			g_signal_connect (item, "activate", G_CALLBACK (on_menu_entry_activate), ribbon);
		}
		gtk_widget_show (item);
		gtk_menu_shell_append (GTK_MENU_SHELL (menu), item);
	}
	g_signal_connect (menu, "show", G_CALLBACK (on_menu_show), ribbon);

	return menu;
}

/* ---- Reiterinhalt aufbauen ---- */

static GtkWidget *
big_button_content (const char *icons, const char *text, gboolean drop_down)
{
	GtkWidget *box, *label_box;

	/* icon over text */
	box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
	gtk_box_pack_start (GTK_BOX (box), image_for_icons (icons, GTK_ICON_SIZE_LARGE_TOOLBAR), FALSE, FALSE, 0);
	label_box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
	gtk_widget_set_halign (label_box, GTK_ALIGN_CENTER);
	gtk_box_pack_start (GTK_BOX (label_box), gtk_label_new (text), FALSE, FALSE, 0);
	if (drop_down) {
		gtk_box_pack_start (GTK_BOX (label_box),
				    gtk_image_new_from_icon_name ("pan-down-symbolic", GTK_ICON_SIZE_MENU),
				    FALSE, FALSE, 0);
	}
	gtk_box_pack_start (GTK_BOX (box), label_box, FALSE, FALSE, 0);

	return box;
}

static GtkWidget *
build_item (NolphinRibbon *ribbon, const RibbonItem *item)
{
	GtkWidget *button;
	ItemBinding *binding;

	switch (item->kind) {
	case ITEM_TOGGLE:
		button = gtk_toggle_button_new ();
		break;
	case ITEM_MENU:
		button = gtk_menu_button_new ();
		gtk_menu_button_set_popup (GTK_MENU_BUTTON (button),
					   build_drop_down_menu (ribbon, item->menu));
		break;
	case ITEM_BUTTON:
	default:
		button = gtk_button_new ();
		break;
	}

	gtk_button_set_relief (GTK_BUTTON (button), GTK_RELIEF_NONE);
	gtk_widget_set_focus_on_click (button, FALSE);
	gtk_style_context_add_class (gtk_widget_get_style_context (button), "nolphin-ribbon-item");
	gtk_container_add (GTK_CONTAINER (button),
			   big_button_content (item->icons, _(item->label), item->kind == ITEM_MENU));
	gtk_widget_set_size_request (button, 72, -1);
	/* the action's own tooltip replaces this once it is bound */
	gtk_widget_set_tooltip_text (button, _(item->label));

	binding = g_new0 (ItemBinding, 1);
	binding->ribbon = ribbon;
	binding->button = button;
	binding->kind = item->kind;
	binding->action_name = g_strdup (item->action);
	g_ptr_array_add (ribbon->items, binding);

	if (item->kind != ITEM_MENU) {
		g_signal_connect (button, "clicked", G_CALLBACK (on_item_clicked), binding);
	}

	return button;
}

static void
on_section_clicked (GtkButton *button, GtkWidget *section)
{
	GtkStack *page = GTK_STACK (gtk_widget_get_parent (section));

	gtk_stack_set_visible_child (page, section);
}

static void
on_back_clicked (GtkButton *button, GtkStack *page)
{
	gtk_stack_set_visible_child_name (page, "overview");
}

/* A section opened: "‹ Zurück" and its name in front, then its
 * commands, all in the same row the section's button stood in. */
static GtkWidget *
build_section (NolphinRibbon *ribbon, GtkWidget *page, const RibbonGroup *group)
{
	GtkWidget *section, *head, *back, *back_box, *title;
	PangoAttrList *bold;
	const RibbonItem *item;

	section = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);

	head = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
	gtk_widget_set_valign (head, GTK_ALIGN_CENTER);
	gtk_widget_set_margin_end (head, 6);

	back = gtk_button_new ();
	gtk_button_set_relief (GTK_BUTTON (back), GTK_RELIEF_NONE);
	gtk_widget_set_focus_on_click (back, FALSE);
	gtk_widget_set_halign (back, GTK_ALIGN_START);
	back_box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
	gtk_box_pack_start (GTK_BOX (back_box),
			    gtk_image_new_from_icon_name ("go-previous-symbolic", GTK_ICON_SIZE_MENU),
			    FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (back_box), gtk_label_new (_("Zurück")), FALSE, FALSE, 0);
	gtk_container_add (GTK_CONTAINER (back), back_box);
	gtk_widget_set_tooltip_text (back, _("Zurück zu den Abschnitten dieses Reiters"));
	gtk_style_context_add_class (gtk_widget_get_style_context (back), "nolphin-ribbon-back");
	g_signal_connect (back, "clicked", G_CALLBACK (on_back_clicked), page);
	gtk_box_pack_start (GTK_BOX (head), back, FALSE, FALSE, 0);

	title = gtk_label_new (_(group->label));
	bold = pango_attr_list_new ();
	pango_attr_list_insert (bold, pango_attr_weight_new (PANGO_WEIGHT_BOLD));
	gtk_label_set_attributes (GTK_LABEL (title), bold);
	pango_attr_list_unref (bold);
	gtk_label_set_xalign (GTK_LABEL (title), 0.0);
	gtk_widget_set_margin_start (title, 8);
	gtk_box_pack_start (GTK_BOX (head), title, FALSE, FALSE, 0);

	gtk_box_pack_start (GTK_BOX (section), head, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (section), gtk_separator_new (GTK_ORIENTATION_VERTICAL), FALSE, FALSE, 4);

	for (item = group->items; item->label != NULL; item++) {
		gtk_box_pack_start (GTK_BOX (section), build_item (ribbon, item), FALSE, FALSE, 0);
	}

	return section;
}

/* A tab's band: a stack whose "overview" holds one button per section
 * (or the commands themselves), and one child per opened section. */
static GtkWidget *
build_page (NolphinRibbon *ribbon, const RibbonTab *tab)
{
	GtkWidget *page, *overview;
	const RibbonGroup *group;

	page = gtk_stack_new ();
	gtk_stack_set_transition_type (GTK_STACK (page), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
	gtk_stack_set_transition_duration (GTK_STACK (page), 100);
	gtk_stack_set_homogeneous (GTK_STACK (page), FALSE);
	gtk_stack_set_vhomogeneous (GTK_STACK (page), TRUE);
	gtk_widget_set_margin_start (page, 6);
	gtk_widget_set_margin_top (page, 3);
	gtk_widget_set_margin_bottom (page, 3);

	overview = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
	gtk_stack_add_named (GTK_STACK (page), overview, "overview");

	for (group = tab->groups; group->label != NULL; group++) {
		if (group->icons == NULL) {
			const RibbonItem *item;

			for (item = group->items; item->label != NULL; item++) {
				gtk_box_pack_start (GTK_BOX (overview), build_item (ribbon, item), FALSE, FALSE, 0);
			}
		} else {
			GtkWidget *section, *button;

			section = build_section (ribbon, page, group);
			gtk_stack_add_named (GTK_STACK (page), section, group->label);

			button = gtk_button_new ();
			gtk_button_set_relief (GTK_BUTTON (button), GTK_RELIEF_NONE);
			gtk_widget_set_focus_on_click (button, FALSE);
			gtk_style_context_add_class (gtk_widget_get_style_context (button), "nolphin-ribbon-item");
			gtk_container_add (GTK_CONTAINER (button),
					   big_button_content (group->icons, _(group->label), FALSE));
			gtk_widget_set_size_request (button, 72, -1);
			{
				char *tip = g_strdup_printf (_("Abschnitt „%s“ öffnen"), _(group->label));
				gtk_widget_set_tooltip_text (button, tip);
				g_free (tip);
			}
			g_signal_connect (button, "clicked", G_CALLBACK (on_section_clicked), section);
			gtk_box_pack_start (GTK_BOX (overview), button, FALSE, FALSE, 0);
		}
	}

	gtk_widget_show_all (page);
	gtk_stack_set_visible_child (GTK_STACK (page), overview);

	return page;
}

/* ---- Reiter ---- */

static void
set_collapsed (NolphinRibbon *ribbon, gboolean collapsed)
{
	gtk_revealer_set_reveal_child (GTK_REVEALER (ribbon->revealer), !collapsed);
	gtk_image_set_from_icon_name (GTK_IMAGE (gtk_button_get_image (GTK_BUTTON (ribbon->collapse_button))),
				      collapsed ? "pan-down-symbolic" : "pan-up-symbolic",
				      GTK_ICON_SIZE_MENU);
	gtk_widget_set_tooltip_text (ribbon->collapse_button,
				     collapsed ? _("Band ausklappen (Doppelklick auf einen Reiter)")
					       : _("Band einklappen (Doppelklick auf einen Reiter)"));
	if (g_settings_get_boolean (nolphin_window_state, NOLPHIN_WINDOW_STATE_RIBBON_COLLAPSED) != collapsed) {
		g_settings_set_boolean (nolphin_window_state, NOLPHIN_WINDOW_STATE_RIBBON_COLLAPSED, collapsed);
	}
}

static gboolean
is_collapsed (NolphinRibbon *ribbon)
{
	return !gtk_revealer_get_reveal_child (GTK_REVEALER (ribbon->revealer));
}

static void
on_tab_toggled (GtkToggleButton *button, TabBinding *tab)
{
	if (tab->ribbon->syncing || !gtk_toggle_button_get_active (button)) {
		return;
	}

	gtk_stack_set_visible_child (GTK_STACK (tab->ribbon->stack), tab->page);
	if (is_collapsed (tab->ribbon)) {
		set_collapsed (tab->ribbon, FALSE);
	}
}

static gboolean
on_tab_button_press (GtkWidget *widget, GdkEventButton *event, TabBinding *tab)
{
	if (event->button == 1 && event->type == GDK_2BUTTON_PRESS) {
		set_collapsed (tab->ribbon, !is_collapsed (tab->ribbon));
		return GDK_EVENT_STOP;
	}

	/* a click on the tab that is already shown leads back to its
	 * sections, like "Zurück" */
	if (event->button == 1 && event->type == GDK_BUTTON_PRESS &&
	    gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (widget))) {
		gtk_stack_set_visible_child_name (GTK_STACK (tab->page), "overview");
	}

	return GDK_EVENT_PROPAGATE;
}

static void
on_collapse_clicked (GtkButton *button, NolphinRibbon *ribbon)
{
	set_collapsed (ribbon, !is_collapsed (ribbon));
}

static void
select_tab (NolphinRibbon *ribbon, TabBinding *tab)
{
	gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (tab->button), TRUE);
	gtk_stack_set_visible_child (GTK_STACK (ribbon->stack), tab->page);
}

static gboolean
tab_applies (NolphinRibbon *ribbon, TabBinding *tab)
{
	switch (tab->tab->context) {
	case CONTEXT_ACTION_VISIBLE:
		return tab->action != NULL && gtk_action_is_visible (tab->action);
	case CONTEXT_GIT_REPOSITORY:
		return ribbon->in_git_repository;
	case CONTEXT_NONE:
	default:
		return TRUE;
	}
}

static void
sync_tabs (NolphinRibbon *ribbon)
{
	guint i;

	for (i = 0; i < ribbon->tabs->len; i++) {
		TabBinding *tab = g_ptr_array_index (ribbon->tabs, i);
		gboolean applies = tab_applies (ribbon, tab);

		gtk_widget_set_visible (tab->button, applies);
		if (!applies && gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (tab->button))) {
			select_tab (ribbon, g_ptr_array_index (ribbon->tabs, 0));
		}
	}
}

static void
on_context_action_notify (GObject *object, GParamSpec *pspec, TabBinding *tab)
{
	if (g_strcmp0 (pspec->name, "visible") == 0) {
		sync_tabs (tab->ribbon);
	}
}

static void
bind_tab (TabBinding *tab)
{
	GtkAction *action;

	if (tab->tab->context != CONTEXT_ACTION_VISIBLE) {
		return;
	}

	action = find_action (tab->ribbon, tab->tab->context_action);
	if (action == tab->action) {
		return;
	}

	if (tab->action != NULL) {
		g_signal_handler_disconnect (tab->action, tab->notify_id);
		g_object_remove_weak_pointer (G_OBJECT (tab->action), (gpointer *) &tab->action);
	}
	tab->action = action;
	tab->notify_id = 0;
	if (action != NULL) {
		g_object_add_weak_pointer (G_OBJECT (action), (gpointer *) &tab->action);
		tab->notify_id = g_signal_connect (action, "notify",
						   G_CALLBACK (on_context_action_notify), tab);
	}
}

/* ---- Ort: liegt er in einem Git-Repository? ---- */

static gboolean
location_in_git_repository (GFile *location)
{
	GFile *dir;
	int depth;
	gboolean found;

	if (location == NULL || !g_file_is_native (location)) {
		return FALSE;
	}

	found = FALSE;
	dir = g_object_ref (location);
	for (depth = 0; dir != NULL && depth < 64 && !found; depth++) {
		GFile *git, *parent;
		char *path;

		git = g_file_get_child (dir, ".git");
		path = g_file_get_path (git);
		found = path != NULL && g_file_test (path, G_FILE_TEST_EXISTS);
		g_free (path);
		g_object_unref (git);

		parent = g_file_get_parent (dir);
		g_object_unref (dir);
		dir = parent;
	}
	g_clear_object (&dir);

	return found;
}

static void
update_location (NolphinRibbon *ribbon)
{
	NolphinWindowSlot *slot;
	GFile *location;

	slot = nolphin_window_get_active_slot (ribbon->window);
	location = slot != NULL ? nolphin_window_slot_get_location (slot) : NULL;
	ribbon->in_git_repository = location_in_git_repository (location);
	g_clear_object (&location);

	sync_tabs (ribbon);
}

/* ---- Neu binden, wenn sich die Aktionen ändern ---- */

static gboolean
rebind_all (gpointer data)
{
	NolphinRibbon *ribbon = data;
	guint i;

	ribbon->rebind_idle_id = 0;

	for (i = 0; i < ribbon->items->len; i++) {
		bind_item (g_ptr_array_index (ribbon->items, i));
	}
	for (i = 0; i < ribbon->tabs->len; i++) {
		bind_tab (g_ptr_array_index (ribbon->tabs, i));
	}
	update_location (ribbon);

	return G_SOURCE_REMOVE;
}

static void
schedule_rebind (NolphinRibbon *ribbon)
{
	if (ribbon->rebind_idle_id == 0) {
		ribbon->rebind_idle_id = g_idle_add (rebind_all, ribbon);
	}
}

static void
on_actions_changed (GtkUIManager *manager, NolphinRibbon *ribbon)
{
	schedule_rebind (ribbon);
}

static void
on_loading_uri (NolphinWindow *window, const char *uri, NolphinRibbon *ribbon)
{
	schedule_rebind (ribbon);
}

/* ---- ☰ Menü ---- */

static void
on_main_menu_entry_clicked (GtkButton *button, NolphinRibbon *ribbon)
{
	GtkAction *action;

	gtk_widget_hide (gtk_widget_get_ancestor (GTK_WIDGET (button), GTK_TYPE_POPOVER));

	action = find_action (ribbon, g_object_get_data (G_OBJECT (button), "action-name"));
	if (action != NULL) {
		gtk_action_activate (action);
	}
}

static void
on_recent_clicked (GtkButton *button, NolphinRibbon *ribbon)
{
	NolphinWindowSlot *slot;
	GFile *location;

	gtk_widget_hide (gtk_widget_get_ancestor (GTK_WIDGET (button), GTK_TYPE_POPOVER));

	location = g_object_get_data (G_OBJECT (button), "location");
	slot = nolphin_window_get_active_slot (ribbon->window);
	if (location != NULL && slot != NULL) {
		nolphin_window_slot_open_location (slot, location, 0);
	}
}

static GtkWidget *
flat_menu_button (const char *text)
{
	GtkWidget *button, *label;

	button = gtk_button_new ();
	label = gtk_label_new (text);
	gtk_label_set_xalign (GTK_LABEL (label), 0.0);
	gtk_label_set_ellipsize (GTK_LABEL (label), PANGO_ELLIPSIZE_MIDDLE);
	gtk_label_set_max_width_chars (GTK_LABEL (label), 36);
	gtk_container_add (GTK_CONTAINER (button), label);
	gtk_button_set_relief (GTK_BUTTON (button), GTK_RELIEF_NONE);

	return button;
}

/* Right column: the places visited last in this tab, like the recent
 * files in Lunivo's menu. Rebuilt each time the menu opens. */
static void
fill_recent_places (NolphinRibbon *ribbon)
{
	NolphinWindowSlot *slot;
	GList *children, *l;
	int shown;

	children = gtk_container_get_children (GTK_CONTAINER (ribbon->recent_box));
	for (l = children; l != NULL; l = l->next) {
		gtk_widget_destroy (l->data);
	}
	g_list_free (children);

	slot = nolphin_window_get_active_slot (ribbon->window);
	shown = 0;
	for (l = slot != NULL ? slot->back_list : NULL; l != NULL && shown < 10; l = l->next) {
		NolphinBookmark *bookmark = l->data;
		GtkWidget *button;
		GFile *location;
		char *name;

		location = nolphin_bookmark_get_location (bookmark);
		if (location == NULL) {
			continue;
		}
		name = g_strdup (nolphin_bookmark_get_name (bookmark));
		button = flat_menu_button (name != NULL ? name : "");
		g_free (name);
		{
			char *tip = g_file_get_parse_name (location);
			gtk_widget_set_tooltip_text (button, tip);
			g_free (tip);
		}
		g_object_set_data_full (G_OBJECT (button), "location", location, g_object_unref);
		g_signal_connect (button, "clicked", G_CALLBACK (on_recent_clicked), ribbon);
		gtk_box_pack_start (GTK_BOX (ribbon->recent_box), button, FALSE, FALSE, 0);
		shown++;
	}

	if (shown == 0) {
		GtkWidget *empty = gtk_label_new (_("Noch keine anderen Orte besucht."));

		gtk_style_context_add_class (gtk_widget_get_style_context (empty), "dim-label");
		gtk_label_set_xalign (GTK_LABEL (empty), 0.0);
		gtk_widget_set_margin_start (empty, 8);
		gtk_box_pack_start (GTK_BOX (ribbon->recent_box), empty, FALSE, FALSE, 0);
	}

	gtk_widget_show_all (ribbon->recent_box);
}

static void
on_main_menu_toggled (GtkToggleButton *button, NolphinRibbon *ribbon)
{
	GtkWidget *popover;
	GList *children, *l;

	if (!gtk_toggle_button_get_active (button)) {
		return;
	}

	fill_recent_places (ribbon);

	/* grey out what does not apply right now */
	popover = GTK_WIDGET (gtk_menu_button_get_popover (GTK_MENU_BUTTON (button)));
	children = g_object_get_data (G_OBJECT (popover), "command-buttons");
	for (l = children; l != NULL; l = l->next) {
		GtkAction *action = find_action (ribbon, g_object_get_data (G_OBJECT (l->data), "action-name"));

		gtk_widget_set_sensitive (l->data, action_applies (action));
	}
}

static GtkWidget *
build_main_menu (NolphinRibbon *ribbon)
{
	GtkWidget *button, *popover, *columns, *commands, *recent_column, *title;
	const RibbonMenuEntry *entry;
	GList *command_buttons;
	PangoAttrList *bold;

	button = gtk_menu_button_new ();
	gtk_button_set_relief (GTK_BUTTON (button), GTK_RELIEF_NONE);
	{
		GtkWidget *box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 4);

		gtk_box_pack_start (GTK_BOX (box),
				    gtk_image_new_from_icon_name ("open-menu-symbolic", GTK_ICON_SIZE_MENU),
				    FALSE, FALSE, 0);
		gtk_box_pack_start (GTK_BOX (box), gtk_label_new (_("Menü")), FALSE, FALSE, 0);
		gtk_container_add (GTK_CONTAINER (button), box);
	}
	gtk_widget_set_tooltip_text (button, _("Seltener gebrauchte Befehle und zuletzt besuchte Orte"));

	popover = gtk_popover_new (button);
	columns = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 12);
	gtk_container_set_border_width (GTK_CONTAINER (columns), 8);

	commands = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
	command_buttons = NULL;
	for (entry = main_menu_entries; !MENU_END (entry); entry++) {
		GtkWidget *item;

		if (entry->action == NULL) {
			item = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);
			gtk_widget_set_margin_top (item, 4);
			gtk_widget_set_margin_bottom (item, 4);
		} else {
			item = flat_menu_button (_(entry->label));
			g_object_set_data (G_OBJECT (item), "action-name", (gpointer) entry->action);
			g_signal_connect (item, "clicked", G_CALLBACK (on_main_menu_entry_clicked), ribbon);
			command_buttons = g_list_append (command_buttons, item);
		}
		gtk_box_pack_start (GTK_BOX (commands), item, FALSE, FALSE, 0);
	}
	g_object_set_data_full (G_OBJECT (popover), "command-buttons", command_buttons,
				(GDestroyNotify) g_list_free);
	gtk_box_pack_start (GTK_BOX (columns), commands, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (columns), gtk_separator_new (GTK_ORIENTATION_VERTICAL), FALSE, FALSE, 0);

	recent_column = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
	gtk_widget_set_size_request (recent_column, 240, -1);
	title = gtk_label_new (_("Zuletzt besucht"));
	bold = pango_attr_list_new ();
	pango_attr_list_insert (bold, pango_attr_weight_new (PANGO_WEIGHT_BOLD));
	gtk_label_set_attributes (GTK_LABEL (title), bold);
	pango_attr_list_unref (bold);
	gtk_label_set_xalign (GTK_LABEL (title), 0.0);
	gtk_widget_set_margin_start (title, 8);
	gtk_widget_set_margin_bottom (title, 4);
	gtk_box_pack_start (GTK_BOX (recent_column), title, FALSE, FALSE, 0);
	ribbon->recent_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
	gtk_box_pack_start (GTK_BOX (recent_column), ribbon->recent_box, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (columns), recent_column, TRUE, TRUE, 0);

	gtk_widget_show_all (columns);
	gtk_container_add (GTK_CONTAINER (popover), columns);
	gtk_menu_button_set_popover (GTK_MENU_BUTTON (button), popover);
	g_signal_connect (button, "toggled", G_CALLBACK (on_main_menu_toggled), ribbon);

	return button;
}

/* ---- Symbolleiste am rechten Rand ----
 *
 * The tools of the workspace panel at the window's right edge, like the
 * tool strip in Lunivo Office: a click opens the tool on the right, a
 * click on the tool that is open closes the panel again; the open
 * tool's icon is marked. Only the tools used most stand in the strip;
 * the rarer ones are grouped behind "Weitere Werkzeuge", which shows
 * them in the same place with a way back, as the sections of the band
 * do. Icons of tools that do not apply are greyed out. */

typedef enum {
	STRIP_MAIN,
	STRIP_MORE
} StripGroup;

typedef struct {
	StripGroup group;
	const char *page;	/* page of the workspace panel; NULL: separator */
	const char *action;	/* NULL: opened directly */
	const char *icons;
	const char *tooltip;
} StripEntry;

static const StripEntry strip_entries[] = {
	{ STRIP_MAIN, "preview", NULL, "dialog-information-symbolic", N_("Vorschau und Informationen") },
	{ STRIP_MAIN, "properties", NOLPHIN_ACTION_PROPERTIES, "document-properties-symbolic", N_("Eigenschaften") },
	{ STRIP_MAIN, NULL, NULL, NULL, NULL },
	{ STRIP_MAIN, "archive", NOLPHIN_ACTION_COMPRESS, "package-x-generic-symbolic", N_("Komprimieren") },
	{ STRIP_MAIN, "phone", NULL, "phone-symbolic", N_("Handy-Austausch") },
	{ STRIP_MAIN, "git", NOLPHIN_ACTION_GIT_STATUS, "git-symbolic|emblem-shared-symbolic", N_("Git") },

	{ STRIP_MORE, "connect-server", "Connect to Server", "network-server-symbolic", N_("Mit Server verbinden") },
	{ STRIP_MORE, "gid", NULL, "emblem-documents-symbolic|folder-documents-symbolic", N_("GID-Projekte") },
	{ STRIP_MORE, NULL, NULL, NULL, NULL },
	{ STRIP_MORE, "duplicates", "Tool Duplicates", "edit-copy-symbolic", N_("Duplikate finden") },
	{ STRIP_MORE, "versions", "Version Show", "document-open-recent-symbolic", N_("Versionen") },
	{ STRIP_MORE, "sync", "Tool Sync", "emblem-synchronizing-symbolic", N_("Ordner abgleichen") },
	{ STRIP_MORE, "rules", "Tool Rules", "preferences-system-symbolic|system-run-symbolic", N_("Regeln") },
	{ STRIP_MORE, "rename", NOLPHIN_ACTION_BATCH_RENAME, "document-edit-symbolic", N_("Massenumbenennung") },
	{ STRIP_MORE, NULL, NULL, NULL, NULL },
	{ STRIP_MORE, "diagnostics", "Diag Logs", "dialog-warning-symbolic", N_("Diagnose") },
	{ STRIP_MORE, "workspaces", "Workspace Manage", "view-app-grid-symbolic", N_("Arbeitsbereiche") },
};

static gboolean
panel_shows_page (NolphinRibbon *ribbon, const char *page)
{
	GtkWidget *panel = nolphin_window_get_workspace_panel (ribbon->window);

	return panel != NULL && gtk_widget_get_visible (panel) &&
	       g_strcmp0 (gtk_stack_get_visible_child_name (GTK_STACK (panel)), page) == 0;
}

static gboolean
panel_shows_more_tool (NolphinRibbon *ribbon)
{
	guint i;

	for (i = 0; i < G_N_ELEMENTS (strip_entries); i++) {
		if (strip_entries[i].group == STRIP_MORE && strip_entries[i].page != NULL &&
		    panel_shows_page (ribbon, strip_entries[i].page)) {
			return TRUE;
		}
	}

	return FALSE;
}

static void
on_strip_clicked (GtkButton *button, NolphinRibbon *ribbon)
{
	const StripEntry *entry = g_object_get_data (G_OBJECT (button), "strip-entry");
	GtkWidget *panel = nolphin_window_get_workspace_panel (ribbon->window);
	GtkAction *action;

	if (panel == NULL) {
		return;
	}

	/* the tool that is open: close the panel */
	if (panel_shows_page (ribbon, entry->page)) {
		nolphin_window_set_show_preview (ribbon->window, FALSE);
		return;
	}

	if (g_strcmp0 (entry->page, "preview") == 0) {
		nolphin_window_set_show_preview (ribbon->window, TRUE);
		nolphin_workspace_panel_show_preview (panel);
		nolphin_window_sync_preview_selection (ribbon->window);
		return;
	}
	if (g_strcmp0 (entry->page, "gid") == 0) {
		nolphin_workspace_panel_show_gid (panel, ribbon->window, NULL);
		return;
	}
	if (g_strcmp0 (entry->page, "phone") == 0) {
		/* only show the page: the exchange starts with its own button,
		 * not by passing the icon */
		nolphin_workspace_panel_show_phone (panel, ribbon->window, FALSE);
		return;
	}

	action = find_action (ribbon, entry->action);
	if (action_applies (action)) {
		gtk_action_activate (action);
	}
}

static void
sync_strip_marks (NolphinRibbon *ribbon)
{
	GPtrArray *buttons;
	guint i;

	if (ribbon->strip == NULL) {
		return;
	}

	buttons = g_object_get_data (G_OBJECT (ribbon->strip), "strip-buttons");
	for (i = 0; buttons != NULL && i < buttons->len; i++) {
		GtkWidget *button = g_ptr_array_index (buttons, i);
		const StripEntry *entry = g_object_get_data (G_OBJECT (button), "strip-entry");
		gboolean open;

		/* "Weitere Werkzeuge" is marked while one of its tools is open */
		open = entry != NULL ? panel_shows_page (ribbon, entry->page)
				     : panel_shows_more_tool (ribbon);
		if (open) {
			gtk_widget_set_state_flags (button, GTK_STATE_FLAG_CHECKED, FALSE);
		} else {
			gtk_widget_unset_state_flags (button, GTK_STATE_FLAG_CHECKED);
		}
	}
}

static void
on_panel_changed (GObject *panel, GParamSpec *pspec, NolphinRibbon *ribbon)
{
	sync_strip_marks (ribbon);
}

static void
on_strip_more_clicked (GtkButton *button, GtkStack *strip)
{
	gtk_stack_set_visible_child_name (strip, "more");
}

static void
on_strip_back_clicked (GtkButton *button, GtkStack *strip)
{
	gtk_stack_set_visible_child_name (strip, "main");
}

static GtkWidget *
strip_button (const char *icons, const char *tooltip)
{
	GtkWidget *button = gtk_button_new ();

	gtk_button_set_relief (GTK_BUTTON (button), GTK_RELIEF_NONE);
	gtk_widget_set_focus_on_click (button, FALSE);
	gtk_container_add (GTK_CONTAINER (button), image_for_icons (icons, GTK_ICON_SIZE_LARGE_TOOLBAR));
	gtk_widget_set_tooltip_text (button, tooltip);

	return button;
}

static GtkWidget *
strip_separator (void)
{
	GtkWidget *sep = gtk_separator_new (GTK_ORIENTATION_HORIZONTAL);

	gtk_widget_set_margin_start (sep, 6);
	gtk_widget_set_margin_end (sep, 6);
	gtk_widget_set_margin_top (sep, 4);
	gtk_widget_set_margin_bottom (sep, 4);

	return sep;
}

GtkWidget *
nolphin_ribbon_new_tool_strip (GtkWidget *widget)
{
	NolphinRibbon *ribbon = NOLPHIN_RIBBON (widget);
	GtkWidget *strip, *main_box, *more_box, *more, *back, *panel;
	GPtrArray *buttons;
	guint i;

	g_return_val_if_fail (ribbon->strip == NULL, ribbon->strip);

	strip = gtk_stack_new ();
	gtk_stack_set_transition_type (GTK_STACK (strip), GTK_STACK_TRANSITION_TYPE_CROSSFADE);
	gtk_stack_set_transition_duration (GTK_STACK (strip), 100);
	gtk_stack_set_vhomogeneous (GTK_STACK (strip), FALSE);
	gtk_style_context_add_class (gtk_widget_get_style_context (strip), "nolphin-ribbon");
	gtk_style_context_add_class (gtk_widget_get_style_context (strip), "nolphin-tool-strip");
	gtk_style_context_add_class (gtk_widget_get_style_context (strip), GTK_STYLE_CLASS_PRIMARY_TOOLBAR);

	main_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
	more_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);
	buttons = g_ptr_array_new ();

	/* the way back to the main tools, at the top of the rarer ones */
	back = strip_button ("go-previous-symbolic", _("Zurück zu den wichtigsten Werkzeugen"));
	g_signal_connect (back, "clicked", G_CALLBACK (on_strip_back_clicked), strip);
	gtk_box_pack_start (GTK_BOX (more_box), back, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (more_box), strip_separator (), FALSE, FALSE, 0);

	for (i = 0; i < G_N_ELEMENTS (strip_entries); i++) {
		const StripEntry *entry = &strip_entries[i];
		GtkWidget *box = entry->group == STRIP_MAIN ? main_box : more_box;
		GtkWidget *button;

		if (entry->page == NULL) {
			gtk_box_pack_start (GTK_BOX (box), strip_separator (), FALSE, FALSE, 0);
			continue;
		}

		button = strip_button (entry->icons, _(entry->tooltip));
		g_object_set_data (G_OBJECT (button), "strip-entry", (gpointer) entry);
		g_signal_connect (button, "clicked", G_CALLBACK (on_strip_clicked), ribbon);
		gtk_box_pack_start (GTK_BOX (box), button, FALSE, FALSE, 0);
		g_ptr_array_add (buttons, button);

		if (entry->action != NULL) {
			/* greyed out like the ribbon's buttons */
			ItemBinding *binding = g_new0 (ItemBinding, 1);

			binding->ribbon = ribbon;
			binding->button = button;
			binding->kind = ITEM_BUTTON;
			binding->action_name = g_strdup (entry->action);
			g_ptr_array_add (ribbon->items, binding);
			bind_item (binding);
		}
	}

	/* the rarer tools, grouped behind one button */
	gtk_box_pack_start (GTK_BOX (main_box), strip_separator (), FALSE, FALSE, 0);
	more = strip_button ("view-more-symbolic", _("Weitere Werkzeuge: Server, GID, Duplikate, Versionen, "
						      "Abgleichen, Regeln, Massenumbenennung, Diagnose, Arbeitsbereiche"));
	g_signal_connect (more, "clicked", G_CALLBACK (on_strip_more_clicked), strip);
	gtk_box_pack_start (GTK_BOX (main_box), more, FALSE, FALSE, 0);
	g_ptr_array_add (buttons, more);

	gtk_stack_add_named (GTK_STACK (strip), main_box, "main");
	gtk_stack_add_named (GTK_STACK (strip), more_box, "more");
	g_object_set_data_full (G_OBJECT (strip), "strip-buttons", buttons, (GDestroyNotify) g_ptr_array_unref);

	ribbon->strip = strip;
	g_object_add_weak_pointer (G_OBJECT (strip), (gpointer *) &ribbon->strip);

	panel = nolphin_window_get_workspace_panel (ribbon->window);
	if (panel != NULL) {
		g_signal_connect_object (panel, "notify::visible-child-name",
					 G_CALLBACK (on_panel_changed), ribbon, 0);
		g_signal_connect_object (panel, "notify::visible",
					 G_CALLBACK (on_panel_changed), ribbon, 0);
	}
	gtk_widget_show_all (strip);
	gtk_stack_set_visible_child_name (GTK_STACK (strip), "main");
	sync_strip_marks (ribbon);

	return strip;
}

/* ---- Aufbau ---- */

static void
install_css (void)
{
	static gboolean installed = FALSE;
	GtkCssProvider *provider;

	if (installed) {
		return;
	}
	installed = TRUE;

	provider = gtk_css_provider_new ();
	gtk_css_provider_load_from_data (provider,
		/* one calm surface for tab row and band, no tiles: buttons are
		 * flat, hovering shows a light rounded highlight, a switched-on
		 * command a faint tint in the accent colour, the shown tab only
		 * coloured text */
		/* Every colour is one of the theme's named colours, nothing is
		 * fixed: the surface is the theme's toolbar (style class
		 * primary-toolbar), so tab row, band and path bar are one
		 * surface without a line between them. Title bar and window
		 * buttons are the window manager's, drawn from the theme. Corner
		 * radius and animations stay the theme's. */
		".nolphin-ribbon {"
		"  background-image: none;"
		"  border: none;"
		"  border-image: none;"
		"  box-shadow: none;"
		"}\n"
		".nolphin-ribbon.nolphin-tool-strip {"
		"  border-left: 1px solid alpha(@theme_fg_color, 0.08);"
		"  padding: 6px 4px;"
		"}\n"
		".nolphin-tool-strip button { padding: 4px; }\n"
		".nolphin-ribbon button {"
		"  background-color: transparent;"
		"  background-image: none;"
		"  border: 1px solid transparent;"
		"  border-image: none;"
		"  box-shadow: none;"
		"  text-shadow: none;"
		"  -gtk-icon-shadow: none;"
		"  color: @theme_fg_color;"
		"}\n"
		".nolphin-ribbon button label, .nolphin-ribbon button image {"
		"  color: inherit;"
		"  text-shadow: none;"
		"  -gtk-icon-shadow: none;"
		"}\n"
		".nolphin-ribbon button:hover { background-color: alpha(@theme_fg_color, 0.08); }\n"
		".nolphin-ribbon button:active { background-color: alpha(@theme_fg_color, 0.13); }\n"
		".nolphin-ribbon button:checked {"
		"  background-color: alpha(@theme_selected_bg_color, 0.16);"
		"  color: @theme_selected_bg_color;"
		"}\n"
		".nolphin-ribbon button:checked:hover { background-color: alpha(@theme_selected_bg_color, 0.24); }\n"
		".nolphin-ribbon button:disabled {"
		"  background-color: transparent;"
		"  color: alpha(@theme_fg_color, 0.35);"
		"}\n"
		".nolphin-ribbon-item { padding: 3px 8px; }\n"
		".nolphin-ribbon button.nolphin-ribbon-tab {"
		"  padding: 3px 10px;"
		"  color: alpha(@theme_fg_color, 0.72);"
		"}\n"
		".nolphin-ribbon button.nolphin-ribbon-tab:hover {"
		"  background-color: alpha(@theme_fg_color, 0.06);"
		"  color: @theme_fg_color;"
		"}\n"
		".nolphin-ribbon button.nolphin-ribbon-tab:checked,"
		".nolphin-ribbon button.nolphin-ribbon-tab:checked:hover {"
		"  background-color: transparent;"
		"  color: @theme_selected_bg_color;"
		"  font-weight: bold;"
		"}\n"
		".nolphin-ribbon button.nolphin-ribbon-context { color: alpha(@theme_selected_bg_color, 0.70); }\n"
		".nolphin-ribbon button.nolphin-ribbon-back { padding: 1px 4px; color: @theme_selected_bg_color; }\n"
		".nolphin-ribbon separator {"
		"  background-image: none;"
		"  background-color: alpha(@theme_fg_color, 0.12);"
		"  border: none;"
		"  min-width: 1px;"
		"  min-height: 1px;"
		"}\n"
		".nolphin-ribbon scrolledwindow, .nolphin-ribbon viewport, .nolphin-ribbon stack {"
		"  background-color: transparent;"
		"  border: none;"
		"}\n",
		-1, NULL);
	gtk_style_context_add_provider_for_screen (gdk_screen_get_default (),
						   GTK_STYLE_PROVIDER (provider),
						   GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	g_object_unref (provider);
}

static void
item_binding_free (gpointer data)
{
	ItemBinding *binding = data;

	unbind_item (binding);
	g_free (binding->action_name);
	g_free (binding);
}

static void
tab_binding_free (gpointer data)
{
	TabBinding *tab = data;

	if (tab->action != NULL) {
		g_signal_handler_disconnect (tab->action, tab->notify_id);
		g_object_remove_weak_pointer (G_OBJECT (tab->action), (gpointer *) &tab->action);
	}
	g_free (tab);
}

static void
nolphin_ribbon_dispose (GObject *object)
{
	NolphinRibbon *ribbon = NOLPHIN_RIBBON (object);

	if (ribbon->rebind_idle_id != 0) {
		g_source_remove (ribbon->rebind_idle_id);
		ribbon->rebind_idle_id = 0;
	}

	if (ribbon->ui_manager != NULL) {
		g_signal_handlers_disconnect_by_data (ribbon->ui_manager, ribbon);
		g_clear_object (&ribbon->ui_manager);
	}

	g_clear_pointer (&ribbon->items, g_ptr_array_unref);
	g_clear_pointer (&ribbon->tabs, g_ptr_array_unref);

	G_OBJECT_CLASS (nolphin_ribbon_parent_class)->dispose (object);
}

static void
nolphin_ribbon_class_init (NolphinRibbonClass *klass)
{
	G_OBJECT_CLASS (klass)->dispose = nolphin_ribbon_dispose;
}

static void
nolphin_ribbon_init (NolphinRibbon *ribbon)
{
	ribbon->items = g_ptr_array_new_with_free_func (item_binding_free);
	ribbon->tabs = g_ptr_array_new_with_free_func (tab_binding_free);
}

GtkWidget *
nolphin_ribbon_new (NolphinWindow *window)
{
	NolphinRibbon *ribbon;
	GtkWidget *band;
	GSList *group;
	guint i;

	install_css ();

	ribbon = g_object_new (NOLPHIN_TYPE_RIBBON,
			       "orientation", GTK_ORIENTATION_VERTICAL,
			       "spacing", 0,
			       NULL);
	gtk_style_context_add_class (gtk_widget_get_style_context (GTK_WIDGET (ribbon)), "nolphin-ribbon");
	gtk_style_context_add_class (gtk_widget_get_style_context (GTK_WIDGET (ribbon)), GTK_STYLE_CLASS_PRIMARY_TOOLBAR);
	ribbon->window = window;
	ribbon->ui_manager = g_object_ref (nolphin_window_get_ui_manager (window));

	/* Reiterzeile: ☰ Menü, Reiter, Einklappen */
	ribbon->tab_row = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 2);
	gtk_widget_set_margin_start (ribbon->tab_row, 4);
	gtk_widget_set_margin_end (ribbon->tab_row, 4);
	gtk_widget_set_margin_top (ribbon->tab_row, 2);
	ribbon->menu_button = build_main_menu (ribbon);
	gtk_box_pack_start (GTK_BOX (ribbon->tab_row), ribbon->menu_button, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (ribbon->tab_row), gtk_separator_new (GTK_ORIENTATION_VERTICAL),
			    FALSE, FALSE, 4);

	ribbon->stack = gtk_stack_new ();
	gtk_stack_set_transition_type (GTK_STACK (ribbon->stack), GTK_STACK_TRANSITION_TYPE_NONE);
	gtk_stack_set_homogeneous (GTK_STACK (ribbon->stack), FALSE);
	gtk_stack_set_vhomogeneous (GTK_STACK (ribbon->stack), TRUE);

	group = NULL;
	for (i = 0; i < G_N_ELEMENTS (ribbon_tabs); i++) {
		TabBinding *tab;
		GtkWidget *label;

		tab = g_new0 (TabBinding, 1);
		tab->ribbon = ribbon;
		tab->tab = &ribbon_tabs[i];
		tab->page = build_page (ribbon, tab->tab);
		gtk_stack_add_named (GTK_STACK (ribbon->stack), tab->page, tab->tab->name);

		tab->button = gtk_radio_button_new (group);
		group = gtk_radio_button_get_group (GTK_RADIO_BUTTON (tab->button));
		gtk_toggle_button_set_mode (GTK_TOGGLE_BUTTON (tab->button), FALSE);
		gtk_button_set_relief (GTK_BUTTON (tab->button), GTK_RELIEF_NONE);
		gtk_widget_set_focus_on_click (tab->button, FALSE);
		label = gtk_label_new (_(tab->tab->label));
		gtk_container_add (GTK_CONTAINER (tab->button), label);
		gtk_style_context_add_class (gtk_widget_get_style_context (tab->button), "nolphin-ribbon-tab");
		if (tab->tab->context != CONTEXT_NONE) {
			/* contextual tabs stand out, like in Lunivo Office */
			gtk_style_context_add_class (gtk_widget_get_style_context (tab->button), "nolphin-ribbon-context");
			gtk_widget_set_tooltip_text (tab->button, _("Erscheint, solange es zur Auswahl oder zum Ort passt"));
		}
		g_signal_connect (tab->button, "toggled", G_CALLBACK (on_tab_toggled), tab);
		g_signal_connect (tab->button, "button-press-event", G_CALLBACK (on_tab_button_press), tab);
		gtk_widget_show_all (tab->button);
		gtk_widget_set_no_show_all (tab->button, TRUE);
		gtk_box_pack_start (GTK_BOX (ribbon->tab_row), tab->button, FALSE, FALSE, 0);

		g_ptr_array_add (ribbon->tabs, tab);
	}

	ribbon->collapse_button = gtk_button_new_from_icon_name ("pan-up-symbolic", GTK_ICON_SIZE_MENU);
	gtk_button_set_relief (GTK_BUTTON (ribbon->collapse_button), GTK_RELIEF_NONE);
	gtk_widget_set_focus_on_click (ribbon->collapse_button, FALSE);
	g_signal_connect (ribbon->collapse_button, "clicked", G_CALLBACK (on_collapse_clicked), ribbon);
	gtk_box_pack_end (GTK_BOX (ribbon->tab_row), ribbon->collapse_button, FALSE, FALSE, 0);

	gtk_box_pack_start (GTK_BOX (ribbon), ribbon->tab_row, FALSE, FALSE, 0);

	/* Band */
	ribbon->revealer = gtk_revealer_new ();
	gtk_revealer_set_transition_type (GTK_REVEALER (ribbon->revealer),
					  GTK_REVEALER_TRANSITION_TYPE_SLIDE_DOWN);
	gtk_revealer_set_transition_duration (GTK_REVEALER (ribbon->revealer), 120);
	/* a narrow window must not be forced wider by the band: it can be
	 * scrolled sideways instead */
	band = gtk_scrolled_window_new (NULL, NULL);
	gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (band),
					GTK_POLICY_AUTOMATIC, GTK_POLICY_NEVER);
	gtk_scrolled_window_set_propagate_natural_height (GTK_SCROLLED_WINDOW (band), TRUE);
	gtk_scrolled_window_set_shadow_type (GTK_SCROLLED_WINDOW (band), GTK_SHADOW_NONE);
	gtk_style_context_add_class (gtk_widget_get_style_context (band), "nolphin-ribbon-band");
	gtk_container_add (GTK_CONTAINER (band), ribbon->stack);
	gtk_container_add (GTK_CONTAINER (ribbon->revealer), band);
	gtk_box_pack_start (GTK_BOX (ribbon), ribbon->revealer, FALSE, FALSE, 0);

	gtk_widget_show_all (GTK_WIDGET (ribbon));
	select_tab (ribbon, g_ptr_array_index (ribbon->tabs, 0));
	set_collapsed (ribbon, g_settings_get_boolean (nolphin_window_state,
						      NOLPHIN_WINDOW_STATE_RIBBON_COLLAPSED));

	g_signal_connect (ribbon->ui_manager, "actions-changed", G_CALLBACK (on_actions_changed), ribbon);
	g_signal_connect_object (window, "loading_uri", G_CALLBACK (on_loading_uri), ribbon, 0);
	rebind_all (ribbon);

	return GTK_WIDGET (ribbon);
}
