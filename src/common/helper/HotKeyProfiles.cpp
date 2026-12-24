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

#include "HotKeyProfiles.h"

HotKeyProfile HotKeyProfiles::ksnipDefaults()
{
	HotKeyProfile profile;
	profile.rectArea = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_R);
	profile.lastRectArea = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_L);
	profile.fullScreen = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_F);
	profile.currentScreen = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_C);
	profile.activeWindow = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_A);
	profile.windowUnderCursor = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_U);
	profile.portal = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_T);
	profile.repeatLastCapture = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_P);
	return profile;
}

HotKeyProfile HotKeyProfiles::fastStone()
{
	HotKeyProfile profile;
	profile.rectArea = QKeySequence(Qt::CTRL | Qt::Key_Print);
	profile.lastRectArea = QKeySequence(Qt::CTRL | Qt::ALT | Qt::SHIFT | Qt::Key_Print);
	profile.fullScreen = QKeySequence(Qt::Key_Print);
	profile.activeWindow = QKeySequence(Qt::ALT | Qt::Key_Print);
	profile.windowUnderCursor = QKeySequence(Qt::SHIFT | Qt::Key_Print);
	profile.repeatLastCapture = QKeySequence(Qt::ALT | Qt::SHIFT | Qt::Key_P);
	return profile;
}

EditorHotKeys HotKeyProfiles::editorDefaults()
{
	EditorHotKeys hotKeys;
	hotKeys.copy = QKeySequence(Qt::CTRL | Qt::Key_C);
	hotKeys.cut = QKeySequence(Qt::CTRL | Qt::Key_X);
	hotKeys.paste = QKeySequence(Qt::CTRL | Qt::Key_V);
	hotKeys.pasteEmbedded = QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_V);
	hotKeys.selectAll = QKeySequence(Qt::CTRL | Qt::Key_A);
	hotKeys.selectArea = QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_A);
	return hotKeys;
}

QList<QKeySequence> HotKeyProfiles::findDuplicates(const QList<QKeySequence> &keySequences)
{
	QList<QKeySequence> duplicates;
	for (const auto &keySequence : keySequences) {
		if (!keySequence.isEmpty() && keySequences.count(keySequence) > 1 && !duplicates.contains(keySequence)) {
			duplicates.append(keySequence);
		}
	}
	return duplicates;
}
