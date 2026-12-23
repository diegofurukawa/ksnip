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

#ifndef KSNIP_THEMEHELPERTESTS_H
#define KSNIP_THEMEHELPERTESTS_H

#include <QtTest>

class ThemeHelperTests : public QObject
{
	Q_OBJECT
private slots:
	void IsDark_Should_FollowSystem_When_ThemeIsSystem();
	void IsDark_Should_FallBackToPlatformPalette_When_SystemPreferenceIsUnknown();
	void IsDark_Should_IgnoreSystem_When_ThemeIsLightOrDark();
	void PrefersDark_Should_OnlyAcceptKnownPortalValues();
	void Apply_Should_NotActivatePopTheme_When_ThemeIsClassic();
	void Apply_Should_ActivatePopTheme_When_ThemeIsDark();
	void Palette_Should_HaveReadableText();
	void Palette_Should_SelectMatchingIcons();
	void StyleSheet_Should_NotContainPlaceholders();
};

#endif //KSNIP_THEMEHELPERTESTS_H
