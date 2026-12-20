/* -*- Mode: C; indent-tabs-mode: t; c-basic-offset: 8; tab-width: 8 -*- */
/*
 * Nolphin
 *
 * Copyright (C) 2010 Cosimo Cecchi <cosimoc@gnome.org>
 *
 * Nolphin is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as
 * published by the Free Software Foundation; either version 2 of the
 * License, or (at your option) any later version.
 *
 * Nolphin is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this program; see the file COPYING.  If not,
 * write to the Free Software Foundation, Inc., 51 Franklin Street - Suite 500,
 * Boston, MA 02110-1335, USA.
 *
 * Author: Cosimo Cecchi <cosimoc@gnome.org>
 */

#include <config.h>

#include "nolphin-connect-server-operation.h"

#include "nolphin-connect-server-dialog.h"

G_DEFINE_TYPE (NolphinConnectServerOperation,
	       nolphin_connect_server_operation, GTK_TYPE_MOUNT_OPERATION);

enum {
	PROP_DIALOG = 1,
	NUM_PROPERTIES
};

struct _NolphinConnectServerOperationDetails {
	NolphinConnectServerDialog *dialog;
};

static void
fill_details_async_cb (GObject *source,
		       GAsyncResult *result,
		       gpointer user_data)
{
	NolphinConnectServerDialog *dialog;
	NolphinConnectServerOperation *self;
	gboolean res;

	self = user_data;
	dialog = NOLPHIN_CONNECT_SERVER_DIALOG (source);

	res = nolphin_connect_server_dialog_fill_details_finish (dialog, result);

	if (!res) {
		g_mount_operation_reply (G_MOUNT_OPERATION (self), G_MOUNT_OPERATION_ABORTED);
	} else {
		g_mount_operation_reply (G_MOUNT_OPERATION (self), G_MOUNT_OPERATION_HANDLED);
	}
}

static void
nolphin_connect_server_operation_ask_password (GMountOperation *op,
						const gchar *message,
						const gchar *default_user,
						const gchar *default_domain,
						GAskPasswordFlags flags)
{
	NolphinConnectServerOperation *self;

	self = NOLPHIN_CONNECT_SERVER_OPERATION (op);

	nolphin_connect_server_dialog_fill_details_async (self->details->dialog,
							   G_MOUNT_OPERATION (self),
							   default_user,
							   default_domain,
							   flags,
							   fill_details_async_cb,
							   self);
}

static void
nolphin_connect_server_operation_set_property (GObject *object,
						guint property_id,
						const GValue *value,
						GParamSpec *pspec)
{
	NolphinConnectServerOperation *self;

	self = NOLPHIN_CONNECT_SERVER_OPERATION (object);

	switch (property_id) {
	case PROP_DIALOG:
		self->details->dialog = g_value_dup_object (value);
		break;
	default:
		G_OBJECT_WARN_INVALID_PROPERTY_ID (object, property_id, pspec);
		break;
	}
}

static void
nolphin_connect_server_operation_dispose (GObject *object)
{
	NolphinConnectServerOperation *self = NOLPHIN_CONNECT_SERVER_OPERATION (object);

	g_clear_object (&self->details->dialog);

	G_OBJECT_CLASS (nolphin_connect_server_operation_parent_class)->dispose (object);
}

static void
nolphin_connect_server_operation_class_init (NolphinConnectServerOperationClass *klass)
{
	GMountOperationClass *mount_op_class;
	GObjectClass *object_class;
	GParamSpec *pspec;

	object_class = G_OBJECT_CLASS (klass);
	object_class->set_property = nolphin_connect_server_operation_set_property;
	object_class->dispose = nolphin_connect_server_operation_dispose;

	mount_op_class = G_MOUNT_OPERATION_CLASS (klass);
	mount_op_class->ask_password = nolphin_connect_server_operation_ask_password;

	pspec = g_param_spec_object ("dialog", "The connect dialog",
				     "The connect to server dialog",
				     NOLPHIN_TYPE_CONNECT_SERVER_DIALOG,
				     G_PARAM_CONSTRUCT_ONLY | G_PARAM_WRITABLE | G_PARAM_STATIC_STRINGS);
	g_object_class_install_property (object_class, PROP_DIALOG, pspec);

	g_type_class_add_private (klass, sizeof (NolphinConnectServerOperationDetails));
}

static void
nolphin_connect_server_operation_init (NolphinConnectServerOperation *self)
{
	self->details = G_TYPE_INSTANCE_GET_PRIVATE (self,
						     NOLPHIN_TYPE_CONNECT_SERVER_OPERATION,
						     NolphinConnectServerOperationDetails);
}

GMountOperation *
nolphin_connect_server_operation_new (NolphinConnectServerDialog *dialog)
{
	GtkWidget *toplevel;

	/* Rückfragen, die nicht ins Formular passen, gehören zum Fenster,
	 * in dem das Formular sitzt. */
	toplevel = gtk_widget_get_toplevel (GTK_WIDGET (dialog));

	return g_object_new (NOLPHIN_TYPE_CONNECT_SERVER_OPERATION,
			     "dialog", dialog,
			     "parent", GTK_IS_WINDOW (toplevel) ? toplevel : NULL,
			     NULL);
}
