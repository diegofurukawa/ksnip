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

#ifndef KSNIP_POPTHEME_H
#define KSNIP_POPTHEME_H

#include <QApplication>
#include <QPalette>
#include <QString>

/*
 * Application theme based on the colors of the Pop!_OS GTK theme, available in
 * a dark and a light version.
 */
class PopTheme
{
public:
	static void apply(bool dark, QApplication &app);
	static bool isActive();
	static QPalette palette(bool dark);
	static QString styleSheet(bool dark);

	// Widgets with this object name are highlighted as the primary action.
	static QString primaryButtonName();

	// Buttons with this object name are marked as an action that loses data.
	static QString dangerButtonName();

private:
	static bool mIsActive;
};

#endif //KSNIP_POPTHEME_H
