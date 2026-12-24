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

#include "MainToolBarTests.h"

#include "src/widgets/MainToolBar.h"

#include "tests/mocks/common/loader/IconLoaderMock.h"
#include "tests/utils/TestRunner.h"

namespace {

class UnscaledSizeProvider : public IScaledSizeProvider
{
public:
	QSize scaledSize(const QSize &size) override { return size; }
	int scaledWidth(int width) override { return width; }
};

struct ToolBarFixture
{
	QAction undo;
	QAction redo;
	MainToolBar toolBar;

	ToolBarFixture() :
		toolBar({ CaptureModes::RectArea, CaptureModes::FullScreen }, &undo, &redo,
				QSharedPointer<IIconLoader>(new testing::NiceMock<IconLoaderMock>),
				QSharedPointer<IScaledSizeProvider>(new UnscaledSizeProvider))
	{
	}
};

}

void MainToolBarTests::IsCollapsed_Should_FollowSetCollapsed()
{
	ToolBarFixture fixture;
	QVERIFY(!fixture.toolBar.isCollapsed());

	fixture.toolBar.setCollapsed(true);
	QVERIFY(fixture.toolBar.isCollapsed());
	QCOMPARE(fixture.toolBar.size(), QSize(0, 0));

	fixture.toolBar.setCollapsed(false);
	QVERIFY(!fixture.toolBar.isCollapsed());
	QCOMPARE(fixture.toolBar.size(), fixture.toolBar.sizeHint());
}

void MainToolBarTests::IsCollapsed_Should_NotDependOnSize()
{
	ToolBarFixture fixture;

	fixture.toolBar.setFixedSize(fixture.toolBar.sizeHint() + QSize(10, 0));

	QVERIFY(!fixture.toolBar.isCollapsed());
}

void MainToolBarTests::ToolTips_Should_ContainNameAndShortcut()
{
	ToolBarFixture fixture;

	for (auto action : { fixture.toolBar.undoAction(), fixture.toolBar.cropAction() }) {
		QVERIFY(action->toolTip().contains(action->text()));
		QVERIFY(action->toolTip().contains(action->shortcut().toString(QKeySequence::NativeText)));
	}
}

void MainToolBarTests::SetCopyShortcut_Should_ReplaceShortcutInToolTip()
{
	ToolBarFixture fixture;
	auto action = fixture.toolBar.copyToClipboardAction();

	fixture.toolBar.setCopyShortcut(QKeySequence(Qt::CTRL | Qt::Key_K));
	QCOMPARE(action->shortcut(), QKeySequence(Qt::CTRL | Qt::Key_K));
	QCOMPARE(action->toolTip().count(QLatin1String("(")), 1);
	QVERIFY(action->toolTip().contains(QLatin1String("Ctrl+K")));

	fixture.toolBar.setCopyShortcut(QKeySequence());
	QVERIFY(!action->toolTip().contains(QLatin1String("(")));
}

TEST_MAIN(MainToolBarTests)
