/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * nolphin-gid-sidebar.c: Bereich "GID-Projekte" der Seitenleiste
 */

#include <config.h>

#include "nolphin-gid-sidebar.h"
#include "nolphin-gid-projects.h"
#include "nolphin-workspace-panel.h"

#include <libnolphin-private/nolphin-global-preferences.h>

#include <glib/gi18n.h>

enum {
	COL_ICON,
	COL_NAME,
	COL_BRANCH,
	COL_PATH,     /* NULL bei Platzhalterzeilen */
	COL_DIM,
	N_COLS
};

typedef struct {
	NolphinWindow *window;
	GtkWidget     *tree;
	GtkTreeStore  *store;
	GtkWidget     *scroller;   /* enthält @tree */
	GtkWidget     *empty_label;
	gchar         *selected;   /* zuletzt gezeigter Ordner */
} GidSidebar;

static void
gid_sidebar_free (gpointer data)
{
	GidSidebar *sb = data;

	g_free (sb->selected);
	g_free (sb);
}

/* TRUE, wenn @path mindestens einen sichtbaren Unterordner hat. */
static gboolean
has_subfolders (const gchar *path)
{
	GFile *f = g_file_new_for_path (path);
	GFileEnumerator *en = g_file_enumerate_children (f, G_FILE_ATTRIBUTE_STANDARD_TYPE ","
							 G_FILE_ATTRIBUTE_STANDARD_IS_HIDDEN,
							 G_FILE_QUERY_INFO_NONE, NULL, NULL);
	GFileInfo *info;
	gboolean found = FALSE;

	while (en != NULL && !found && (info = g_file_enumerator_next_file (en, NULL, NULL)) != NULL) {
		found = g_file_info_get_file_type (info) == G_FILE_TYPE_DIRECTORY &&
			!g_file_info_get_is_hidden (info);
		g_object_unref (info);
	}
	g_clear_object (&en);
	g_object_unref (f);
	return found;
}

static void
add_node (GtkTreeStore *store, GtkTreeIter *parent, const gchar *path)
{
	GtkTreeIter iter, dummy;
	gchar *base = g_path_get_basename (path);
	gchar *branch = nolphin_gid_project_get_branch (path);
	gboolean available = g_file_test (path, G_FILE_TEST_IS_DIR);

	gtk_tree_store_append (store, &iter, parent);
	gtk_tree_store_set (store, &iter,
			    COL_ICON, available ? "folder-symbolic" : "dialog-warning-symbolic",
			    COL_NAME, base,
			    COL_BRANCH, branch != NULL ? branch : "",
			    COL_PATH, path,
			    COL_DIM, !available,
			    -1);
	/* Platzhalter, damit der Aufklapp-Pfeil erscheint; die Unterordner
	 * werden erst beim Aufklappen gelesen. */
	if (available && has_subfolders (path))
		gtk_tree_store_append (store, &dummy, &iter);
	g_free (branch);
	g_free (base);
}

static gint
compare_names (gconstpointer a, gconstpointer b)
{
	return g_utf8_collate (*(const gchar * const *) a, *(const gchar * const *) b);
}

/* Liest die Unterordner von @iter und ersetzt den Platzhalter. */
static void
populate_children (GidSidebar *sb, GtkTreeIter *iter)
{
	gchar *path = NULL;
	GtkTreeIter child;
	GPtrArray *names = g_ptr_array_new_with_free_func (g_free);
	GFile *f;
	GFileEnumerator *en;
	GFileInfo *info;
	guint i;

	gtk_tree_model_get (GTK_TREE_MODEL (sb->store), iter, COL_PATH, &path, -1);
	if (path == NULL)
		return;
	while (gtk_tree_model_iter_children (GTK_TREE_MODEL (sb->store), &child, iter))
		gtk_tree_store_remove (sb->store, &child);

	f = g_file_new_for_path (path);
	en = g_file_enumerate_children (f, G_FILE_ATTRIBUTE_STANDARD_NAME "," G_FILE_ATTRIBUTE_STANDARD_TYPE ","
					G_FILE_ATTRIBUTE_STANDARD_IS_HIDDEN, G_FILE_QUERY_INFO_NONE, NULL, NULL);
	while (en != NULL && (info = g_file_enumerator_next_file (en, NULL, NULL)) != NULL) {
		if (g_file_info_get_file_type (info) == G_FILE_TYPE_DIRECTORY && !g_file_info_get_is_hidden (info))
			g_ptr_array_add (names, g_strdup (g_file_info_get_name (info)));
		g_object_unref (info);
	}
	g_clear_object (&en);
	g_object_unref (f);
	g_ptr_array_sort (names, compare_names);

	for (i = 0; i < names->len; i++) {
		gchar *sub = g_build_filename (path, g_ptr_array_index (names, i), NULL);

		add_node (sb->store, iter, sub);
		g_free (sub);
	}
	g_ptr_array_unref (names);
	g_free (path);
}

static gboolean
on_test_expand_row (GtkTreeView *tree, GtkTreeIter *iter, GtkTreePath *path, gpointer user_data)
{
	GidSidebar *sb = user_data;
	GtkTreeIter child;

	/* nur beim ersten Aufklappen lesen (Platzhalter vorhanden) */
	if (gtk_tree_model_iter_children (GTK_TREE_MODEL (sb->store), &child, iter)) {
		gchar *cpath = NULL;

		gtk_tree_model_get (GTK_TREE_MODEL (sb->store), &child, COL_PATH, &cpath, -1);
		if (cpath == NULL)
			populate_children (sb, iter);
		g_free (cpath);
	}
	return FALSE;
}

static void
rebuild (GidSidebar *sb)
{
	gchar **projects = nolphin_gid_projects_get ();
	guint i;

	gtk_tree_store_clear (sb->store);
	for (i = 0; projects[i] != NULL; i++)
		add_node (sb->store, NULL, projects[i]);
	gtk_widget_set_visible (sb->empty_label, projects[0] == NULL);
	gtk_widget_set_visible (sb->scroller, projects[0] != NULL);
	g_strfreev (projects);
}

/* Zeigt die README des Ordners im Panel und öffnet den Ordner im Dateimanager. */
static void
show_project (GidSidebar *sb, const gchar *path)
{
	GFile *folder = g_file_new_for_path (path);

	g_free (sb->selected);
	sb->selected = g_strdup (path);
	nolphin_workspace_panel_show_gid (nolphin_window_get_workspace_panel (sb->window), sb->window, folder);
	if (g_file_query_exists (folder, NULL))
		nolphin_window_go_to (sb->window, folder);
	g_object_unref (folder);
}

static void
on_row_activated (GtkTreeView *tree, GtkTreePath *tpath, GtkTreeViewColumn *column, gpointer user_data)
{
	GidSidebar *sb = user_data;
	GtkTreeIter iter;
	gchar *path = NULL;

	if (!gtk_tree_model_get_iter (GTK_TREE_MODEL (sb->store), &iter, tpath))
		return;
	gtk_tree_model_get (GTK_TREE_MODEL (sb->store), &iter, COL_PATH, &path, -1);
	if (path != NULL)
		show_project (sb, path);
	g_free (path);
}

static void
on_show_changed (GSettings *settings, const gchar *key, gpointer user_data)
{
	gtk_widget_set_visible (GTK_WIDGET (user_data), g_settings_get_boolean (settings, key));
}

static void
on_projects_changed (GSettings *settings, const gchar *key, gpointer user_data)
{
	GidSidebar *sb = g_object_get_data (G_OBJECT (user_data), "gid-sidebar-data");

	if (sb != NULL)
		rebuild (sb);
}

/* --- Kontextmenü ------------------------------------------------------------------ */

static GidSidebar *
item_sidebar (GtkMenuItem *item)
{
	return g_object_get_data (G_OBJECT (item), "gid-sidebar");
}

static const gchar *
item_path (GtkMenuItem *item)
{
	return g_object_get_data (G_OBJECT (item), "gid-path");
}

static void
on_menu_show_readme (GtkMenuItem *item, gpointer user_data)
{
	show_project (item_sidebar (item), item_path (item));
}

static void
on_menu_open_folder (GtkMenuItem *item, gpointer user_data)
{
	GFile *folder = g_file_new_for_path (item_path (item));

	nolphin_window_go_to (item_sidebar (item)->window, folder);
	g_object_unref (folder);
}

static void
on_menu_remove (GtkMenuItem *item, gpointer user_data)
{
	GidSidebar *sb = item_sidebar (item);
	gchar *path = g_strdup (item_path (item));

	if (g_strcmp0 (sb->selected, path) == 0)
		g_clear_pointer (&sb->selected, g_free);
	nolphin_gid_projects_remove (path);
	g_free (path);
}

static void
on_menu_add_as_project (GtkMenuItem *item, gpointer user_data)
{
	nolphin_gid_projects_add (item_path (item));
}

static void
on_menu_add (GtkMenuItem *item, gpointer user_data)
{
	nolphin_gid_choose_and_add_project (((GidSidebar *) user_data)->window);
}

static void
add_project_item (GtkWidget *menu, const gchar *label, GCallback cb, GidSidebar *sb, const gchar *path)
{
	GtkWidget *item = gtk_menu_item_new_with_mnemonic (label);

	g_object_set_data (G_OBJECT (item), "gid-sidebar", sb);
	g_object_set_data_full (G_OBJECT (item), "gid-path", g_strdup (path), g_free);
	g_signal_connect (item, "activate", cb, NULL);
	gtk_menu_shell_append (GTK_MENU_SHELL (menu), item);
}

/* Das Menü erst nach der Aktivierung des Eintrags zerstören. */
static gboolean
destroy_menu_idle (gpointer menu)
{
	gtk_widget_destroy (GTK_WIDGET (menu));
	g_object_unref (menu);
	return G_SOURCE_REMOVE;
}

static void
on_menu_done (GtkMenuShell *menu, gpointer user_data)
{
	g_idle_add (destroy_menu_idle, g_object_ref (menu));
}

static void
popup_for_path (GidSidebar *sb, const gchar *path, gboolean top_level, GdkEvent *event)
{
	GtkWidget *menu = gtk_menu_new ();

	if (path != NULL) {
		add_project_item (menu, _("README an_zeigen"), G_CALLBACK (on_menu_show_readme), sb, path);
		add_project_item (menu, _("Im Dateimanager _öffnen"), G_CALLBACK (on_menu_open_folder), sb, path);
		if (top_level)
			add_project_item (menu, _("Aus GID-Projekten _entfernen"), G_CALLBACK (on_menu_remove), sb, path);
		else
			add_project_item (menu, _("Als _Projekt hinzufügen"), G_CALLBACK (on_menu_add_as_project), sb, path);
		gtk_menu_shell_append (GTK_MENU_SHELL (menu), gtk_separator_menu_item_new ());
	}
	{
		GtkWidget *add = gtk_menu_item_new_with_mnemonic (_("Projekt _hinzufügen …"));

		g_signal_connect (add, "activate", G_CALLBACK (on_menu_add), sb);
		gtk_menu_shell_append (GTK_MENU_SHELL (menu), add);
	}
	gtk_widget_show_all (menu);
	g_signal_connect (menu, "selection-done", G_CALLBACK (on_menu_done), NULL);
	gtk_menu_popup_at_pointer (GTK_MENU (menu), event);
}

static void
popup_for_tree_path (GidSidebar *sb, GtkTreePath *tpath, GdkEvent *event)
{
	GtkTreeIter iter;
	gchar *path = NULL;
	gboolean top = FALSE;

	if (tpath != NULL && gtk_tree_model_get_iter (GTK_TREE_MODEL (sb->store), &iter, tpath)) {
		gtk_tree_model_get (GTK_TREE_MODEL (sb->store), &iter, COL_PATH, &path, -1);
		top = gtk_tree_path_get_depth (tpath) == 1;
	}
	popup_for_path (sb, path, top, event);
	g_free (path);
}

static gboolean
on_button_press (GtkWidget *tree, GdkEventButton *event, gpointer user_data)
{
	GidSidebar *sb = user_data;
	GtkTreePath *tpath = NULL;

	if (event->button != GDK_BUTTON_SECONDARY)
		return GDK_EVENT_PROPAGATE;
	gtk_tree_view_get_path_at_pos (GTK_TREE_VIEW (tree), (gint) event->x, (gint) event->y, &tpath, NULL, NULL, NULL);
	popup_for_tree_path (sb, tpath, (GdkEvent *) event);
	if (tpath != NULL)
		gtk_tree_path_free (tpath);
	return GDK_EVENT_STOP;
}

static gboolean
on_popup_menu (GtkWidget *tree, gpointer user_data)
{
	GtkTreePath *tpath = NULL;

	gtk_tree_view_get_cursor (GTK_TREE_VIEW (tree), &tpath, NULL);
	popup_for_tree_path (user_data, tpath, NULL);
	if (tpath != NULL)
		gtk_tree_path_free (tpath);
	return TRUE;
}

static void
on_add_clicked (GtkButton *button, gpointer user_data)
{
	nolphin_gid_choose_and_add_project (((GidSidebar *) user_data)->window);
}

void
nolphin_gid_choose_and_add_project (NolphinWindow *window)
{
	GtkWidget *dialog;

	g_return_if_fail (NOLPHIN_IS_WINDOW (window));

	dialog = gtk_file_chooser_dialog_new (_("GID-Projekt hinzufügen"), GTK_WINDOW (window),
					      GTK_FILE_CHOOSER_ACTION_SELECT_FOLDER,
					      _("_Abbrechen"), GTK_RESPONSE_CANCEL,
					      _("_Hinzufügen"), GTK_RESPONSE_ACCEPT, NULL);
	if (gtk_dialog_run (GTK_DIALOG (dialog)) == GTK_RESPONSE_ACCEPT) {
		gchar *path = gtk_file_chooser_get_filename (GTK_FILE_CHOOSER (dialog));

		if (path != NULL && !nolphin_gid_projects_add (path)) {
			GtkWidget *msg = gtk_message_dialog_new (GTK_WINDOW (window), GTK_DIALOG_MODAL,
								 GTK_MESSAGE_INFO, GTK_BUTTONS_OK,
								 _("Dieser Ordner ist bereits ein GID-Projekt oder nicht verfügbar."));
			gtk_dialog_run (GTK_DIALOG (msg));
			gtk_widget_destroy (msg);
		}
		g_free (path);
	}
	gtk_widget_destroy (dialog);
}

GtkWidget *
nolphin_gid_sidebar_new (NolphinWindow *window)
{
	GidSidebar *sb = g_new0 (GidSidebar, 1);
	GtkWidget *expander, *content, *add;

	sb->window = window;

	expander = gtk_expander_new (_("GID-Projekte"));
	gtk_expander_set_expanded (GTK_EXPANDER (expander), TRUE);
	gtk_widget_set_margin_start (expander, 8);
	gtk_widget_set_margin_top (expander, 6);
	gtk_widget_set_margin_bottom (expander, 6);

	content = gtk_box_new (GTK_ORIENTATION_VERTICAL, 2);

	sb->store = gtk_tree_store_new (N_COLS, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_STRING, G_TYPE_BOOLEAN);
	sb->tree = gtk_tree_view_new_with_model (GTK_TREE_MODEL (sb->store));
	g_object_unref (sb->store);
	gtk_tree_view_set_headers_visible (GTK_TREE_VIEW (sb->tree), FALSE);
	gtk_tree_view_set_activate_on_single_click (GTK_TREE_VIEW (sb->tree), TRUE);
	gtk_tree_view_set_enable_search (GTK_TREE_VIEW (sb->tree), TRUE);
	gtk_tree_view_set_search_column (GTK_TREE_VIEW (sb->tree), COL_NAME);
	{
		GtkTreeViewColumn *col = gtk_tree_view_column_new ();
		GtkCellRenderer *r;

		r = gtk_cell_renderer_pixbuf_new ();
		gtk_tree_view_column_pack_start (col, r, FALSE);
		gtk_tree_view_column_add_attribute (col, r, "icon-name", COL_ICON);
		r = gtk_cell_renderer_text_new ();
		g_object_set (r, "ellipsize", PANGO_ELLIPSIZE_END, NULL);
		gtk_tree_view_column_pack_start (col, r, TRUE);
		gtk_tree_view_column_add_attribute (col, r, "text", COL_NAME);
		gtk_tree_view_column_set_expand (col, TRUE);
		r = gtk_cell_renderer_text_new ();
		g_object_set (r, "ellipsize", PANGO_ELLIPSIZE_END, "max-width-chars", 14,
			      "foreground-set", TRUE, "foreground", "#888888", NULL);
		gtk_tree_view_column_pack_end (col, r, FALSE);
		gtk_tree_view_column_add_attribute (col, r, "text", COL_BRANCH);
		gtk_tree_view_append_column (GTK_TREE_VIEW (sb->tree), col);
		gtk_tree_view_set_tooltip_column (GTK_TREE_VIEW (sb->tree), COL_PATH);
	}
	g_signal_connect (sb->tree, "row-activated", G_CALLBACK (on_row_activated), sb);
	g_signal_connect (sb->tree, "test-expand-row", G_CALLBACK (on_test_expand_row), sb);
	g_signal_connect (sb->tree, "button-press-event", G_CALLBACK (on_button_press), sb);
	g_signal_connect (sb->tree, "popup-menu", G_CALLBACK (on_popup_menu), sb);

	sb->scroller = gtk_scrolled_window_new (NULL, NULL);
	gtk_scrolled_window_set_policy (GTK_SCROLLED_WINDOW (sb->scroller), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
	gtk_scrolled_window_set_min_content_height (GTK_SCROLLED_WINDOW (sb->scroller), 40);
	gtk_scrolled_window_set_max_content_height (GTK_SCROLLED_WINDOW (sb->scroller), 260);
	gtk_scrolled_window_set_propagate_natural_height (GTK_SCROLLED_WINDOW (sb->scroller), TRUE);
	gtk_container_add (GTK_CONTAINER (sb->scroller), sb->tree);
	gtk_box_pack_start (GTK_BOX (content), sb->scroller, FALSE, FALSE, 0);

	sb->empty_label = gtk_label_new (_("Noch keine Projekte."));
	gtk_widget_set_halign (sb->empty_label, GTK_ALIGN_START);
	gtk_label_set_ellipsize (GTK_LABEL (sb->empty_label), PANGO_ELLIPSIZE_END);
	gtk_style_context_add_class (gtk_widget_get_style_context (sb->empty_label), "dim-label");
	gtk_box_pack_start (GTK_BOX (content), sb->empty_label, FALSE, FALSE, 0);

	/* Beschriftung kürzbar, damit die Seitenleiste wie bei Nemo bis 140 px
	 * schmal gezogen werden kann (gtk_button_set_image erlaubt das nicht). */
	add = gtk_button_new ();
	{
		GtkWidget *box = gtk_box_new (GTK_ORIENTATION_HORIZONTAL, 4);
		GtkWidget *label = gtk_label_new (_("Projekt hinzufügen …"));

		gtk_label_set_ellipsize (GTK_LABEL (label), PANGO_ELLIPSIZE_END);
		gtk_box_pack_start (GTK_BOX (box),
				    gtk_image_new_from_icon_name ("list-add-symbolic", GTK_ICON_SIZE_BUTTON),
				    FALSE, FALSE, 0);
		gtk_box_pack_start (GTK_BOX (box), label, TRUE, TRUE, 0);
		gtk_container_add (GTK_CONTAINER (add), box);
		gtk_widget_show_all (box);
	}
	gtk_widget_set_tooltip_text (add, _("Projekt hinzufügen …"));
	gtk_button_set_relief (GTK_BUTTON (add), GTK_RELIEF_NONE);
	gtk_widget_set_halign (add, GTK_ALIGN_FILL);
	g_signal_connect (add, "clicked", G_CALLBACK (on_add_clicked), sb);
	gtk_box_pack_start (GTK_BOX (content), add, FALSE, FALSE, 0);

	gtk_container_add (GTK_CONTAINER (expander), content);
	g_object_set_data_full (G_OBJECT (expander), "gid-sidebar-data", sb, gid_sidebar_free);
	g_signal_connect_object (nolphin_preferences, "changed::" NOLPHIN_PREFERENCES_GID_PROJECTS,
				 G_CALLBACK (on_projects_changed), expander, 0);
	g_signal_connect_object (nolphin_window_state, "changed::" NOLPHIN_WINDOW_STATE_SHOW_GID_PROJECTS,
				 G_CALLBACK (on_show_changed), expander, 0);
	gtk_widget_show_all (expander);
	gtk_widget_set_visible (expander, g_settings_get_boolean (nolphin_window_state,
								  NOLPHIN_WINDOW_STATE_SHOW_GID_PROJECTS));
	rebuild (sb);
	return expander;
}
