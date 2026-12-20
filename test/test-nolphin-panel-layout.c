/* Prüft die Raster-Bausteine des Arbeitsbereichs (src/nolphin-panel-layout.c):
 * Formular, Knopfreihe (Umbruch und „⋯“-Menü), Reiter mit Auswahlliste und
 * das Anpassen fertiger Bedienelemente. Braucht ein Display; ohne wird der
 * Test übersprungen. */

#include <gtk/gtk.h>

#include "../src/nolphin-panel-layout.h"

static gint exit_code = 0;

static void
check (gboolean ok, const gchar *what)
{
	if (!ok) {
		g_printerr ("FAIL: %s\n", what);
		exit_code = 1;
	}
}

static gint
min_width (GtkWidget *widget)
{
	gint min = 0;

	gtk_widget_get_preferred_width (widget, &min, NULL);
	return min;
}

/* Misst @widget bei @width und verteilt den Platz wie ein Elternteil. */
static gint
allocate (GtkWidget *widget, gint width)
{
	GtkAllocation a = { 0, 0, width, 0 };
	gint height = 0, dummy = 0;

	gtk_widget_get_preferred_width (widget, &dummy, NULL);
	gtk_widget_get_preferred_height_for_width (widget, width, NULL, &height);
	a.height = height;
	gtk_widget_size_allocate (widget, &a);
	return height;
}

static void
drain (void)
{
	while (gtk_events_pending ()) {
		gtk_main_iteration ();
	}
}

static GtkWidget *
long_combo (void)
{
	GtkWidget *combo = gtk_combo_box_text_new ();

	gtk_combo_box_text_append_text (GTK_COMBO_BOX_TEXT (combo),
					"Ein sehr langer Eintrag, der allein schon breiter wäre als der Arbeitsbereich");
	gtk_combo_box_set_active (GTK_COMBO_BOX (combo), 0);
	return combo;
}

static void
test_form (GtkWidget *window)
{
	GtkWidget *form = nolphin_panel_form_new ();
	GtkWidget *entry = gtk_entry_new ();
	GtkWidget *combo = long_combo ();
	gint wide, narrow;

	nolphin_panel_form_add_row (NOLPHIN_PANEL_FORM (form), "Dateiname:", entry);
	nolphin_panel_form_add_row (NOLPHIN_PANEL_FORM (form), "Format:", combo);
	nolphin_panel_form_add_row (NOLPHIN_PANEL_FORM (form), "Eine lange Beschriftung für ein Feld:", gtk_entry_new ());
	gtk_container_add (GTK_CONTAINER (window), form);
	nolphin_panel_adapt (form);
	gtk_widget_show_all (window);

	check (min_width (form) <= NOLPHIN_PANEL_MIN_WIDTH - 24,
	       "Formular passt in den schmalsten Arbeitsbereich");

	wide = allocate (form, 520);
	check (!nolphin_panel_form_is_stacked (NOLPHIN_PANEL_FORM (form)),
	       "Formular: bei 520 Pixeln Beschriftung neben dem Feld");

	narrow = allocate (form, 240);
	check (nolphin_panel_form_is_stacked (NOLPHIN_PANEL_FORM (form)),
	       "Formular: bei 240 Pixeln Beschriftung über dem Feld");
	check (narrow > wide, "Formular: übereinander ist höher als nebeneinander");

	/* Unsichtbare Felder nehmen keinen Platz ein */
	gtk_widget_hide (entry);
	check (allocate (form, 240) < narrow, "Formular: verborgenes Feld braucht keine Zeile");

	gtk_container_remove (GTK_CONTAINER (window), form);
}

static void
test_row_wrap (GtkWidget *window)
{
	GtkWidget *row = nolphin_panel_row_new (NOLPHIN_PANEL_ROW_WRAP, 6);
	gint one_line, wrapped;

	gtk_container_add (GTK_CONTAINER (row), gtk_button_new_with_label ("Vergleichen (Vorschau)"));
	gtk_container_add (GTK_CONTAINER (row), gtk_button_new_with_label ("Synchronisieren"));
	gtk_container_add (GTK_CONTAINER (row), gtk_button_new_with_label ("Wiederherstellen"));
	gtk_container_add (GTK_CONTAINER (window), row);
	gtk_widget_show_all (window);

	one_line = allocate (row, 2000);
	wrapped = allocate (row, 200);
	check (wrapped > one_line, "Knopfreihe: bricht bei wenig Platz um");
	check (min_width (row) < 200, "Knopfreihe: Mindestbreite ist der breiteste Knopf");

	gtk_container_remove (GTK_CONTAINER (window), row);
}

static gint clicked_count = 0;

static void
on_clicked (GtkButton *button, gpointer data)
{
	clicked_count++;
}

static void
test_row_menu (GtkWidget *window)
{
	GtkWidget *row = nolphin_panel_row_new (NOLPHIN_PANEL_ROW_MENU, 6);
	GtkWidget *progress = gtk_progress_bar_new ();
	GtkWidget *cancel = gtk_button_new_with_label ("Abbrechen");
	GtkWidget *check_button = gtk_check_button_new_with_label ("Nach Push Build-Status zeigen");
	GtkWidget *clear = gtk_button_new_with_label ("Leeren");

	g_signal_connect (clear, "clicked", G_CALLBACK (on_clicked), NULL);
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (row), progress, NOLPHIN_PANEL_ROW_EXPAND);
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (row), check_button, 0);
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (row), clear, 0);
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (row), gtk_button_new_with_label ("Kopieren"), 0);
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (row), cancel, NOLPHIN_PANEL_ROW_KEEP);
	gtk_container_add (GTK_CONTAINER (window), row);
	gtk_widget_show_all (window);

	allocate (row, 2000);
	check (nolphin_panel_row_get_n_overflow (NOLPHIN_PANEL_ROW (row)) == 0,
	       "Knopfmenü: bei viel Platz steht nichts im Menü");

	allocate (row, 300);
	check (nolphin_panel_row_get_n_overflow (NOLPHIN_PANEL_ROW (row)) > 0,
	       "Knopfmenü: bei wenig Platz wandern Knöpfe ins Menü");
	check (gtk_widget_get_child_visible (cancel), "Knopfmenü: „Abbrechen“ bleibt sichtbar");
	check (!gtk_widget_get_child_visible (clear), "Knopfmenü: „Leeren“ steht im Menü");
	if (min_width (row) > NOLPHIN_PANEL_MIN_WIDTH - 24) {
		g_printerr ("  Mindestbreite %d (Fortschritt %d, Abbrechen %d)\n", min_width (row),
			    min_width (progress), min_width (cancel));
	}
	check (min_width (row) <= NOLPHIN_PANEL_MIN_WIDTH - 24, "Knopfmenü: Mindestbreite passt in den schmalsten Arbeitsbereich");

	/* Ein verborgener Knopf bleibt auslösbar (über den Menüeintrag) */
	gtk_button_clicked (GTK_BUTTON (clear));
	check (clicked_count == 1, "Knopfmenü: Knopf im Menü löst weiter aus");

	gtk_container_remove (GTK_CONTAINER (window), row);
}

static void
test_tabs (GtkWidget *window)
{
	GtkWidget *notebook = gtk_notebook_new ();
	const gchar *names[] = { "Schnell", "Änderungen", "Verlauf", "Branches", "Server", "Tags", "Konflikte", "GitHub" };
	GtkWidget *tabs;
	guint i;

	for (i = 0; i < G_N_ELEMENTS (names); i++) {
		gtk_notebook_append_page (GTK_NOTEBOOK (notebook), gtk_label_new (names[i]), gtk_label_new (names[i]));
	}
	tabs = nolphin_panel_tabs_new (notebook);
	/* ohne Fenster: das würde den Kasten sonst selbst neu einteilen */
	g_object_ref_sink (tabs);
	gtk_widget_show_all (tabs);

	allocate (tabs, 2000);
	drain ();
	check (!nolphin_panel_tabs_is_dropdown (tabs), "Reiter: bei viel Platz als Reiter");
	check (gtk_notebook_get_show_tabs (GTK_NOTEBOOK (notebook)), "Reiter: Reiterleiste sichtbar");

	allocate (tabs, 300);
	drain ();
	check (nolphin_panel_tabs_is_dropdown (tabs), "Reiter: bei wenig Platz als Auswahlliste");
	check (!gtk_notebook_get_show_tabs (GTK_NOTEBOOK (notebook)), "Reiter: Reiterleiste verborgen");

	/* GTK blendet die Reiter dabei aus; die nächste Zuteilung darf
	 * deshalb nicht wieder auf Reiter zurückspringen */
	allocate (tabs, 300);
	drain ();
	allocate (tabs, 300);
	drain ();
	check (nolphin_panel_tabs_is_dropdown (tabs), "Reiter: Auswahlliste bleibt stehen");
	check (!gtk_notebook_get_show_tabs (GTK_NOTEBOOK (notebook)), "Reiter: kein Hin- und Herspringen");

	gtk_notebook_set_current_page (GTK_NOTEBOOK (notebook), 3);
	{
		GList *kids = gtk_container_get_children (GTK_CONTAINER (tabs));
		GtkWidget *switcher = kids->data;

		check (gtk_combo_box_get_active (GTK_COMBO_BOX (switcher)) == 3,
		       "Reiter: Auswahlliste folgt dem Reiter");
		nolphin_panel_tabs_set_margin (tabs, NOLPHIN_PANEL_MARGIN);
		check (gtk_widget_get_margin_start (switcher) == NOLPHIN_PANEL_MARGIN &&
		       gtk_widget_get_margin_end (switcher) == NOLPHIN_PANEL_MARGIN,
		       "Reiter: Auswahlliste hat den Rand des Rasters");
		gtk_combo_box_set_active (GTK_COMBO_BOX (switcher), 6);
		check (gtk_notebook_get_current_page (GTK_NOTEBOOK (notebook)) == 6,
		       "Reiter: Reiter folgt der Auswahlliste");
		g_list_free (kids);
	}

	gtk_widget_destroy (tabs);
	g_object_unref (tabs);
}

static GtkWidget *
adapt_sample (void)
{
	GtkWidget *box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 6);

	gtk_container_add (GTK_CONTAINER (box),
			   gtk_check_button_new_with_label ("Groß-/Kleinschreibung beim Suchen beachten und noch mehr Text"));
	gtk_container_add (GTK_CONTAINER (box), gtk_entry_new ());
	gtk_container_add (GTK_CONTAINER (box), long_combo ());
	gtk_container_add (GTK_CONTAINER (box),
			   gtk_label_new ("Ein langer Hinweis, der ohne Umbruch die ganze Seite viel zu breit machen würde."));
	gtk_widget_show_all (box);
	return g_object_ref_sink (box);
}

static void
test_adapt (void)
{
	GtkWidget *before = adapt_sample ();
	GtkWidget *after = adapt_sample ();

	nolphin_panel_adapt (after);
	check (min_width (before) > NOLPHIN_PANEL_MIN_WIDTH, "Anpassen: vorher zu breit (Testannahme)");
	if (min_width (after) > NOLPHIN_PANEL_MIN_WIDTH - 24) {
		g_printerr ("  nach dem Anpassen noch %d Pixel\n", min_width (after));
	}
	check (min_width (after) <= NOLPHIN_PANEL_MIN_WIDTH - 24, "Anpassen: danach schmal genug");

	gtk_widget_destroy (before);
	gtk_widget_destroy (after);
	g_object_unref (before);
	g_object_unref (after);
}

int
main (int argc, char **argv)
{
	GtkWidget *window;

	if (!gtk_init_check (&argc, &argv)) {
		g_print ("SKIP: kein Display\n");
		return 77;
	}

	window = gtk_offscreen_window_new ();

	test_form (window);
	test_row_wrap (window);
	test_row_menu (window);
	test_tabs (window);
	test_adapt ();

	gtk_widget_destroy (window);

	if (exit_code == 0) {
		g_print ("OK: Raster des Arbeitsbereichs\n");
	}
	return exit_code;
}
