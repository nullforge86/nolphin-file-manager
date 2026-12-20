/*
 * nolphin-ribbon.h - Registerband statt voller Menüs
 *
 * Copyright (C) 2026 Kay Siebke
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 */

#ifndef NOLPHIN_RIBBON_H
#define NOLPHIN_RIBBON_H

#include <gtk/gtk.h>

#include "nolphin-window-types.h"

#define NOLPHIN_TYPE_RIBBON (nolphin_ribbon_get_type ())
G_DECLARE_FINAL_TYPE (NolphinRibbon, nolphin_ribbon, NOLPHIN, RIBBON, GtkBox)

/* The ribbon shows the window's existing commands (GtkActions of its
 * GtkUIManager) in a few tabs: Start, Teilen, Ansicht, Werkzeuge, plus
 * tabs that only appear when they apply (Archiv, Git). A button stays
 * where it is and is greyed out when its command does not apply. */
GtkWidget *nolphin_ribbon_new (NolphinWindow *window);

/* A strip of tool icons for the window's right edge; one per page of
 * the workspace panel. Call once the workspace panel exists. */
GtkWidget *nolphin_ribbon_new_tool_strip (GtkWidget *ribbon);

#endif /* NOLPHIN_RIBBON_H */
