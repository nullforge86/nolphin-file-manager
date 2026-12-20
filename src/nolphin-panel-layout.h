/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * nolphin-panel-layout.h: Raster für die Seiten im rechten Arbeitsbereich
 *
 * Der Arbeitsbereich ist für alle Seiten gleich breit (siehe
 * nolphin-window.c). Der Inhalt passt sich dieser Breite an, nie
 * umgekehrt. Dafür gibt es diese Bausteine:
 *
 *  - NolphinPanelForm: Beschriftung und Feld stehen nebeneinander, wenn
 *    Platz ist. Wird es zu eng, steht die Beschriftung über dem Feld.
 *  - NolphinPanelRow: eine Reihe aus Knöpfen. Sie bricht in die nächste
 *    Zeile um (WRAP) oder legt, was nicht passt, in ein „⋯“-Menü (MENU).
 *  - nolphin_panel_tabs_new(): Reiter, die bei zu wenig Platz zu einer
 *    Auswahlliste werden.
 *  - nolphin_panel_adapt(): macht die üblichen Bedienelemente einer
 *    fertigen Seite schmal-tauglich (Text in Ankreuzfeldern und lange
 *    Hinweise brechen um, Auswahllisten kürzen lange Einträge,
 *    Eingabefelder dürfen schmaler werden).
 */

#ifndef NOLPHIN_PANEL_LAYOUT_H
#define NOLPHIN_PANEL_LAYOUT_H

#include <gtk/gtk.h>

G_BEGIN_DECLS

/* Schmalste Breite des Arbeitsbereichs. Jede Seite muss mit dieser
 * Breite auskommen; die Tests prüfen das. */
#define NOLPHIN_PANEL_MIN_WIDTH 360

/* Innenabstand links und rechts: Überschriften, Felder, Knopfreihen und
 * Auswahllisten einer Seite beginnen und enden an derselben Kante. */
#define NOLPHIN_PANEL_MARGIN 10

/* --- Formular ----------------------------------------------------------- */

#define NOLPHIN_TYPE_PANEL_FORM (nolphin_panel_form_get_type ())
G_DECLARE_FINAL_TYPE (NolphinPanelForm, nolphin_panel_form, NOLPHIN, PANEL_FORM, GtkContainer)

GtkWidget *nolphin_panel_form_new (void);

/* Neue Zeile: Beschriftung @text vor (oder über) @field. Gibt die
 * angelegte Beschriftung zurück (gehört dem Formular). */
GtkWidget *nolphin_panel_form_add_row (NolphinPanelForm *form,
				       const gchar      *text,
				       GtkWidget        *field);

/* Wie oben, aber mit einer eigenen Beschriftung (@label darf NULL sein:
 * dann nimmt @field die ganze Breite ein). */
void       nolphin_panel_form_add_row_widget (NolphinPanelForm *form,
					      GtkWidget        *label,
					      GtkWidget        *field);

/* Ob gerade die Beschriftungen über den Feldern stehen (für Tests). */
gboolean   nolphin_panel_form_is_stacked (NolphinPanelForm *form);

/* --- Knopfreihe ---------------------------------------------------------- */

typedef enum {
	NOLPHIN_PANEL_ROW_WRAP,   /* was nicht passt, rutscht in die nächste Zeile */
	NOLPHIN_PANEL_ROW_MENU    /* was nicht passt, steht im „⋯“-Menü am Ende */
} NolphinPanelRowMode;

typedef enum {
	NOLPHIN_PANEL_ROW_EXPAND = 1 << 0,  /* bekommt den übrigen Platz der Zeile */
	NOLPHIN_PANEL_ROW_KEEP   = 1 << 1   /* bleibt immer sichtbar, nie im Menü */
} NolphinPanelRowFlags;

#define NOLPHIN_TYPE_PANEL_ROW (nolphin_panel_row_get_type ())
G_DECLARE_FINAL_TYPE (NolphinPanelRow, nolphin_panel_row, NOLPHIN, PANEL_ROW, GtkContainer)

GtkWidget *nolphin_panel_row_new (NolphinPanelRowMode mode,
				  gint                spacing);

void       nolphin_panel_row_add (NolphinPanelRow     *row,
				  GtkWidget           *child,
				  NolphinPanelRowFlags flags);

/* Anzahl der Kinder, die gerade im „⋯“-Menü stehen (für Tests). */
guint      nolphin_panel_row_get_n_overflow (NolphinPanelRow *row);

/* --- Reiter --------------------------------------------------------------- */

/* Packt @notebook in einen Kasten mit einer Auswahlliste darüber. Passen
 * die Reiter nebeneinander, sind sie sichtbar und die Liste ist verborgen;
 * sonst umgekehrt. Gibt den Kasten zurück, der statt @notebook in die
 * Seite gehört. */
GtkWidget *nolphin_panel_tabs_new (GtkWidget *notebook);

/* Ob gerade die Auswahlliste statt der Reiter zu sehen ist (für Tests). */
gboolean   nolphin_panel_tabs_is_dropdown (GtkWidget *tabs);
/* Abstand der Auswahlliste zum Rand. Liegen die Reiter direkt im
 * Arbeitsbereich, gehört hier NOLPHIN_PANEL_MARGIN hin, damit die Liste
 * an derselben Kante beginnt und endet wie der Inhalt der Seiten. */
void       nolphin_panel_tabs_set_margin (GtkWidget *tabs, gint margin);

/* --- Anpassen ------------------------------------------------------------ */

void       nolphin_panel_adapt (GtkWidget *root);

/* Erklärender Text, der umbricht (grau, links ausgerichtet). */
GtkWidget *nolphin_panel_hint_new (const gchar *text);

G_END_DECLS

#endif /* NOLPHIN_PANEL_LAYOUT_H */
