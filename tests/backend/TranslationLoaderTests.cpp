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

#include "TranslationLoaderTests.h"

#include "src/backend/TranslationLoader.h"

#include "tests/utils/TestRunner.h"

void TranslationLoaderTests::SearchPaths_Should_PreferAppImage_Over_InstalledVersion()
{
	auto installedPath = QLatin1String("/usr/share/ksnip/translations");

	auto paths = TranslationLoader::searchPaths(installedPath, QLatin1String("/tmp/.mount_ksnip/usr/bin"));

	QCOMPARE(QDir::cleanPath(paths.first()), QLatin1String("/tmp/.mount_ksnip/usr/share/ksnip/translations"));
	QVERIFY(paths.indexOf(installedPath) > 0);
}

void TranslationLoaderTests::SearchPaths_Should_StartWithInstalledPath_When_InstalledUnderUsr()
{
	auto installedPath = QLatin1String("/usr/share/ksnip/translations");

	auto paths = TranslationLoader::searchPaths(installedPath, QLatin1String("/usr/bin"));

	QCOMPARE(QDir::cleanPath(paths.first()), installedPath);
}

TEST_MAIN(TranslationLoaderTests)
