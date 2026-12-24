/*
 * Copyright (C) 2026 ksnip contributors
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor,
 * Boston, MA 02110-1301, USA.
 */

#ifndef KSNIP_HOTKEYPROFILES_H
#define KSNIP_HOTKEYPROFILES_H

#include <QKeySequence>
#include <QList>

struct HotKeyProfile
{
	QKeySequence rectArea;
	QKeySequence lastRectArea;
	QKeySequence fullScreen;
	QKeySequence currentScreen;
	QKeySequence activeWindow;
	QKeySequence windowUnderCursor;
	QKeySequence portal;
	QKeySequence repeatLastCapture;
};

struct EditorHotKeys
{
	QKeySequence copy;
	QKeySequence cut;
	QKeySequence paste;
	QKeySequence pasteEmbedded;
	QKeySequence selectAll;
	QKeySequence selectArea;
};

class HotKeyProfiles
{
public:
	static HotKeyProfile ksnipDefaults();
	static HotKeyProfile fastStone();
	static EditorHotKeys editorDefaults();
	static QList<QKeySequence> findDuplicates(const QList<QKeySequence> &keySequences);
};

#endif //KSNIP_HOTKEYPROFILES_H
