/*
 * Copyright (C) 2026 smoke <https://github.com/smoke007>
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

#include "ThemeHelper.h"
#include "PopTheme.h"

#ifdef Q_OS_WIN
#include "WindowsThemeHelper.h"
#endif

#if defined(UNIX_X11)
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>
#endif

#include <QStyle>
#include <QStyleFactory>

void ThemeHelper::apply(Theme theme, const QString &applicationStyle, QApplication &app)
{
	auto prefersDark = theme == Theme::System || theme == Theme::Classic ? systemPrefersDark() : std::nullopt;
	auto dark = isDark(theme, prefersDark, app.palette());

#ifdef Q_OS_WIN
	// The Windows window frame is drawn by the window manager and does not
	// follow the application palette, so the immersive dark mode attribute has
	// to be set on every top level window explicitly.
	app.installEventFilter(new WindowsThemeHelper(dark, &app));
#endif

	if (theme == Theme::Classic) {
		applyClassic(applicationStyle, app);
	} else {
		PopTheme::apply(dark, app);
	}
}

bool ThemeHelper::isDark(Theme theme, const std::optional<bool> &systemPrefersDark, const QPalette &platformPalette)
{
	switch (theme) {
		case Theme::Dark:
			return true;
		case Theme::Light:
			return false;
		default:
			return systemPrefersDark.value_or(platformPalette.color(QPalette::Window).lightness() < 128);
	}
}

/*
 * Color scheme as defined by the XDG desktop portal: 0 is no preference, 1 is
 * dark and 2 is light.
 */
std::optional<bool> ThemeHelper::prefersDark(const QVariant &portalColorScheme)
{
	auto isNumber = false;
	auto colorScheme = portalColorScheme.toUInt(&isNumber);
	if (!isNumber || colorScheme < 1 || colorScheme > 2) {
		return std::nullopt;
	}
	return colorScheme == 1;
}

std::optional<bool> ThemeHelper::systemPrefersDark()
{
#if defined(Q_OS_WIN)
	return WindowsThemeHelper::systemUsesDarkTheme();
#elif defined(UNIX_X11)
	auto message = QDBusMessage::createMethodCall(
			QLatin1String("org.freedesktop.portal.Desktop"),
			QLatin1String("/org/freedesktop/portal/desktop"),
			QLatin1String("org.freedesktop.portal.Settings"),
			QLatin1String("Read"));
	message << QLatin1String("org.freedesktop.appearance") << QLatin1String("color-scheme");

	// The portal might have to be started first when ksnip runs on login
	const auto timeoutInMs = 2000;
	auto reply = QDBusConnection::sessionBus().call(message, QDBus::Block, timeoutInMs);
	if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
		return std::nullopt;
	}

	// The portal wraps the value in more than one variant
	auto value = reply.arguments().first();
	while (value.userType() == qMetaTypeId<QDBusVariant>()) {
		value = value.value<QDBusVariant>().variant();
	}
	return prefersDark(value);
#else
	return std::nullopt;
#endif
}

/*
 * Keeps the platform provided color scheme and the user selected application
 * style.
 */
void ThemeHelper::applyClassic(const QString &applicationStyle, QApplication &app)
{
#ifdef Q_OS_WIN
	if (WindowsThemeHelper::systemUsesDarkTheme()) {
		app.setStyle(QStyleFactory::create(QLatin1String("Fusion")));
		app.setPalette(darkFusionPalette());
		return;
	}
#endif
	app.setStyle(applicationStyle);
}

#ifdef Q_OS_WIN
QPalette ThemeHelper::darkFusionPalette()
{
	QPalette darkPalette;
	darkPalette.setColor(QPalette::Window, QColor(53, 53, 53));
	darkPalette.setColor(QPalette::WindowText, Qt::white);
	darkPalette.setColor(QPalette::Disabled, QPalette::WindowText, QColor(127, 127, 127));
	darkPalette.setColor(QPalette::Base, QColor(42, 42, 42));
	darkPalette.setColor(QPalette::AlternateBase, QColor(66, 66, 66));
	darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
	darkPalette.setColor(QPalette::ToolTipText, QColor(53, 53, 53));
	darkPalette.setColor(QPalette::Text, Qt::white);
	darkPalette.setColor(QPalette::Disabled, QPalette::Text, QColor(127, 127, 127));
	darkPalette.setColor(QPalette::Dark, QColor(35, 35, 35));
	darkPalette.setColor(QPalette::Shadow, QColor(20, 20, 20));
	darkPalette.setColor(QPalette::Button, QColor(53, 53, 53));
	darkPalette.setColor(QPalette::ButtonText, Qt::white);
	darkPalette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(127, 127, 127));
	darkPalette.setColor(QPalette::BrightText, Qt::red);
	darkPalette.setColor(QPalette::Link, QColor(42, 130, 218));
	darkPalette.setColor(QPalette::Highlight, QColor(42, 130, 218));
	darkPalette.setColor(QPalette::Disabled, QPalette::Highlight, QColor(80, 80, 80));
	darkPalette.setColor(QPalette::HighlightedText, Qt::white);
	darkPalette.setColor(QPalette::Disabled, QPalette::HighlightedText, QColor(127, 127, 127));
	return darkPalette;
}
#endif
