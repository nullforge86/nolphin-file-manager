/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * nolphin-panel-layout.c: Raster für die Seiten im rechten Arbeitsbereich
 * (siehe Header).
 *
 * Grundregel: Die Breite kommt von außen. Jeder Baustein meldet als
 * Mindestbreite nur, was er bei der schmalsten Anordnung braucht, und
 * entscheidet erst beim Verteilen des Platzes, wie er sich anordnet.
 * Deshalb können die Seiten den Arbeitsbereich nicht mehr breiter drücken.
 */

#include <config.h>

#include "nolphin-panel-layout.h"

#include <glib/gi18n.h>
#include <string.h>

static gboolean
shown (GtkWidget *widget)
{
	return widget != NULL && gtk_widget_get_visible (widget);
}

static void
height_for (GtkWidget *widget, gint width, gint *min, gint *nat)
{
	gtk_widget_get_preferred_height_for_width (widget, MAX (width, 1), min, nat);
}

/* ======================================================================
 * NolphinPanelForm
 * ====================================================================== */

#define FORM_ROW_SPACING   8
#define FORM_COL_SPACING  10
#define FORM_STACK_GAP     3
/* So schmal darf ein Feld neben seiner Beschriftung höchstens werden,
 * sonst rückt die Beschriftung darüber. */
#define FORM_FIELD_MIN   150

typedef struct {
	GtkWidget *label;   /* darf NULL sein */
	GtkWidget *field;
} FormRow;

struct _NolphinPanelForm {
	GtkContainer parent_instance;
	GPtrArray   *rows;      /* FormRow* */
	gboolean     stacked;   /* Stand der letzten Platzverteilung */
};

G_DEFINE_TYPE (NolphinPanelForm, nolphin_panel_form, GTK_TYPE_CONTAINER)

static gboolean
form_row_has_label (FormRow *row)
{
	return shown (row->label) && shown (row->field);
}

/* Breite der Beschriftungsspalte: die längste Beschriftung, höchstens
 * zwei Fünftel der Breite (längere brechen um). */
static gint
form_label_column (NolphinPanelForm *form, gint width)
{
	gint col = 0;
	guint i;

	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);
		gint nat = 0;

		if (!form_row_has_label (row)) {
			continue;
		}
		gtk_widget_get_preferred_width (row->label, NULL, &nat);
		col = MAX (col, nat);
	}
	return MIN (col, width * 2 / 5);
}

/* Passt bei @width alles nebeneinander? Sonst stehen die Beschriftungen
 * über den Feldern. @out_col: Breite der Beschriftungsspalte. */
static gboolean
form_stacked_for (NolphinPanelForm *form, gint width, gint *out_col)
{
	gint col = form_label_column (form, width);
	gint field_width = width - col - FORM_COL_SPACING;
	guint i;

	*out_col = col;
	if (col == 0) {
		return FALSE;
	}
	if (field_width < FORM_FIELD_MIN) {
		return TRUE;
	}
	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);
		gint label_min = 0, field_min = 0;

		if (!form_row_has_label (row)) {
			continue;
		}
		gtk_widget_get_preferred_width (row->label, &label_min, NULL);
		gtk_widget_get_preferred_width (row->field, &field_min, NULL);
		if (label_min > col || field_min > field_width) {
			return TRUE;
		}
	}
	return FALSE;
}

/* Höhe einer Zeile; mit @alloc werden ihre Teile auch platziert. */
static gint
form_layout_row (FormRow *row, gboolean stacked, gint col, gint width, gint x, gint y, gboolean alloc)
{
	GtkAllocation a;
	gint lmin, lnat, fmin, fnat;

	if (!form_row_has_label (row)) {
		GtkWidget *only = shown (row->field) ? row->field : row->label;

		/* Eine Beschriftung ohne sichtbares Feld steht allein in der Zeile */
		if (alloc && row->label != NULL) {
			gtk_widget_set_child_visible (row->label, only == row->label);
		}
		height_for (only, width, &fmin, &fnat);
		if (alloc) {
			a.x = x; a.y = y; a.width = width; a.height = fnat;
			gtk_widget_size_allocate (only, &a);
		}
		return fnat;
	}

	if (alloc) {
		gtk_widget_set_child_visible (row->label, TRUE);
	}

	if (stacked) {
		height_for (row->label, width, &lmin, &lnat);
		height_for (row->field, width, &fmin, &fnat);
		if (alloc) {
			a.x = x; a.y = y; a.width = width; a.height = lnat;
			gtk_widget_size_allocate (row->label, &a);
			a.y = y + lnat + FORM_STACK_GAP; a.height = fnat;
			gtk_widget_size_allocate (row->field, &a);
		}
		return lnat + FORM_STACK_GAP + fnat;
	} else {
		gint field_width = width - col - FORM_COL_SPACING;
		gint row_height, single = 0;

		height_for (row->label, col, &lmin, &lnat);
		height_for (row->field, field_width, &fmin, &fnat);
		row_height = MAX (lnat, fnat);
		if (alloc) {
			/* Einzeilige Felder: Beschriftung mittig daneben;
			 * hohe Felder (Listen, Textfelder): oben bündig. */
			gtk_widget_get_preferred_height (row->label, NULL, &single);
			a.x = x; a.width = col; a.height = lnat;
			a.y = (fnat <= single * 2 + 8) ? y + (row_height - lnat) / 2 : y;
			gtk_widget_size_allocate (row->label, &a);
			a.x = x + col + FORM_COL_SPACING; a.width = field_width;
			a.y = y + (row_height - fnat) / 2; a.height = fnat;
			gtk_widget_size_allocate (row->field, &a);
		}
		return row_height;
	}
}

static gint
form_layout (NolphinPanelForm *form, gint width, gint x, gint y, gboolean alloc)
{
	gboolean stacked;
	gint col, height = 0, n = 0;
	guint i;

	stacked = form_stacked_for (form, width, &col);
	if (alloc) {
		form->stacked = stacked;
	}
	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);
		gint h;

		if (!shown (row->field) && !shown (row->label)) {
			continue;
		}
		if (n > 0) {
			height += FORM_ROW_SPACING;
		}
		h = form_layout_row (row, stacked, col, width, x, y + height, alloc);
		height += h;
		n++;
	}
	return height;
}

static GtkSizeRequestMode
form_get_request_mode (GtkWidget *widget)
{
	return GTK_SIZE_REQUEST_HEIGHT_FOR_WIDTH;
}

static void
form_get_preferred_width (GtkWidget *widget, gint *minimum, gint *natural)
{
	NolphinPanelForm *form = NOLPHIN_PANEL_FORM (widget);
	gint min = 0, label_nat = 0, field_nat = 0, wide_nat = 0;
	guint i;

	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);
		gint lmin = 0, lnat = 0, fmin = 0, fnat = 0;

		if (shown (row->field)) {
			gtk_widget_get_preferred_width (row->field, &fmin, &fnat);
		}
		if (form_row_has_label (row)) {
			gtk_widget_get_preferred_width (row->label, &lmin, &lnat);
			label_nat = MAX (label_nat, lnat);
			field_nat = MAX (field_nat, fnat);
		} else {
			if (!shown (row->field) && shown (row->label)) {
				gtk_widget_get_preferred_width (row->label, &fmin, &fnat);
			}
			wide_nat = MAX (wide_nat, fnat);
		}
		/* schmalste Anordnung: Beschriftung über dem Feld */
		min = MAX (min, MAX (lmin, fmin));
	}

	if (minimum != NULL) {
		*minimum = min;
	}
	if (natural != NULL) {
		gint nat = label_nat > 0 ? label_nat + FORM_COL_SPACING + MAX (field_nat, FORM_FIELD_MIN) : field_nat;

		*natural = MAX (MAX (nat, wide_nat), min);
	}
}

static void
form_get_preferred_height_for_width (GtkWidget *widget, gint width, gint *minimum, gint *natural)
{
	gint h = form_layout (NOLPHIN_PANEL_FORM (widget), width, 0, 0, FALSE);

	if (minimum != NULL) {
		*minimum = h;
	}
	if (natural != NULL) {
		*natural = h;
	}
}

static void
form_get_preferred_height (GtkWidget *widget, gint *minimum, gint *natural)
{
	gint width = 0;

	form_get_preferred_width (widget, NULL, &width);
	form_get_preferred_height_for_width (widget, width, minimum, natural);
}

static void
form_get_preferred_width_for_height (GtkWidget *widget, gint height, gint *minimum, gint *natural)
{
	form_get_preferred_width (widget, minimum, natural);
}

static void
form_size_allocate (GtkWidget *widget, GtkAllocation *allocation)
{
	gtk_widget_set_allocation (widget, allocation);
	form_layout (NOLPHIN_PANEL_FORM (widget), allocation->width, allocation->x, allocation->y, TRUE);
}

static void
form_add (GtkContainer *container, GtkWidget *child)
{
	nolphin_panel_form_add_row_widget (NOLPHIN_PANEL_FORM (container), NULL, child);
}

static void
form_remove (GtkContainer *container, GtkWidget *child)
{
	NolphinPanelForm *form = NOLPHIN_PANEL_FORM (container);
	gboolean was_visible = gtk_widget_get_visible (child);
	guint i;

	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);

		if (row->label == child) {
			gtk_widget_unparent (child);
			row->label = NULL;
			break;
		}
		if (row->field == child) {
			gtk_widget_unparent (child);
			row->field = NULL;
			if (row->label != NULL) {
				GtkWidget *label = row->label;

				row->label = NULL;
				gtk_widget_unparent (label);
			}
			g_ptr_array_remove_index (form->rows, i);
			break;
		}
	}
	if (was_visible && gtk_widget_get_visible (GTK_WIDGET (container))) {
		gtk_widget_queue_resize (GTK_WIDGET (container));
	}
}

static void
form_forall (GtkContainer *container, gboolean include_internals, GtkCallback callback, gpointer data)
{
	NolphinPanelForm *form = NOLPHIN_PANEL_FORM (container);
	GPtrArray *copy = g_ptr_array_new ();
	guint i;

	/* Kopie: @callback darf Kinder entfernen */
	for (i = 0; i < form->rows->len; i++) {
		FormRow *row = g_ptr_array_index (form->rows, i);

		if (row->label != NULL) {
			g_ptr_array_add (copy, row->label);
		}
		if (row->field != NULL) {
			g_ptr_array_add (copy, row->field);
		}
	}
	for (i = 0; i < copy->len; i++) {
		(*callback) (g_ptr_array_index (copy, i), data);
	}
	g_ptr_array_free (copy, TRUE);
}

static GType
form_child_type (GtkContainer *container)
{
	return GTK_TYPE_WIDGET;
}

static void
nolphin_panel_form_finalize (GObject *object)
{
	g_ptr_array_unref (NOLPHIN_PANEL_FORM (object)->rows);
	G_OBJECT_CLASS (nolphin_panel_form_parent_class)->finalize (object);
}

static void
nolphin_panel_form_class_init (NolphinPanelFormClass *klass)
{
	GObjectClass *object_class = G_OBJECT_CLASS (klass);
	GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);
	GtkContainerClass *container_class = GTK_CONTAINER_CLASS (klass);

	object_class->finalize = nolphin_panel_form_finalize;

	widget_class->get_request_mode = form_get_request_mode;
	widget_class->get_preferred_width = form_get_preferred_width;
	widget_class->get_preferred_height = form_get_preferred_height;
	widget_class->get_preferred_height_for_width = form_get_preferred_height_for_width;
	widget_class->get_preferred_width_for_height = form_get_preferred_width_for_height;
	widget_class->size_allocate = form_size_allocate;

	container_class->add = form_add;
	container_class->remove = form_remove;
	container_class->forall = form_forall;
	container_class->child_type = form_child_type;
	gtk_container_class_handle_border_width (container_class);
}

static void
nolphin_panel_form_init (NolphinPanelForm *form)
{
	gtk_widget_set_has_window (GTK_WIDGET (form), FALSE);
	form->rows = g_ptr_array_new_with_free_func (g_free);
}

GtkWidget *
nolphin_panel_form_new (void)
{
	return g_object_new (NOLPHIN_TYPE_PANEL_FORM, NULL);
}

void
nolphin_panel_form_add_row_widget (NolphinPanelForm *form, GtkWidget *label, GtkWidget *field)
{
	FormRow *row;

	g_return_if_fail (NOLPHIN_IS_PANEL_FORM (form));
	g_return_if_fail (GTK_IS_WIDGET (field));

	row = g_new0 (FormRow, 1);
	row->label = label;
	row->field = field;
	g_ptr_array_add (form->rows, row);

	if (label != NULL) {
		gtk_widget_set_parent (label, GTK_WIDGET (form));
		if (GTK_IS_LABEL (label) && gtk_label_get_mnemonic_widget (GTK_LABEL (label)) == NULL) {
			gtk_label_set_mnemonic_widget (GTK_LABEL (label), field);
		}
	}
	gtk_widget_set_parent (field, GTK_WIDGET (form));
}

GtkWidget *
nolphin_panel_form_add_row (NolphinPanelForm *form, const gchar *text, GtkWidget *field)
{
	GtkWidget *label;

	g_return_val_if_fail (NOLPHIN_IS_PANEL_FORM (form), NULL);

	label = gtk_label_new (text);
	gtk_label_set_xalign (GTK_LABEL (label), 0.0);
	gtk_label_set_line_wrap (GTK_LABEL (label), TRUE);
	gtk_label_set_line_wrap_mode (GTK_LABEL (label), PANGO_WRAP_WORD_CHAR);
	gtk_widget_show (label);
	nolphin_panel_form_add_row_widget (form, label, field);
	return label;
}

gboolean
nolphin_panel_form_is_stacked (NolphinPanelForm *form)
{
	g_return_val_if_fail (NOLPHIN_IS_PANEL_FORM (form), FALSE);
	return form->stacked;
}

/* ======================================================================
 * NolphinPanelRow
 * ====================================================================== */

typedef struct {
	GtkWidget *widget;
	guint      flags;
	gboolean   overflow;   /* steht gerade im „⋯“-Menü */
	gint       width;      /* geplante Breite (nur MENU) */
} RowChild;

struct _NolphinPanelRow {
	GtkContainer         parent_instance;
	NolphinPanelRowMode  mode;
	gint                 spacing;
	GPtrArray           *children;   /* RowChild* */
	GtkWidget           *more;       /* „⋯“-Knopf (MENU) */
};

G_DEFINE_TYPE (NolphinPanelRow, nolphin_panel_row, GTK_TYPE_CONTAINER)

/* Kann dieses Kind ins Menü wandern? Nur Knöpfe, die sich als
 * Menüeintrag nachbilden lassen. */
static gboolean
row_child_can_overflow (RowChild *c)
{
	GtkWidget *w = c->widget;

	if ((c->flags & NOLPHIN_PANEL_ROW_KEEP) != 0 || !GTK_IS_BUTTON (w)) {
		return FALSE;
	}
	return !GTK_IS_MENU_BUTTON (w) && !GTK_IS_SCALE_BUTTON (w) &&
	       !GTK_IS_COLOR_BUTTON (w) && !GTK_IS_FONT_BUTTON (w) &&
	       !GTK_IS_LINK_BUTTON (w);
}

/* --- WRAP: Zeilen bilden ------------------------------------------------ */

static gint
row_wrap_layout (NolphinPanelRow *row, gint width, const GtkAllocation *alloc)
{
	guint n = row->children->len, i = 0;
	gint total = 0, lines = 0;

	while (i < n) {
		guint start = i, k;
		gint used = 0, count = 0, n_expand = 0, extra, line_height = 0, x;

		/* eine Zeile sammeln */
		for (; i < n; i++) {
			RowChild *c = g_ptr_array_index (row->children, i);
			gint nat = 0, w, need;

			if (!shown (c->widget)) {
				continue;
			}
			gtk_widget_get_preferred_width (c->widget, NULL, &nat);
			w = MIN (nat, width);
			need = (count > 0 ? row->spacing : 0) + w;
			if (count > 0 && used + need > width) {
				break;
			}
			c->width = w;
			used += need;
			count++;
			if ((c->flags & NOLPHIN_PANEL_ROW_EXPAND) != 0) {
				n_expand++;
			}
		}
		if (count == 0) {
			break;
		}

		/* übrigen Platz an die dehnbaren Kinder verteilen */
		extra = MAX (0, width - used);
		for (k = start; k < i; k++) {
			RowChild *c = g_ptr_array_index (row->children, k);
			gint hmin, hnat;

			if (!shown (c->widget)) {
				continue;
			}
			if (n_expand > 0 && (c->flags & NOLPHIN_PANEL_ROW_EXPAND) != 0) {
				c->width += extra / n_expand;
			}
			height_for (c->widget, c->width, &hmin, &hnat);
			line_height = MAX (line_height, hnat);
		}

		if (lines > 0) {
			total += row->spacing;
		}
		if (alloc != NULL) {
			x = alloc->x;
			for (k = start; k < i; k++) {
				RowChild *c = g_ptr_array_index (row->children, k);
				GtkAllocation a;

				if (!shown (c->widget)) {
					continue;
				}
				a.x = x;
				a.y = alloc->y + total;
				a.width = c->width;
				a.height = line_height;
				gtk_widget_set_child_visible (c->widget, TRUE);
				gtk_widget_size_allocate (c->widget, &a);
				x += c->width + row->spacing;
			}
		}
		total += line_height;
		lines++;
	}
	return total;
}

/* --- MENU: entscheiden, was sichtbar bleibt -------------------------------- */

static gint
row_more_width (NolphinPanelRow *row)
{
	gint nat = 0;

	if (row->more != NULL) {
		gtk_widget_get_preferred_width (row->more, NULL, &nat);
	}
	return nat;
}

/* Plant die Breiten bei @width und markiert, was ins Menü muss. Gibt
 * zurück, ob der „⋯“-Knopf gebraucht wird. */
static gboolean
row_menu_plan (NolphinPanelRow *row, gint width)
{
	guint i, n = row->children->len;
	gint total = 0, count = 0, avail, reserved = 0, kept = 0, n_expand = 0, extra;
	gboolean full = FALSE, need_more;

	for (i = 0; i < n; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);
		gint nat = 0;

		c->overflow = FALSE;
		if (!shown (c->widget)) {
			continue;
		}
		gtk_widget_get_preferred_width (c->widget, NULL, &nat);
		c->width = nat;
		total += (count > 0 ? row->spacing : 0) + nat;
		count++;
	}

	need_more = total > width;
	avail = need_more ? width - row_more_width (row) - row->spacing : width;

	if (need_more) {
		/* Was nie ins Menü darf, bekommt zuerst Platz (Dehnbares mit
		 * seiner Mindestbreite) ... */
		for (i = 0; i < n; i++) {
			RowChild *c = g_ptr_array_index (row->children, i);
			gint min = 0;

			if (!shown (c->widget) || row_child_can_overflow (c)) {
				continue;
			}
			if ((c->flags & NOLPHIN_PANEL_ROW_EXPAND) != 0) {
				gtk_widget_get_preferred_width (c->widget, &min, NULL);
				c->width = min;
			}
			reserved += (kept > 0 ? row->spacing : 0) + c->width;
			kept++;
		}
		/* ... dann die übrigen der Reihe nach, solange sie passen */
		for (i = 0; i < n; i++) {
			RowChild *c = g_ptr_array_index (row->children, i);
			gint need;

			if (!shown (c->widget) || !row_child_can_overflow (c)) {
				continue;
			}
			need = (kept > 0 ? row->spacing : 0) + c->width;
			if (full || reserved + need > avail) {
				full = TRUE;
				c->overflow = TRUE;
				continue;
			}
			reserved += need;
			kept++;
		}
		/* Passt selbst das Feste nicht: auf Mindestbreiten kürzen */
		if (reserved > avail) {
			for (i = 0; i < n; i++) {
				RowChild *c = g_ptr_array_index (row->children, i);
				gint min = 0;

				if (!shown (c->widget) || c->overflow) {
					continue;
				}
				gtk_widget_get_preferred_width (c->widget, &min, NULL);
				reserved -= c->width - min;
				c->width = min;
			}
		}
	} else {
		reserved = total;
	}

	/* übriger Platz geht an die dehnbaren Kinder */
	for (i = 0; i < n; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);

		if (shown (c->widget) && !c->overflow && (c->flags & NOLPHIN_PANEL_ROW_EXPAND) != 0) {
			n_expand++;
		}
	}
	extra = MAX (0, avail - reserved);
	if (n_expand > 0) {
		for (i = 0; i < n; i++) {
			RowChild *c = g_ptr_array_index (row->children, i);

			if (shown (c->widget) && !c->overflow && (c->flags & NOLPHIN_PANEL_ROW_EXPAND) != 0) {
				c->width += extra / n_expand;
			}
		}
	}

	/* Ohne Überlauf kein „⋯“-Knopf (es kann sein, dass nur Feste nicht passen) */
	if (need_more) {
		gboolean any = FALSE;

		for (i = 0; i < n; i++) {
			RowChild *c = g_ptr_array_index (row->children, i);

			any = any || c->overflow;
		}
		need_more = any;
	}
	return need_more;
}

static gint
row_menu_height (NolphinPanelRow *row)
{
	gint height = 0, nat = 0;
	guint i;

	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);

		if (!shown (c->widget)) {
			continue;
		}
		gtk_widget_get_preferred_height (c->widget, NULL, &nat);
		height = MAX (height, nat);
	}
	if (row->more != NULL) {
		gtk_widget_get_preferred_height (row->more, NULL, &nat);
	}
	return MAX (height, nat);
}

/* --- Größen ------------------------------------------------------------------ */

static GtkSizeRequestMode
row_get_request_mode (GtkWidget *widget)
{
	return GTK_SIZE_REQUEST_HEIGHT_FOR_WIDTH;
}

static void
row_get_preferred_width (GtkWidget *widget, gint *minimum, gint *natural)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (widget);
	gint min = 0, nat = 0, count = 0, kept = 0;
	gboolean can_overflow = FALSE;
	guint i;

	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);
		gint cmin = 0, cnat = 0;

		if (!shown (c->widget)) {
			continue;
		}
		gtk_widget_get_preferred_width (c->widget, &cmin, &cnat);
		nat += (count > 0 ? row->spacing : 0) + cnat;
		count++;
		if (row->mode == NOLPHIN_PANEL_ROW_WRAP) {
			min = MAX (min, cmin);
		} else if (row_child_can_overflow (c)) {
			can_overflow = TRUE;
		} else {
			min += (kept > 0 ? row->spacing : 0) + cmin;
			kept++;
		}
	}
	if (row->mode == NOLPHIN_PANEL_ROW_MENU && can_overflow) {
		min += (kept > 0 ? row->spacing : 0) + row_more_width (row);
	}
	if (minimum != NULL) {
		*minimum = min;
	}
	if (natural != NULL) {
		*natural = MAX (nat, min);
	}
}

static void
row_get_preferred_height_for_width (GtkWidget *widget, gint width, gint *minimum, gint *natural)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (widget);
	gint h;

	if (row->mode == NOLPHIN_PANEL_ROW_WRAP) {
		h = row_wrap_layout (row, width, NULL);
	} else {
		h = row_menu_height (row);
	}
	if (minimum != NULL) {
		*minimum = h;
	}
	if (natural != NULL) {
		*natural = h;
	}
}

static void
row_get_preferred_height (GtkWidget *widget, gint *minimum, gint *natural)
{
	gint width = 0;

	row_get_preferred_width (widget, NULL, &width);
	row_get_preferred_height_for_width (widget, width, minimum, natural);
}

static void
row_get_preferred_width_for_height (GtkWidget *widget, gint height, gint *minimum, gint *natural)
{
	row_get_preferred_width (widget, minimum, natural);
}

static void
row_size_allocate (GtkWidget *widget, GtkAllocation *allocation)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (widget);
	gboolean need_more;
	gint x = allocation->x;
	guint i;

	gtk_widget_set_allocation (widget, allocation);

	if (row->mode == NOLPHIN_PANEL_ROW_WRAP || row->more == NULL) {
		if (row->more != NULL) {
			gtk_widget_set_child_visible (row->more, FALSE);
		}
		row_wrap_layout (row, allocation->width, allocation);
		return;
	}

	need_more = row_menu_plan (row, allocation->width);
	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);
		GtkAllocation a;

		if (!shown (c->widget)) {
			continue;
		}
		gtk_widget_set_child_visible (c->widget, !c->overflow);
		if (c->overflow) {
			continue;
		}
		a.x = x;
		a.y = allocation->y;
		a.width = c->width;
		a.height = allocation->height;
		gtk_widget_size_allocate (c->widget, &a);
		x += c->width + row->spacing;
	}

	gtk_widget_set_child_visible (row->more, need_more);
	if (need_more) {
		GtkAllocation a;

		a.width = row_more_width (row);
		a.x = allocation->x + allocation->width - a.width;
		a.y = allocation->y;
		a.height = allocation->height;
		gtk_widget_size_allocate (row->more, &a);
	}
}

/* --- „⋯“-Menü ------------------------------------------------------------- */

static gchar *
row_child_text (GtkWidget *widget)
{
	const gchar *label = NULL;

	if (GTK_IS_BUTTON (widget)) {
		label = gtk_button_get_label (GTK_BUTTON (widget));
	}
	if (label == NULL && GTK_IS_BIN (widget) && GTK_IS_LABEL (gtk_bin_get_child (GTK_BIN (widget)))) {
		label = gtk_label_get_text (GTK_LABEL (gtk_bin_get_child (GTK_BIN (widget))));
	}
	if (label != NULL && *label != '\0') {
		return g_strdup (label);
	}
	label = gtk_widget_get_tooltip_text (widget);   /* reine Symbolknöpfe */
	return label != NULL ? (gchar *) label : g_strdup ("…");
}

static void
on_menu_item_activate (GtkMenuItem *item, gpointer button)
{
	gtk_button_clicked (GTK_BUTTON (button));
}

static void
on_menu_item_toggled (GtkCheckMenuItem *item, gpointer button)
{
	gtk_toggle_button_set_active (GTK_TOGGLE_BUTTON (button),
				      gtk_check_menu_item_get_active (item));
}

static gboolean
destroy_menu_idle (gpointer menu)
{
	gtk_widget_destroy (GTK_WIDGET (menu));
	return G_SOURCE_REMOVE;
}

static void
on_menu_deactivate (GtkMenuShell *menu, gpointer user_data)
{
	/* Erst nach dem Auslösen des Eintrags abbauen */
	g_idle_add (destroy_menu_idle, menu);
}

static void
on_more_clicked (GtkButton *more, gpointer user_data)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (user_data);
	GtkWidget *menu = gtk_menu_new ();
	guint i;

	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);
		gchar *text, *tip;
		GtkWidget *item;
		gboolean underline;

		if (!shown (c->widget) || !c->overflow) {
			continue;
		}
		text = row_child_text (c->widget);
		underline = gtk_button_get_use_underline (GTK_BUTTON (c->widget));
		if (GTK_IS_TOGGLE_BUTTON (c->widget)) {
			item = underline ? gtk_check_menu_item_new_with_mnemonic (text)
					 : gtk_check_menu_item_new_with_label (text);
			gtk_check_menu_item_set_active (GTK_CHECK_MENU_ITEM (item),
							gtk_toggle_button_get_active (GTK_TOGGLE_BUTTON (c->widget)));
			g_signal_connect_object (item, "toggled", G_CALLBACK (on_menu_item_toggled), c->widget, 0);
		} else {
			item = underline ? gtk_menu_item_new_with_mnemonic (text)
					 : gtk_menu_item_new_with_label (text);
			g_signal_connect_object (item, "activate", G_CALLBACK (on_menu_item_activate), c->widget, 0);
		}
		tip = gtk_widget_get_tooltip_text (c->widget);
		if (tip != NULL) {
			gtk_widget_set_tooltip_text (item, tip);
			g_free (tip);
		}
		gtk_widget_set_sensitive (item, gtk_widget_get_sensitive (c->widget));
		gtk_widget_show (item);
		gtk_menu_shell_append (GTK_MENU_SHELL (menu), item);
		g_free (text);
	}

	gtk_menu_attach_to_widget (GTK_MENU (menu), GTK_WIDGET (more), NULL);
	g_signal_connect (menu, "deactivate", G_CALLBACK (on_menu_deactivate), NULL);
	gtk_menu_popup_at_widget (GTK_MENU (menu), GTK_WIDGET (more),
				  GDK_GRAVITY_SOUTH_EAST, GDK_GRAVITY_NORTH_EAST, NULL);
}

/* --- Container ----------------------------------------------------------------- */

static void
row_add (GtkContainer *container, GtkWidget *child)
{
	nolphin_panel_row_add (NOLPHIN_PANEL_ROW (container), child, 0);
}

static void
row_remove (GtkContainer *container, GtkWidget *child)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (container);
	gboolean was_visible = gtk_widget_get_visible (child);
	guint i;

	if (child == row->more) {
		gtk_widget_unparent (child);
		row->more = NULL;
		return;
	}
	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);

		if (c->widget == child) {
			gtk_widget_unparent (child);
			g_ptr_array_remove_index (row->children, i);
			break;
		}
	}
	if (was_visible && gtk_widget_get_visible (GTK_WIDGET (container))) {
		gtk_widget_queue_resize (GTK_WIDGET (container));
	}
}

static void
row_forall (GtkContainer *container, gboolean include_internals, GtkCallback callback, gpointer data)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (container);
	GPtrArray *copy = g_ptr_array_new ();
	guint i;

	/* Kopie: @callback darf Kinder entfernen */
	for (i = 0; i < row->children->len; i++) {
		g_ptr_array_add (copy, ((RowChild *) g_ptr_array_index (row->children, i))->widget);
	}
	for (i = 0; i < copy->len; i++) {
		(*callback) (g_ptr_array_index (copy, i), data);
	}
	g_ptr_array_free (copy, TRUE);

	if (include_internals && row->more != NULL) {
		(*callback) (row->more, data);
	}
}

static GType
row_child_type (GtkContainer *container)
{
	return GTK_TYPE_WIDGET;
}

static void
nolphin_panel_row_dispose (GObject *object)
{
	NolphinPanelRow *row = NOLPHIN_PANEL_ROW (object);

	/* Der „⋯“-Knopf ist ein inneres Kind: GtkContainer baut ihn nicht ab */
	if (row->more != NULL) {
		GtkWidget *more = row->more;

		row->more = NULL;
		gtk_widget_unparent (more);
	}
	G_OBJECT_CLASS (nolphin_panel_row_parent_class)->dispose (object);
}

static void
nolphin_panel_row_finalize (GObject *object)
{
	g_ptr_array_unref (NOLPHIN_PANEL_ROW (object)->children);
	G_OBJECT_CLASS (nolphin_panel_row_parent_class)->finalize (object);
}

static void
nolphin_panel_row_class_init (NolphinPanelRowClass *klass)
{
	GObjectClass *object_class = G_OBJECT_CLASS (klass);
	GtkWidgetClass *widget_class = GTK_WIDGET_CLASS (klass);
	GtkContainerClass *container_class = GTK_CONTAINER_CLASS (klass);

	object_class->dispose = nolphin_panel_row_dispose;
	object_class->finalize = nolphin_panel_row_finalize;

	widget_class->get_request_mode = row_get_request_mode;
	widget_class->get_preferred_width = row_get_preferred_width;
	widget_class->get_preferred_height = row_get_preferred_height;
	widget_class->get_preferred_height_for_width = row_get_preferred_height_for_width;
	widget_class->get_preferred_width_for_height = row_get_preferred_width_for_height;
	widget_class->size_allocate = row_size_allocate;

	container_class->add = row_add;
	container_class->remove = row_remove;
	container_class->forall = row_forall;
	container_class->child_type = row_child_type;
	gtk_container_class_handle_border_width (container_class);
}

static void
nolphin_panel_row_init (NolphinPanelRow *row)
{
	gtk_widget_set_has_window (GTK_WIDGET (row), FALSE);
	row->children = g_ptr_array_new_with_free_func (g_free);
	row->spacing = 6;

	row->more = gtk_button_new_from_icon_name ("view-more-symbolic", GTK_ICON_SIZE_BUTTON);
	gtk_widget_set_tooltip_text (row->more, _("Weitere Befehle"));
	gtk_widget_set_parent (row->more, GTK_WIDGET (row));
	gtk_widget_set_child_visible (row->more, FALSE);
	gtk_widget_show (row->more);
	g_signal_connect (row->more, "clicked", G_CALLBACK (on_more_clicked), row);
}

GtkWidget *
nolphin_panel_row_new (NolphinPanelRowMode mode, gint spacing)
{
	NolphinPanelRow *row = g_object_new (NOLPHIN_TYPE_PANEL_ROW, NULL);

	row->mode = mode;
	row->spacing = spacing;
	return GTK_WIDGET (row);
}

void
nolphin_panel_row_add (NolphinPanelRow *row, GtkWidget *child, NolphinPanelRowFlags flags)
{
	RowChild *c;

	g_return_if_fail (NOLPHIN_IS_PANEL_ROW (row));
	g_return_if_fail (GTK_IS_WIDGET (child));

	c = g_new0 (RowChild, 1);
	c->widget = child;
	c->flags = flags;
	g_ptr_array_add (row->children, c);
	gtk_widget_set_parent (child, GTK_WIDGET (row));
}

guint
nolphin_panel_row_get_n_overflow (NolphinPanelRow *row)
{
	guint i, n = 0;

	g_return_val_if_fail (NOLPHIN_IS_PANEL_ROW (row), 0);

	for (i = 0; i < row->children->len; i++) {
		RowChild *c = g_ptr_array_index (row->children, i);

		if (shown (c->widget) && c->overflow) {
			n++;
		}
	}
	return n;
}

/* ======================================================================
 * Reiter mit Auswahlliste
 * ====================================================================== */

/* Geschätzter Platz eines Reiters zusätzlich zu seiner Beschriftung
 * (Innenabstand und Rand je nach Theme) und des Reiterkopfs selbst. Lieber
 * etwas zu groß: dann erscheint die Auswahlliste ein wenig früher. */
#define TAB_EXTRA     30
#define TABS_EXTRA    24

typedef struct {
	GtkWidget *box;
	GtkWidget *notebook;
	GtkWidget *switcher;
	gboolean   dropdown;
	gboolean   syncing;
	guint      idle_id;
} TabsData;

static gint
tabs_needed_width (GtkNotebook *notebook)
{
	gint i, n = gtk_notebook_get_n_pages (notebook), width = TABS_EXTRA;

	/* Gemessen wird der Text, nicht das Reiter-Widget: GTK blendet die
	 * Reiter aus, sobald die Auswahlliste gezeigt wird, und ein
	 * ausgeblendetes Widget meldet die Breite 0. Dann würde die Leiste
	 * sofort wieder auf Reiter zurückspringen. */
	for (i = 0; i < n; i++) {
		GtkWidget *page = gtk_notebook_get_nth_page (notebook, i);
		const gchar *text;
		gint nat = 0;

		if (!gtk_widget_get_visible (page)) {
			continue;
		}
		text = gtk_notebook_get_tab_label_text (notebook, page);
		if (text != NULL) {
			PangoLayout *layout = gtk_widget_create_pango_layout (GTK_WIDGET (notebook), text);

			pango_layout_get_pixel_size (layout, &nat, NULL);
			g_object_unref (layout);
		} else {
			GtkWidget *tab = gtk_notebook_get_tab_label (notebook, page);

			if (tab != NULL) {
				gtk_widget_get_preferred_width (tab, NULL, &nat);
			}
		}
		width += nat + TAB_EXTRA;
	}
	return width;
}

static void
tabs_sync_switcher (TabsData *d)
{
	d->syncing = TRUE;
	gtk_combo_box_set_active (GTK_COMBO_BOX (d->switcher),
				  gtk_notebook_get_current_page (GTK_NOTEBOOK (d->notebook)));
	d->syncing = FALSE;
}

static void
tabs_fill_switcher (TabsData *d)
{
	GtkNotebook *notebook = GTK_NOTEBOOK (d->notebook);
	gint i, n = gtk_notebook_get_n_pages (notebook);

	d->syncing = TRUE;
	gtk_combo_box_text_remove_all (GTK_COMBO_BOX_TEXT (d->switcher));
	for (i = 0; i < n; i++) {
		const gchar *text = gtk_notebook_get_tab_label_text (notebook, gtk_notebook_get_nth_page (notebook, i));

		gtk_combo_box_text_append_text (GTK_COMBO_BOX_TEXT (d->switcher), text != NULL ? text : "…");
	}
	d->syncing = FALSE;
	tabs_sync_switcher (d);
}

static gboolean
tabs_apply_idle (gpointer user_data)
{
	TabsData *d = user_data;

	d->idle_id = 0;
	gtk_notebook_set_show_tabs (GTK_NOTEBOOK (d->notebook), !d->dropdown);
	gtk_widget_set_visible (d->switcher, d->dropdown);
	return G_SOURCE_REMOVE;
}

static void
on_tabs_box_size_allocate (GtkWidget *box, GtkAllocation *allocation, gpointer user_data)
{
	TabsData *d = user_data;
	gboolean dropdown = tabs_needed_width (GTK_NOTEBOOK (d->notebook)) > allocation->width;

	if (dropdown == d->dropdown && d->idle_id == 0) {
		return;
	}
	d->dropdown = dropdown;
	/* Nicht mitten in der Größenzuteilung umbauen */
	if (d->idle_id == 0) {
		d->idle_id = g_idle_add (tabs_apply_idle, d);
	}
}

static void
on_tabs_switch_page (GtkNotebook *notebook, GtkWidget *page, guint page_num, gpointer user_data)
{
	TabsData *d = user_data;

	d->syncing = TRUE;
	gtk_combo_box_set_active (GTK_COMBO_BOX (d->switcher), page_num);
	d->syncing = FALSE;
}

static void
on_tabs_switcher_changed (GtkComboBox *combo, gpointer user_data)
{
	TabsData *d = user_data;
	gint active = gtk_combo_box_get_active (combo);

	if (d->syncing || active < 0) {
		return;
	}
	gtk_notebook_set_current_page (GTK_NOTEBOOK (d->notebook), active);
}

static void
on_tabs_pages_changed (GtkNotebook *notebook, GtkWidget *child, guint page_num, gpointer user_data)
{
	tabs_fill_switcher (user_data);
}

static void
tabs_data_free (gpointer data)
{
	TabsData *d = data;

	if (d->idle_id != 0) {
		g_source_remove (d->idle_id);
	}
	g_free (d);
}

/* Beim Abbau entfernt das Notizbuch seine Seiten; die Auswahlliste ist
 * dann schon weg und darf nicht mehr gefüllt werden. */
static void
on_tabs_box_destroy (GtkWidget *box, gpointer user_data)
{
	TabsData *d = user_data;

	g_signal_handlers_disconnect_by_data (d->notebook, d);
	g_signal_handlers_disconnect_by_data (d->switcher, d);
	if (d->idle_id != 0) {
		g_source_remove (d->idle_id);
		d->idle_id = 0;
	}
}

GtkWidget *
nolphin_panel_tabs_new (GtkWidget *notebook)
{
	TabsData *d;

	g_return_val_if_fail (GTK_IS_NOTEBOOK (notebook), NULL);

	d = g_new0 (TabsData, 1);
	d->notebook = notebook;
	d->box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 4);
	d->switcher = gtk_combo_box_text_new ();
	gtk_widget_set_tooltip_text (d->switcher, _("Bereich wählen"));
	gtk_widget_set_margin_top (d->switcher, 2);
	gtk_widget_set_margin_bottom (d->switcher, 2);
	/* gtk_widget_show_all() der Seite darf die Liste nicht einblenden */
	gtk_widget_set_no_show_all (d->switcher, TRUE);
	gtk_notebook_set_scrollable (GTK_NOTEBOOK (notebook), TRUE);

	gtk_box_pack_start (GTK_BOX (d->box), d->switcher, FALSE, FALSE, 0);
	gtk_box_pack_start (GTK_BOX (d->box), notebook, TRUE, TRUE, 0);
	tabs_fill_switcher (d);

	g_object_set_data_full (G_OBJECT (d->box), "nolphin-panel-tabs", d, tabs_data_free);
	g_signal_connect (d->box, "size-allocate", G_CALLBACK (on_tabs_box_size_allocate), d);
	g_signal_connect (d->box, "destroy", G_CALLBACK (on_tabs_box_destroy), d);
	g_signal_connect (notebook, "switch-page", G_CALLBACK (on_tabs_switch_page), d);
	g_signal_connect (notebook, "page-added", G_CALLBACK (on_tabs_pages_changed), d);
	g_signal_connect (notebook, "page-removed", G_CALLBACK (on_tabs_pages_changed), d);
	g_signal_connect (notebook, "page-reordered", G_CALLBACK (on_tabs_pages_changed), d);
	g_signal_connect (d->switcher, "changed", G_CALLBACK (on_tabs_switcher_changed), d);

	gtk_widget_show (d->box);
	gtk_widget_show (notebook);
	return d->box;
}

gboolean
nolphin_panel_tabs_is_dropdown (GtkWidget *tabs)
{
	TabsData *d = g_object_get_data (G_OBJECT (tabs), "nolphin-panel-tabs");

	return d != NULL && d->dropdown;
}

void
nolphin_panel_tabs_set_margin (GtkWidget *tabs, gint margin)
{
	TabsData *d = g_object_get_data (G_OBJECT (tabs), "nolphin-panel-tabs");

	g_return_if_fail (d != NULL);

	gtk_widget_set_margin_start (d->switcher, MAX (margin, 0));
	gtk_widget_set_margin_end (d->switcher, MAX (margin, 0));
}

/* ======================================================================
 * Anpassen
 * ====================================================================== */

static void
adapt_label (GtkLabel *label)
{
	const gchar *text = gtk_label_get_text (label);

	if (gtk_label_get_line_wrap (label) ||
	    gtk_label_get_ellipsize (label) != PANGO_ELLIPSIZE_NONE ||
	    gtk_label_get_width_chars (label) > 0 ||
	    text == NULL || strchr (text, ' ') == NULL ||
	    g_utf8_strlen (text, -1) < 28) {
		return;
	}
	/* Längere Hinweise: umbrechen statt die Seite breit zu machen */
	gtk_label_set_line_wrap (label, TRUE);
	gtk_label_set_line_wrap_mode (label, PANGO_WRAP_WORD_CHAR);
}

static void
adapt_widget (GtkWidget *widget, gpointer user_data)
{
	if (GTK_IS_CHECK_BUTTON (widget)) {
		GtkWidget *child = gtk_bin_get_child (GTK_BIN (widget));

		/* Text eines Ankreuzfelds bricht um */
		if (GTK_IS_LABEL (child)) {
			gtk_label_set_line_wrap (GTK_LABEL (child), TRUE);
			gtk_label_set_line_wrap_mode (GTK_LABEL (child), PANGO_WRAP_WORD_CHAR);
			gtk_label_set_xalign (GTK_LABEL (child), 0.0);
		}
		return;
	}
	if (GTK_IS_BUTTON (widget) || GTK_IS_TREE_VIEW (widget) || GTK_IS_TEXT_VIEW (widget)) {
		return;
	}
	if (GTK_IS_COMBO_BOX (widget)) {
		GList *cells, *l;

		/* Lange Einträge werden gekürzt angezeigt (die Liste zeigt sie ganz) */
		cells = gtk_cell_layout_get_cells (GTK_CELL_LAYOUT (widget));
		for (l = cells; l != NULL; l = l->next) {
			if (GTK_IS_CELL_RENDERER_TEXT (l->data)) {
				g_object_set (l->data, "ellipsize", PANGO_ELLIPSIZE_END, NULL);
			}
		}
		g_list_free (cells);
		if (gtk_combo_box_get_has_entry (GTK_COMBO_BOX (widget))) {
			adapt_widget (gtk_bin_get_child (GTK_BIN (widget)), user_data);
		}
		return;
	}
	if (GTK_IS_ENTRY (widget) && !GTK_IS_SPIN_BUTTON (widget)) {
		/* Ohne Angabe ist ein Eingabefeld mindestens 150 Pixel breit */
		if (gtk_entry_get_width_chars (GTK_ENTRY (widget)) < 0) {
			gtk_entry_set_width_chars (GTK_ENTRY (widget), 6);
			if (gtk_entry_get_max_width_chars (GTK_ENTRY (widget)) <= 0) {
				gtk_entry_set_max_width_chars (GTK_ENTRY (widget), 18);
			}
		}
		return;
	}
	if (GTK_IS_LABEL (widget)) {
		adapt_label (GTK_LABEL (widget));
		return;
	}
	if (GTK_IS_CONTAINER (widget)) {
		gtk_container_foreach (GTK_CONTAINER (widget), adapt_widget, user_data);
	}
}

void
nolphin_panel_adapt (GtkWidget *root)
{
	g_return_if_fail (GTK_IS_WIDGET (root));
	adapt_widget (root, NULL);
}

GtkWidget *
nolphin_panel_hint_new (const gchar *text)
{
	GtkWidget *label = gtk_label_new (text);

	gtk_label_set_line_wrap (GTK_LABEL (label), TRUE);
	gtk_label_set_line_wrap_mode (GTK_LABEL (label), PANGO_WRAP_WORD_CHAR);
	gtk_label_set_xalign (GTK_LABEL (label), 0.0);
	gtk_style_context_add_class (gtk_widget_get_style_context (label), "dim-label");
	return label;
}
