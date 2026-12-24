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

#include "WidgetVisibilityHandlerTests.h"

#include "src/gui/widgetVisibilityHandler/WidgetVisibilityHandler.h"
#include "tests/utils/TestRunner.h"

void WidgetVisibilityHandlerTests::MakeInvisible_Should_NotShowHiddenWidget()
{
	QWidget widget;
	WidgetVisibilityHandler handler(&widget);
	handler.show();
	handler.hide();

	handler.makeInvisible();
	QVERIFY(!widget.isVisible());

	handler.enforceVisible();
	QVERIFY(widget.isVisible());
	QVERIFY(!widget.isMinimized());
}

void WidgetVisibilityHandlerTests::IsRestoring_Should_BeTrueOnlyRightAfterEnforceVisible()
{
	QWidget widget;
	WidgetVisibilityHandler handler(&widget);
	QVERIFY(!handler.isRestoring());

	handler.enforceVisible();
	QVERIFY(handler.isRestoring());

	handler.makeInvisible();
	QVERIFY(!handler.isRestoring());

	handler.enforceVisible();
	QTRY_VERIFY_WITH_TIMEOUT(!handler.isRestoring(), 2000);
}

TEST_MAIN(WidgetVisibilityHandlerTests)
