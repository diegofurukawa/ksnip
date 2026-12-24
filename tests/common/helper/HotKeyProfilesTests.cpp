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

#include "HotKeyProfilesTests.h"

#include "src/common/helper/HotKeyProfiles.h"
#include "tests/utils/TestRunner.h"

void HotKeyProfilesTests::Profiles_Should_NotContainDuplicates()
{
	for (const auto &profile : { HotKeyProfiles::ksnipDefaults(), HotKeyProfiles::fastStone() }) {
		auto duplicates = HotKeyProfiles::findDuplicates({ profile.rectArea, profile.lastRectArea, profile.fullScreen, profile.currentScreen,
				profile.activeWindow, profile.windowUnderCursor, profile.portal, profile.repeatLastCapture });
		QVERIFY(duplicates.isEmpty());
	}
}

void HotKeyProfilesTests::EditorDefaults_Should_NotContainDuplicates()
{
	auto hotKeys = HotKeyProfiles::editorDefaults();

	QVERIFY(HotKeyProfiles::findDuplicates({ hotKeys.copy, hotKeys.cut, hotKeys.paste, hotKeys.pasteEmbedded, hotKeys.selectAll, hotKeys.selectArea }).isEmpty());
	QCOMPARE(hotKeys.copy, QKeySequence(Qt::CTRL | Qt::Key_C));
}

void HotKeyProfilesTests::FastStone_Should_UsePrintKey()
{
	auto profile = HotKeyProfiles::fastStone();

	QCOMPARE(profile.fullScreen, QKeySequence(Qt::Key_Print));
	QCOMPARE(profile.activeWindow, QKeySequence(Qt::ALT | Qt::Key_Print));
	QCOMPARE(profile.windowUnderCursor, QKeySequence(Qt::SHIFT | Qt::Key_Print));
	QCOMPARE(profile.rectArea, QKeySequence(Qt::CTRL | Qt::Key_Print));
}

void HotKeyProfilesTests::FindDuplicates_Should_ReturnEachDuplicateOnce_And_IgnoreEmpty()
{
	auto print = QKeySequence(Qt::Key_Print);
	auto other = QKeySequence(Qt::ALT | Qt::Key_Print);

	auto duplicates = HotKeyProfiles::findDuplicates({ print, QKeySequence(), other, print, QKeySequence(), print });

	QCOMPARE(duplicates, QList<QKeySequence>{ print });
}

TEST_MAIN(HotKeyProfilesTests)
