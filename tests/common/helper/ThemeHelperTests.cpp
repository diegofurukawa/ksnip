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

#include "ThemeHelperTests.h"

#include "src/common/helper/PopTheme.h"
#include "src/common/helper/ThemeHelper.h"

#include "tests/utils/TestRunner.h"

#include <cmath>

namespace {

double luminance(const QColor &color)
{
	auto linear = [](double value) { return value <= 0.03928 ? value / 12.92 : std::pow((value + 0.055) / 1.055, 2.4); };
	return 0.2126 * linear(color.redF()) + 0.7152 * linear(color.greenF()) + 0.0722 * linear(color.blueF());
}

double contrast(const QColor &first, const QColor &second)
{
	auto a = luminance(first);
	auto b = luminance(second);
	return (qMax(a, b) + 0.05) / (qMin(a, b) + 0.05);
}

}

void ThemeHelperTests::IsDark_Should_FollowSystem_When_ThemeIsSystem()
{
	QVERIFY(ThemeHelper::isDark(Theme::System, true, QPalette(Qt::white)));
	QVERIFY(!ThemeHelper::isDark(Theme::System, false, QPalette(Qt::black)));
}

void ThemeHelperTests::IsDark_Should_FallBackToPlatformPalette_When_SystemPreferenceIsUnknown()
{
	QVERIFY(ThemeHelper::isDark(Theme::System, std::nullopt, QPalette(Qt::black)));
	QVERIFY(!ThemeHelper::isDark(Theme::System, std::nullopt, QPalette(Qt::white)));
}

void ThemeHelperTests::IsDark_Should_IgnoreSystem_When_ThemeIsLightOrDark()
{
	QVERIFY(ThemeHelper::isDark(Theme::Dark, false, QPalette(Qt::white)));
	QVERIFY(!ThemeHelper::isDark(Theme::Light, true, QPalette(Qt::black)));
}

void ThemeHelperTests::PrefersDark_Should_OnlyAcceptKnownPortalValues()
{
	QCOMPARE(ThemeHelper::prefersDark(1u), std::optional<bool>(true));
	QCOMPARE(ThemeHelper::prefersDark(2u), std::optional<bool>(false));
	QVERIFY(!ThemeHelper::prefersDark(0u).has_value());
	QVERIFY(!ThemeHelper::prefersDark(3u).has_value());
	QVERIFY(!ThemeHelper::prefersDark(QVariant()).has_value());
}

// Has to run before the theme is activated by the next test
void ThemeHelperTests::Apply_Should_NotActivatePopTheme_When_ThemeIsClassic()
{
	ThemeHelper::apply(Theme::Classic, QLatin1String("Fusion"), *qApp);

	QVERIFY(!PopTheme::isActive());
	QVERIFY(qApp->styleSheet().isEmpty());
}

void ThemeHelperTests::Apply_Should_ActivatePopTheme_When_ThemeIsDark()
{
	ThemeHelper::apply(Theme::Dark, QLatin1String("Fusion"), *qApp);

	QVERIFY(PopTheme::isActive());
	QCOMPARE(qApp->palette().color(QPalette::Window), PopTheme::palette(true).color(QPalette::Window));
	QCOMPARE(qApp->styleSheet(), PopTheme::styleSheet(true));
}

void ThemeHelperTests::Palette_Should_HaveReadableText()
{
	const auto minimumContrast = 4.5;
	for (auto dark : { true, false }) {
		auto palette = PopTheme::palette(dark);
		QVERIFY(contrast(palette.color(QPalette::WindowText), palette.color(QPalette::Window)) >= minimumContrast);
		QVERIFY(contrast(palette.color(QPalette::Text), palette.color(QPalette::Base)) >= minimumContrast);
		QVERIFY(contrast(palette.color(QPalette::ButtonText), palette.color(QPalette::Button)) >= minimumContrast);
		QVERIFY(contrast(palette.color(QPalette::HighlightedText), palette.color(QPalette::Highlight)) >= minimumContrast);
		QVERIFY(contrast(palette.color(QPalette::Link), palette.color(QPalette::Window)) >= minimumContrast);
	}
}

// ksnip and kImageAnnotator select the icon color with this luma and limit
void ThemeHelperTests::Palette_Should_SelectMatchingIcons()
{
	auto luma = [](const QColor &color) { return 0.2126 * color.redF() + 0.7152 * color.greenF() + 0.0722 * color.blueF(); };

	QVERIFY(luma(PopTheme::palette(true).color(QPalette::Window)) < 0.4);
	QVERIFY(luma(PopTheme::palette(false).color(QPalette::Window)) > 0.4);
}

void ThemeHelperTests::StyleSheet_Should_NotContainPlaceholders()
{
	QVERIFY(!PopTheme::styleSheet(true).contains(QLatin1Char('@')));
	QVERIFY(!PopTheme::styleSheet(false).contains(QLatin1Char('@')));
}

TEST_MAIN(ThemeHelperTests)
